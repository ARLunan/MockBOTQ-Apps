# ROS2-pub_sub-Trial

Arduino VENTUNO Q pub/sub trial. The STM32H5 MCU publishes an Int32 on
`/stm_sub` (starts at 10, +1 per second, LED_BUILTIN on for even numbers).
A ROS 2 node on the Linux side (`stm_sub`) subscribes to it.

| Folder | Runs on | What it is |
|---|---|---|
| `q_ros_str/` | STM32H5 (MCU) | Arduino sketch built with arduino-cli |
| `ros_ws/` | Linux (MPU) | colcon workspace; package `ventuno_str_demo` in `ros_ws/src/` |

The two sides are linked only at runtime by the topic `/stm_sub`, carried by
`arduino-router` (system service) and the `arduino_proxy` ROS 2 node from the
`arduino_router_ros` package.

## First-time setup on the board
1. Let your user talk to the router socket (once, then log out and back in):

       sudo usermod -aG arduino-router $USER

2. ROS 2 sourced (default path in run.sh: /opt/ros/lyrical/setup.bash).
3. Optional but recommended: build `arduino_router_ros` once in a workspace you
   already source (see ros_ws/src/README.md). If it is not found, `./run.sh`
   clones a private copy into this project.
4. `./run.sh` does the rest: clones the Arduino_RouterBridge_ROS library, installs
   the proxy's Python deps, compiles and uploads the sketch, builds the ROS
   package, and launches.

## Everyday use
    ./run.sh                 # flash MCU + build + launch
    ./run.sh --skip-flash    # MCU already programmed
    ./run.sh --skip-build    # skip colcon
    DELAY=5.0 ./run.sh       # seconds between arduino_proxy and stm_sub

Check it from another terminal:

    source /opt/ros/lyrical/setup.bash
    ros2 topic list          # shows /stm_sub
    ros2 topic echo /stm_sub # 10, 11, 12, ...

## LED status (sketch)
- fast blink: waiting for arduino_proxy
- 3 quick flashes, pause: proxy reachable but topic registration failed (retrying)
- 1 s on / 1 s off: running; on = even number

## Troubleshooting
- 3 flashes forever: check the proxy is current. In `arduino_proxy.py`,
  `register_topic` must take `qos_map` (4 arguments). An older arduino_router_ros
  rejects the MCU's registration. Update it (`git pull`) and rebuild, then restart.
- If you restart the proxy, reset the MCU too (re-flash or power-cycle); the
  library does not re-register by itself.
- The sketch's node must stay `static` (as in the library examples): ros2ino::Node
  leaves its slot arrays uninitialized, so a heap-allocated node cannot register.
- `Failed to connect to arduino-router.service` / `Permission denied` on
  /var/run/arduino-router.sock: do step 1 above, then start a new login session.
- `arduino_router_ros` package not found: build it once (see ros_ws/src/README.md) or run `./run.sh`, which clones a private copy.
- Upload prints `Translation from khz to adapter speed not implemented`: seen
  during a working upload; the sketch still ran. Judge by whether /stm_sub appears.
- Upload says `sketch.ino.elf-zsk.bin does not exist`: the compile failed;
  fix the compile first. Use `arduino-cli compile ... && arduino-cli upload ...`.
- `profile forces version` warnings: keep the versions in sketch.yaml equal to
  the ones the zephyr platform asks for.

## Notes
- Library and proxy are work in progress; their READMEs list ROS 2 Jazzy.
  This project was verified running on the VENTUNO Q with Lyrical sourced.
- Git: the root .gitignore (or the nested ones) must ignore
  `ros_ws/build|install|log`, `ros_ws/src/arduino_router_ros/` and
  `q_ros_str/libs/Arduino_RouterBridge_ROS/`.

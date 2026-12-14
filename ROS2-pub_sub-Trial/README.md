# ROS2-pub_sub-Trial

Trial of the Arduino_RouterBridge_ROS pub/sub link on VENTUNO Q.

| Folder | Runs on | What it is |
|---|---|---|
| `q_ros_str/` | STM32H5 (MCU) | Sketch: publishes Int32 on `/stm_sub` (10, 11, ...), LED on for even |
| `ros_ws/` | Linux (MPU) | colcon workspace; package `ventuno_str_demo` in `ros_ws/src/` |

The two sides are linked only at runtime by the topic `/stm_sub`.
Open `ROS2-pub_sub-Trial.code-workspace` in VS Code (Remote-SSH).
Build/run instructions: see each folder's README.

## One-command start
    ./run.sh                # flash MCU, build, launch
    ./run.sh --skip-flash   # MCU already programmed

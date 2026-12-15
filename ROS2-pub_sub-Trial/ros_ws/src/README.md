# ros_ws/src  (Linux / MPU side)

ROS 2 package `ventuno_str_demo`: node `stm_sub` subscribes to /stm_sub
(std_msgs/Int32) published by the STM32H5 sketch in the q_ros_str repo.

## Build and run
    source /opt/ros/lyrical/setup.bash
    cd <this folder>/ros_ws
    colcon build --packages-select ventuno_str_demo
    source install/setup.bash
    ros2 launch ventuno_str_demo bridge.launch.py

## Check
    ros2 topic list
    ros2 topic echo /stm_sub

## Launch files
- `bridge.launch.py`   : arduino\_proxy, then stm_sub after `delay` seconds (default 2.0)
- `stm_sub.launch.py`  : stm\_sub only (use when arduino\_proxy is already running)

## VS Code (Remote-SSH)
Open `ROS2-pub_sub-Trial.code-workspace`, then Terminal > Run Task. Tasks are in
`.vscode/tasks.json`. To debug: run "ROS: debug stm_sub", then F5 on
"Attach to stm\_sub". Needs `pip install --break-system-packages debugpy`.

## arduino\_router\_ros (provides arduino_proxy)
This package needs `arduino_router_ros` built and sourced in your environment.
Recommended: build it once in a workspace you source from ~/.bashrc:

    cd ~/ros_ws/src && git clone https://github.com/arduino/arduino_router_ros.git
    pip install --break-system-packages msgpack watchdog numpy arduino-router-bridge
    cd ~/ros_ws && colcon build --packages-select arduino_router_ros --symlink-install
    ros2 pkg prefix arduino_router_ros     # prints a path when it is found

If it is not found, `./run.sh` clones a private copy into `ros_ws/src/arduino_router_ros`
(gitignored) and builds it with this package.

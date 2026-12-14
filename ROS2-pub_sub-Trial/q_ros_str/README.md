# q_ros_str  (MCU / STM32H5 sketch)

Publishes an Int32 on /stm_sub (starts at 10, +1 per second) and turns
LED_BUILTIN on for even numbers. The Linux-side subscriber lives in a
separate repo: ros_ws/src (package ventuno_str_demo).

The two sides are NOT linked by a config file. They meet at runtime through
the topic name /stm_sub, carried by arduino-router -> arduino_proxy.

## One-time
    git clone https://github.com/arduino-libraries/Arduino_RouterBridge_ROS libs/Arduino_RouterBridge_ROS

## Build and flash
    cd sketch
    arduino-cli compile --profile default .
    arduino-cli upload  --profile default .

## VS Code (Remote-SSH)
Open `ROS2-pub_sub-Trial.code-workspace`; Terminal > Run Task > "MCU: compile + upload"
(or Ctrl/Cmd+Shift+B to compile).

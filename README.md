**Test Trials of Arduino Apps using MPU Python/MCU Sketch sample Apps progressing from simple: Blink LED, Motor Driver, to ROS2 pub_sub.**

**To use any ROS2 Packages, ensure that "arduino\_router\_ros" dependency is installed**
Build **arduino_router_ros** once in a workspace you already source such as ~/ros_ws (see ros_ws/src/README.md). If it is not found, ./run.sh clones a private copy into this project.

**Tips**  
Get FQBN $ arduino-cli core list  
$ arduino-cli core install arduino:zephyr  
arduino-cli lib install --git-url https://github.com/arduino-libraries/Arduino_RouterBridge_ROS  
Without a profile, pass the board directly:  
arduino-cli compile -b arduino:zephyr:ventunoq .  
arduino-cli upload  -b arduino:zephyr:ventunoq -p <port> .  

Config and housekeeping

arduino-cli config dump
arduino-cli config init                 # create a default config file
arduino-cli cache clean
arduino-cli sketch new MySketch  

Scripting: add --format json to most commands for machine-readable output. Add --help after any command for its options, for example arduino-cli compile --help.

Profile mode: when you use --profile, arduino-cli installs the exact cores and libraries listed in sketch.yaml. The core install and lib install commands only matter for non-profile builds.


Compiling and start : From Project Root Directory  
Either  
arduino-cli compile --upload ~/Project-Root-Directory/firmware/sketch  
\* uses the default profile in sketch.yaml
OR  
arduino-app-cli app start ~/Project-Root-Directory/firmware && arduino-app-cli app stop ~/Project-Root Directory/firmware

Firmware/app.yaml contains:  
yaml  
name: Project Name
description: "Package read by the STM32 MCU, served over the Bridge to the ROS 2 node on Linux"  
icon: 📏  
ports: []  
bricks: []

Sketch.yaml sketch.yaml  
profiles:  
  &ensp;&ensp;default:  
  &ensp;&ensp;&ensp;&ensp;fqbn: arduino:zephyr:ventunoq  
  &ensp;&ensp;&ensp;&ensp;platforms:  
    &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;-platform: arduino:zephyr (1.0.0)  
    &ensp;&ensp;&ensp;&ensp;libraries:  
    &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- Arduino\_RouterBridge  
      &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- dir: ../libs/Arduino\_RouterBridge\_ROS  
      &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- MsgPack (0.4.2)  
      &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- DebugLog (0.8.4)  
      &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- ArxContainer (0.7.0)  
      &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- ArxTypeTraits (0.3.1)  
      &ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;&ensp;- default_profile: default
      
Typical File Tree for a sample Package with MPU ROS2 - MCU Sketch 

It includes a run.sh script that launch "does everything" in one command. It's at the root of ROS2-pub\_sub\-Trial/  
./run.sh --skip-flash     # MCU already programmed, saves the compile/upload time  
./run.sh --skip-build     # skip colcon
DELAY=5.0 ./run.sh        # seconds between arduino\_proxy and stm\_sub
ROS_SETUP=/opt/ros/<distro>/setup.bash ./run.sh

![Project File Tree](ROS2-pub_sub-Trial_file_tree.png)



Test Trials of Arduino Apps

Tips
Get FQBN $ arduino-cli core list

From Project Root Directory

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

Project-Root-Directory/  
├── README.md  
├── docs/xxx.png  
├── firmware/  
│   ├── app.yaml                  # lets arduino-app-cli flash it  
├── libs/  
│   │   └── README.md             # put Arduino\_RouterBridge\_ROS/ here|  
 &ensp;&ensp;&ensp;└── sketch/  
 &ensp;&ensp;&ensp;&ensp;&ensp;├── sketch.ino            # main file stays at the root of sketch/  
 ├── sketch.yaml # your profile (fqbn: &ensp;&ensp;&ensp;&ensp;&ensp;arduino:zephyr:ventunoq)  
   |     &ensp;&ensp;&ensp;&ensp;└── src/  
   │           &ensp;&ensp;&ensp;&ensp;├── driver.h          # HC-SR04  
      &ensp;&ensp;&ensp;&ensp;driver
   │           └── driver4.cpp  
   └── ros2_ws/src/ros2-package/   # ROS 2 package (unchanged)

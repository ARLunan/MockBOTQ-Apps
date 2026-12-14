This sketch created by Claude 5.5 Medium , revised from DFRObot Quadmotor Driver Shield, 
https://www.dfrobot.com/product-1513.html
https://wiki.dfrobot.com/dri0039/docs/18016

Troubleshooting 
Rebuild from the app folder with arduino-app-cli app start ., keeping the wheels off the ground.

For each motor, note which way it turns first and second. If one turns backward first, change its FWD entry to false.

If motor 2 still only turns one way or not at all, swap the M1 and M2 motor leads at the driver (power off). That shows whether the fault follows the motor or stays with channel 2 (pins 11 and 12, wiring or driver).
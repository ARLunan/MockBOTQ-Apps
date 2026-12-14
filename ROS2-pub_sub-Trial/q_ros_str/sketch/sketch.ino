// sketch.ino - VENTUNO Q, STM32H5 side
// Publishes an incrementing number on /stm_sub (std_msgs/Int32), starting at 10,
// +1 every second. LED_BUILTIN is ON for even numbers and OFF for odd numbers.
//
// NOTE: ros2ino call names are reconstructed from the library description
// (rclcpp-style API). If it fails to compile, copy the exact node/publisher
// declarations from the library's examples/int_pub.

#include <Arduino_RouterBridge.h>
#include <Arduino_RouterBridge_ROS.h>

ros2ino::Node node("stm_node");
auto pub = node.create_publisher<std_msgs::msg::Int32>("/stm_sub", 10);

const uint32_t PUBLISH_PERIOD_MS = 1000;
uint32_t lastPublish = 0;
int32_t  number = 10;

void setup() {
  Bridge.begin();
  Monitor.begin();
  pinMode(LED_BUILTIN, OUTPUT);
  node.begin();
}

void loop() {
  if (millis() - lastPublish >= PUBLISH_PERIOD_MS) {
    lastPublish = millis();

    std_msgs::msg::Int32 msg;
    msg.data = number;
    pub->publish(msg);

    // Even -> LED on, odd -> LED off (flip HIGH/LOW if your LED is active-low)
    digitalWrite(LED_BUILTIN, (number % 2 == 0) ? HIGH : LOW);

    Monitor.print("stm_sub: ");
    Monitor.println(number);
    number++;
  }
  node.spin_some();
}

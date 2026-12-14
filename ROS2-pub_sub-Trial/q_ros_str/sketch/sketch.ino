// sketch.ino - VENTUNO Q, STM32H5 side
//
// Publishes an Int32 on /stm_sub: starts at 10, +1 every second.
// LED_BUILTIN is ON for even numbers and OFF for odd numbers.
//
// Modeled on examples/int_pub of Arduino_RouterBridge_ROS. The node is
// created inside loop() (static) AFTER the ROS 2 proxy is available,
// because creating the publisher registers the topic through the proxy.
//
// Linux side must be running:  ros2 run arduino_router_ros arduino_proxy

#include <Arduino_RouterBridge_ROS.h>

#define START_VALUE         10
#define PUBLISH_INTERVAL_MS 1000

// Called by the library each time the publish timer fires; fills the message.
void publishNumber(std_msgs::msg::Int32 *val, void *arg) {
  (void)arg;

  static int32_t cnt = START_VALUE;

  val->data = cnt;
  digitalWrite(LED_BUILTIN, (cnt % 2 == 0) ? HIGH : LOW);  // even = on (flip if LED is active-low)

  Serial.print("stm_sub: ");
  Serial.println(cnt);

  cnt++;
}

class StmPub : public ros2ino::Node {
public:
  StmPub() : Node("stm_node") {
    ros2ino::Publisher<std_msgs::msg::Int32> *publisher_ =
        this->create_publisher<std_msgs::msg::Int32>("/stm_sub");
    this->create_wall_timer(PUBLISH_INTERVAL_MS,
                            (ros2ino::CallBack)publishNumber,
                            nullptr, publisher_);
  }
};

void setup() {
  Bridge.begin();
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);

  while (!ros2ino::available()) {
    Serial.println("No ROS 2 proxy available");
    delay(1000);
  }
}

void loop() {
  static StmPub node;
  ros2ino::spin(&node);   // runs the publish timer

  static unsigned long last_status = 0;
  if (millis() - last_status > 5000) {
    Serial.println("stm_pub running");
    last_status = millis();
  }
}

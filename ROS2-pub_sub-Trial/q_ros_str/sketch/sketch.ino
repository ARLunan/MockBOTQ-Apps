// sketch.ino - VENTUNO Q, STM32H5 side
//
// Publishes an Int32 on /stm_sub: starts at 10, +1 every second.
// LED_BUILTIN is ON for even numbers and OFF for odd numbers.
//
// LED status (so you can tell what the MCU is doing without a serial monitor):
//   fast blink (5 Hz)        waiting for arduino_proxy on the Linux side
//   3 quick flashes, pause   proxy reachable but topic registration FAILED; retrying
//   1 s on / 1 s off         running: publishing 10, 11, 12, ... (on = even)
//
// Modeled on examples/int_pub of Arduino_RouterBridge_ROS.
// IMPORTANT: the node must be a *static* object (as in the library examples).
// ros2ino::Node leaves its internal publisher/subscriber slot arrays
// uninitialized, so it relies on static storage being zero-initialized.
//
// Linux side must be running:  ros2 run arduino_router_ros arduino_proxy
// If you restart the proxy, reset the MCU too (re-flash or power-cycle).

#include <Arduino_RouterBridge_ROS.h>

#define START_VALUE         10
#define PUBLISH_INTERVAL_MS 1000

// Called by the library each time the publish timer fires; fills the message.
void publishNumber(std_msgs::msg::Int32 *val, void *arg) {
  (void)arg;

  static int32_t cnt = START_VALUE;

  val->data = cnt;
  digitalWrite(LED_BUILTIN, (cnt % 2 == 0) ? HIGH : LOW);  // even = on

  Serial.print("stm_sub: ");
  Serial.println(cnt);

  cnt++;
}

class StmPub : public ros2ino::Node {
public:
  StmPub() : Node("stm_node") {}

  // Registers the publisher and the publish timer through the proxy.
  // Safe to call again until it succeeds (a failed attempt is not stored).
  bool begin() {
    if (publisher_ != nullptr) return true;
    publisher_ = this->create_publisher<std_msgs::msg::Int32>("/stm_sub");
    if (publisher_ == nullptr) return false;
    this->create_wall_timer(PUBLISH_INTERVAL_MS,
                            (ros2ino::CallBack)publishNumber,
                            nullptr, publisher_);
    return true;
  }

private:
  ros2ino::Publisher<std_msgs::msg::Int32> *publisher_ = nullptr;
};

static void flashLed(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(120);
    digitalWrite(LED_BUILTIN, LOW);
    delay(180);
  }
}

// Fast blink until the proxy answers
static void waitForProxy() {
  static bool on = false;
  while (!ros2ino::available()) {
    on = !on;
    digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
    Serial.println("No ROS 2 proxy available");
    delay(200);
  }
  digitalWrite(LED_BUILTIN, LOW);
}

void setup() {
  Bridge.begin();
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  waitForProxy();
}

void loop() {
  static StmPub node;          // static: zero-initialized, as the library requires
  static bool registered = false;

  if (!registered) {
    registered = node.begin();
    if (!registered) {
      Serial.println("Topic registration failed; retrying");
      flashLed(3);
      delay(1500);
      return;
    }
    Serial.println("Publisher /stm_sub registered");
  }

  ros2ino::spin(&node);        // runs the publish timer
}

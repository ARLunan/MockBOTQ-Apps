#include <Arduino.h>
#line 1 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
const int E[4] = {3, 11, 5, 6};   // speed, M1..M4
const int M[4] = {4, 12, 8, 7};   // direction, M1..M4

// Level that means "forward" (true = HIGH). Flip any motor that turns the wrong way.
const bool FWD[4] = {true, true, true, true};

#line 7 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
void run(int i, bool forward, int speed);
#line 13 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
void stopMotor(int i);
#line 17 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
void blink(int count);
#line 26 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
void setup();
#line 36 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
void loop();
#line 7 "/home/arduino/ArduinoApps/MockBOTQ-Apps/Quad-Motor-Driver/sketch/sketch.ino"
void run(int i, bool forward, int speed) {
  bool level = forward ? FWD[i] : !FWD[i];
  digitalWrite(M[i], level ? HIGH : LOW);
  analogWrite(E[i], speed);
}

void stopMotor(int i) {
  analogWrite(E[i], 0);
}

void blink(int count) {
  for (int n = 0; n < count; n++) {
    digitalWrite(LED_BUILTIN, LOW);   // on
    delay(250);
    digitalWrite(LED_BUILTIN, HIGH);  // off
    delay(250);
  }
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  for (int i = 0; i < 4; i++) {
    pinMode(M[i], OUTPUT);
    pinMode(E[i], OUTPUT);
    stopMotor(i);
  }
}

void loop() {
  for (int i = 0; i < 4; i++) {
    blink(i + 1);          // blink count = motor number
    delay(500);
    run(i, true, 100);     // forward
    delay(2000);
    stopMotor(i);
    delay(1000);
    run(i, false, 100);    // backward
    delay(2000);
    stopMotor(i);
    delay(2000);
  }
}

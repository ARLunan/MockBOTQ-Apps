// Blink + pot-controlled brightness for Arduino VENTUNO Q (Arduino App Lab)
//
// Wiring (3.3 V logic on the UNO-style headers):
//   LED anode (long leg) -> 220-330 ohm resistor -> D9 (PWM pin, marked ~D9)
//   LED cathode (short leg) -> GND
//   Potentiometer: one outer pin -> 3V3, other outer pin -> GND, wiper (middle) -> A0
//   (Use the 3V3 pin, not 5V: A0/A1 are not 5 V tolerant on VENTUNO Q.)

const int LED_PIN = 10;       // PWM-capable digital pin
const int POT_PIN = A0;      // analog input

const unsigned long BLINK_INTERVAL_MS = 500;  // time ON, then time OFF

bool ledOn = false;
unsigned long lastToggle = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(10);    // pot reads 0..1023
  analogWriteResolution(8);    // PWM duty 0..255
}

void loop() {
  // Read the pot continuously so brightness changes are immediate,
  // even in the middle of a blink.
  int potValue   = analogRead(POT_PIN);                 // 0..1023
  int brightness = map(potValue, 0, 1023, 0, 255);      // 0..255

  // Non-blocking blink timing (no delay(), so the pot stays responsive)
  unsigned long now = millis();
  if (now - lastToggle >= BLINK_INTERVAL_MS) {
    lastToggle = now;
    ledOn = !ledOn;
  }

  analogWrite(LED_PIN, ledOn ? brightness : 0);
}

/*!
* Test Motors for correct direction and speed, created by Claude 5.5 Medium Dec 12, 2026*
* Eech motor in turn 1,2,3,4 will run forward for 2 seconds, then stop for 1 second, then run backward for 2 seconds, then stop for 2 seconds. The LED will blink the number of times corresponding to the motor number before each motor runs.
*
* Based on Motor Drive by DFRobot, see https://www.dfrobot.com/wiki/index.php/Motor_Driver_Shield_SKU:_DRI0001 
* @file QuadMotorDriverShield.ino
* @brief QuadMotorDriverShield.ino  Motor control program
*
* Every 2 seconds to control motor positive inversion
*
* Revised for Left Right Front M1 M3 Rear M3 M4 
*
* @author linfeng(490289303@qq.com)
* @version  V1.0
* @date  2016-4-5
*/



const int E[4] = {3, 11, 5, 6};   // speed, M1..M4
const int M[4] = {4, 12, 8, 7};   // direction, M1..M4

// Level that means "forward" (true = HIGH). Flip any motor that turns the wrong way.
const bool FWD[4] = {true, true, true, true};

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
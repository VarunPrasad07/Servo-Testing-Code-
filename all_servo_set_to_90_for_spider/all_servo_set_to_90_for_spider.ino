/*
  PCA9685 - Set ALL 12 servos to 90 degrees (neutral position)
  ------------------------------------------------------------------
  Use this BEFORE mounting legs, to physically align each horn at
  90 degrees. Upload this, let servos settle at 90, THEN attach the
  servo horns/legs so everything starts from the same neutral pose.

  WIRING:
    PCA9685 VCC -> Nano 5V
    PCA9685 GND -> Nano GND
    PCA9685 SDA -> Nano A4
    PCA9685 SCL -> Nano A5
    PCA9685 V+  -> separate 5-6V supply (servo power), GND common with Nano
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN   102   // pulse length at 0 degrees
#define SERVOMAX   512   // pulse length at 180 degrees
#define SERVO_FREQ 50    // analog servos run at ~50 Hz

int angleToPulse(float angle) {
  angle = constrain(angle, 0, 180);
  return (int)map((long)round(angle), 0, 180, SERVOMIN, SERVOMAX);
}

void setup() {
  Serial.begin(9600);

  Wire.begin();
  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ);
  delay(10);

  // Set channels 0 to 11 (all 12 servos) to 90 degrees
  for (int ch = 0; ch < 12; ch++) {
    pwm.setPWM(ch, 0, angleToPulse(90));
  }

  Serial.println("All 12 servos set to 90 degrees.");
}

void loop() {
  // nothing here - servos just hold at 90 degrees
}

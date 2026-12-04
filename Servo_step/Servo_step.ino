#include <Servo.h>

Servo myServo;

#define SERVO_PIN 9

void setup() {
  myServo.attach(SERVO_PIN);
}

void loop() {

  // Rotate from 0 to 180 degrees
  for (int angle = 0; angle <= 180; angle++) {
    myServo.write(angle);
    delay(15);
  }

  delay(1000);

  // Rotate from 180 to 0 degrees
  for (int angle = 180; angle >= 0; angle--) {
    myServo.write(angle);
    delay(15);
  }

  delay(1000);
}

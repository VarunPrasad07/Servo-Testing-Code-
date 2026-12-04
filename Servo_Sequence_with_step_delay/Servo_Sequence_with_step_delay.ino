#include <Servo.h>

Servo servo1;
Servo servo2;

void setup() {
  servo1.attach(9);
  servo2.attach(10);
}

void loop() {

  // Servo 1: 0 to 180
  for (int angle = 0; angle <= 180; angle++) {
    servo1.write(angle);
    delay(15);
  }

  // Servo 2: 0 to 180
  for (int angle = 0; angle <= 180; angle++) {
    servo2.write(angle);
    delay(15);
  }

  // Servo 1: 180 to 0
  for (int angle = 180; angle >= 0; angle--) {
    servo1.write(angle);
    delay(15);
  }

  // Servo 2: 180 to 0
  for (int angle = 180; angle >= 0; angle--) {
    servo2.write(angle);
    delay(15);
  }

}

#include <Servo.h>

Servo myServo;
char data;

void setup() {
  Serial.begin(9600);
  myServo.attach(2);
  myServo.write(0);
  Serial.println("Press 1 -> 90 degree");
  Serial.println("Press 0 -> 0 degree");
}

void loop() {
  if (Serial.available()) {
    data = Serial.read();

    if (data == '1') {
      myServo.write(90);
    }
    else if (data == '0') {
      myServo.write(0);
    }
  }
}

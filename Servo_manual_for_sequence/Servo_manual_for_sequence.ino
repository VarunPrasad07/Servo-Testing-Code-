#include <Servo.h>

Servo servo1;
Servo servo2;

int angle1 = 0;
int angle2 = 0;

void setup() {
  Serial.begin(9600);

  servo1.attach(9);
  servo2.attach(10);

  servo1.write(0);
  servo2.write(0);

  Serial.println("\n==============================");
  Serial.println("    TWO SERVO CONTROL PANEL");
  Serial.println("==============================");

  Serial.println("1 - Control Servo 1");
  Serial.println("2 - Control Servo 2");
  Serial.println("3 - Control Both Servos");
  Serial.println("4 - Reset Both Servos");
  Serial.println("5 - Display Current Angles");

  Serial.println("==============================");
  Serial.println("Enter your choice:");
}

void loop() {

  if (Serial.available()) {

    int choice = Serial.parseInt();

    switch (choice) {

      case 1:
        Serial.println("Enter Servo 1 Angle (0-180):");
        while (Serial.available() == 0);
        angle1 = constrain(Serial.parseInt(), 0, 180);
        servo1.write(angle1);
        Serial.println("Servo 1 Moved!");
        break;

      case 2:
        Serial.println("Enter Servo 2 Angle (0-180):");
        while (Serial.available() == 0);
        angle2 = constrain(Serial.parseInt(), 0, 180);
        servo2.write(angle2);
        Serial.println("Servo 2 Moved!");
        break;

      case 3:
        Serial.println("Enter Angle for Both Servos:");
        while (Serial.available() == 0);
        angle1 = constrain(Serial.parseInt(), 0, 180);
        angle2 = angle1;

        servo1.write(angle1);
        servo2.write(angle2);

        Serial.println("Both Servos Moved!");
        break;

      case 4:
        angle1 = 0;
        angle2 = 0;

        servo1.write(0);
        servo2.write(0);

        Serial.println("Both Servos Reset to 0!");
        break;

      case 5:
        Serial.print("Servo 1 Angle: ");
        Serial.println(angle1);

        Serial.print("Servo 2 Angle: ");
        Serial.println(angle2);
        break;

      default:
        Serial.println("Invalid Choice!");
    }

    while (Serial.available()) {
      Serial.read();
    }

    Serial.println("\nEnter your choice:");
  }
}

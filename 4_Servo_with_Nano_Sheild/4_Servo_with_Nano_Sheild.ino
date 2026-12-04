#include <Servo.h>

Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;

int angle[4] = {0, 0, 0, 0};

void showMenu() {

  Serial.println("\n================================");
  Serial.println("       4 SERVO CONTROL PANEL");
  Serial.println("================================");

  Serial.println("1 - Control Servo 1");
  Serial.println("2 - Control Servo 2");
  Serial.println("3 - Control Servo 3");
  Serial.println("4 - Control Servo 4");
  Serial.println("5 - Control All Servos");
  Serial.println("6 - Reset All Servos");
  Serial.println("7 - Show Current Positions");

  Serial.println("================================");
  Serial.println("Enter Your Choice:");
}

void setup() {

  Serial.begin(9600);

  servo1.attach(3);
  servo2.attach(5);
  servo3.attach(6);
  servo4.attach(9);

  servo1.write(0);
  servo2.write(0);
  servo3.write(0);
  servo4.write(0);

  Serial.println("4 Servo System Initialized!");

  showMenu();
}

void loop() {

  if (Serial.available()) {

    int choice = Serial.parseInt();

    if (choice >= 1 && choice <= 4) {

      Serial.print("Enter Angle for Servo ");
      Serial.print(choice);
      Serial.println(" (0-180):");

      while (Serial.available() == 0);

      int newAngle = constrain(Serial.parseInt(), 0, 180);

      angle[choice - 1] = newAngle;

      switch (choice) {
        case 1: servo1.write(newAngle); break;
        case 2: servo2.write(newAngle); break;
        case 3: servo3.write(newAngle); break;
        case 4: servo4.write(newAngle); break;
      }

      Serial.println("Servo Position Updated!");
    }

    else if (choice == 5) {

      Serial.println("Enter Common Angle (0-180):");

      while (Serial.available() == 0);

      int newAngle = constrain(Serial.parseInt(), 0, 180);

      for (int i = 0; i < 4; i++) {
        angle[i] = newAngle;
      }

      servo1.write(newAngle);
      servo2.write(newAngle);
      servo3.write(newAngle);
      servo4.write(newAngle);

      Serial.println("All Servos Updated!");
    }

    else if (choice == 6) {

      for (int i = 0; i < 4; i++) {
        angle[i] = 0;
      }

      servo1.write(0);
      servo2.write(0);
      servo3.write(0);
      servo4.write(0);

      Serial.println("All Servos Reset to 0!");
    }

    else if (choice == 7) {

      for (int i = 0; i < 4; i++) {
        Serial.print("Servo ");
        Serial.print(i + 1);
        Serial.print(" : ");
        Serial.print(angle[i]);
        Serial.println(" Degrees");
      }
    }

    else {
      Serial.println("Invalid Choice!");
    }

    while (Serial.available()) {
      Serial.read();
    }

    showMenu();
  }
}

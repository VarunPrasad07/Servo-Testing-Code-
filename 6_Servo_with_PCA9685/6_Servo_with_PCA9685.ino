#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

#define SERVOMIN  110
#define SERVOMAX  500

int angles[6] = {0, 0, 0, 0, 0, 0};

void setServo(int channel, int angle) {

  angle = constrain(angle, 0, 180);

  int pulse = map(angle, 0, 180, SERVOMIN, SERVOMAX);

  pwm.setPWM(channel, 0, pulse);

  angles[channel] = angle;
}

void showMenu() {

  Serial.println("\n================================");
  Serial.println("      6 SERVO CONTROL PANEL");
  Serial.println("================================");

  Serial.println("1 - Servo 1");
  Serial.println("2 - Servo 2");
  Serial.println("3 - Servo 3");
  Serial.println("4 - Servo 4");
  Serial.println("5 - Servo 5");
  Serial.println("6 - Servo 6");

  Serial.println("--------------------------------");

  Serial.println("7 - Control All Servos");
  Serial.println("8 - Reset All Servos");
  Serial.println("9 - Display Servo Positions");

  Serial.println("================================");
  Serial.println("Enter Your Choice:");
}

void setup() {

  Serial.begin(9600);

  pwm.begin();

  pwm.setPWMFreq(50);

  delay(500);

  for (int i = 0; i < 6; i++) {
    setServo(i, 0);
  }

  Serial.println("PCA9685 Initialized!");
  Serial.println("Six Servo Motors Ready!");

  showMenu();
}

void loop() {

  if (Serial.available()) {

    int choice = Serial.parseInt();

    if (choice >= 1 && choice <= 6) {

      Serial.print("Enter Angle for Servo ");
      Serial.print(choice);
      Serial.println(" (0-180):");

      while (Serial.available() == 0);

      int angle = Serial.parseInt();

      setServo(choice - 1, angle);

      Serial.println("Servo Position Updated!");
    }

    else if (choice == 7) {

      Serial.println("Enter Common Angle (0-180):");

      while (Serial.available() == 0);

      int angle = constrain(Serial.parseInt(), 0, 180);

      for (int i = 0; i < 6; i++) {

        setServo(i, angle);

      }

      Serial.println("All Six Servos Updated!");
    }

    else if (choice == 8) {

      for (int i = 0; i < 6; i++) {

        setServo(i, 0);

      }

      Serial.println("All Servos Reset to 0 Degrees!");
    }

    else if (choice == 9) {

      Serial.println("\nCurrent Servo Positions:");

      for (int i = 0; i < 6; i++) {

        Serial.print("Servo ");
        Serial.print(i + 1);
        Serial.print(" : ");
        Serial.print(angles[i]);
        Serial.println(" Degrees");

      }
    }

    else {

      Serial.println("Invalid Selection!");

    }

    while (Serial.available()) {
      Serial.read();
    }

    showMenu();
  }
}

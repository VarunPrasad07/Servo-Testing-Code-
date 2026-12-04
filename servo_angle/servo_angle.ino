#include <Servo.h>

Servo myServo;

const int SERVO_PIN = 9;
const int MOVE_DELAY = 15;

int currentAngle = 90;

void setup() {
myServo.attach(SERVO_PIN);
myServo.write(currentAngle);

delay(500);

Serial.println("Arduino Servo Control");
Serial.println("---------------------");
Serial.println("Enter an angle between 0 and 180:");
Serial.print("Current angle: ");
Serial.println(currentAngle);
}

void loop() {
if (Serial.available() > 0) {

String input = Serial.readStringUntil('\n');
input.trim();

// Check whether the input is a valid integer.
bool validInput = input.length() > 0;

for (unsigned int i = 0; i < input.length(); i++) {
  if (i == 0 && input[i] == '+') {
    if (input.length() == 1) {
      validInput = false;
    }
    continue;
  }

  if (input[i] < '0' || input[i] > '9') {
    validInput = false;
    break;
  }
}

if (!validInput) {
  Serial.println("Invalid input. Enter an integer from 0 to 180.");
  return;
}

int targetAngle = input.toInt();

if (targetAngle < 0 || targetAngle > 180) {
  Serial.println("Invalid angle! Enter a value from 0 to 180.");
  return;
}

Serial.print("Moving from ");
Serial.print(currentAngle);
Serial.print(" degrees to ");
Serial.print(targetAngle);
Serial.println(" degrees.");

if (targetAngle > currentAngle) {
  for (int pos = currentAngle; pos <= targetAngle; pos++) {
    myServo.write(pos);
    delay(MOVE_DELAY);
  }
} else if (targetAngle < currentAngle) {
  for (int pos = currentAngle; pos >= targetAngle; pos--) {
    myServo.write(pos);
    delay(MOVE_DELAY);
  }
}

currentAngle = targetAngle;

Serial.print("Servo reached target angle: ");
Serial.println(currentAngle);

Serial.println("Enter another angle (0-180):");


}
}

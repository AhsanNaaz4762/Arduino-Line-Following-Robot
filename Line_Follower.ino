#include <Arduino.h>

// 5 IR Sensors
#define S1 A0
#define S2 A1
#define S3 A2
#define S4 A3
#define S5 A4

// L298N Motor Driver
#define ENA 6
#define IN1 11
#define IN2 10

#define ENB 5
#define IN3 9
#define IN4 8

#define BLACK 0

// Motor speeds: 0 to 255
int BASE_SPEED = 130;
int MIN_SPEED = 65;
int MAX_SPEED = 200;

// PID values - starting values
float Kp = 22.0;
float Kd = 12.0;

int previousError = 0;
int lastDirection = 0;

// LEFT MOTOR = B CHANNEL
// RIGHT MOTOR = A CHANNEL

void motor(int in1, int in2, int enablePin, int speedValue) {
  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  }
  else if (speedValue < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  }
  else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  analogWrite(enablePin, abs(speedValue));
}

void drive(int leftSpeed, int rightSpeed) {
  motor(IN3, IN4, ENB, leftSpeed);
  motor(IN1, IN2, ENA, rightSpeed);
}

void stopMotors() {
  drive(0, 0);
}

void setup() {
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();
  delay(1000);
}

void loop() {

  int s1 = digitalRead(S1);
  int s2 = digitalRead(S2);
  int s3 = digitalRead(S3);
  int s4 = digitalRead(S4);
  int s5 = digitalRead(S5);

  int b1 = (s1 == BLACK);
  int b2 = (s2 == BLACK);
  int b3 = (s3 == BLACK);
  int b4 = (s4 == BLACK);
  int b5 = (s5 == BLACK);

  int active = b1 + b2 + b3 + b4 + b5;

  // Line lost: search in last known direction
  if (active == 0) {
    if (lastDirection == -1) {
      drive(90, -90);
    }
    else if (lastDirection == 1) {
      drive(-90, 90);
    }
    else {
      stopMotors();
    }
    return;
  }

  // Calculate line position
  int error = (-4 * b1) + (-2 * b2)
              + (0 * b3) + (2 * b4)
              + (4 * b5);

  if (error < 0) lastDirection = -1;
  if (error > 0) lastDirection = 1;

  int derivative = error - previousError;
  previousError = error;

  float correction = (Kp * error) + (Kd * derivative);

  correction = constrain(correction, -110, 110);

  // Reduce speed during turns
  int base = BASE_SPEED;

  if (abs(error) >= 4) {
    base = MIN_SPEED;
  }
  else if (abs(error) >= 2) {
    base = BASE_SPEED - 20;
  }

  int leftSpeed = base - correction;
  int rightSpeed = base + correction;

  leftSpeed = constrain(leftSpeed, 0, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, 0, MAX_SPEED);

  drive(leftSpeed, rightSpeed);
}

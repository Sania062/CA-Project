#include <Servo.h>
// ==================================================
// LINE FOLLOWING ROBOT - OBSTACLE => STOP => WAIT UNTIL CLEAR => CONTINUE
// Arduino UNO + L298N + 2 IR + HC-SR04 + SG90
//
// What happens when an obstacle is detected:
//   1. The car stops immediately
//   2. It stays stopped for as long as the obstacle is in front of it
//   3. As soon as the obstacle is removed, it continues line following
// ==================================================

// ========== PIN CONFIGURATION ==========
// IR sensors
#define LEFT_IR  2
#define RIGHT_IR 4
// L298N motor driver
#define ENA 11
#define IN1 9
#define IN2 8
#define IN3 7
#define IN4 6
#define ENB 5
// Ultrasonic sensor
#define TRIG_PIN A0
#define ECHO_PIN A1
// Servo motor
#define SERVO_PIN 12
// ========== SERVO SETTINGS ==========
Servo scanner;
const int CENTER_ANGLE = 90;
// ========== OBSTACLE SETTINGS ==========
int Set = 20;                          // obstacle detected when closer than this (cm)
int RESUME_CM = 25;                    // continue when the way ahead is farther than this
int CLEAR_READINGS = 2;                // this many clear readings in a row (about 0.1 s) before moving
const unsigned long CHECK_INTERVAL_MS = 60;
int distance_F = 0;
unsigned long lastCheck = 0;
int hits = 0;
// ========== MOTOR SPEEDS ==========
int forwardSpeed = 150;
int outerSpeed = 170;
int innerSpeed = -60;
// ========== LINE FOLLOWING SETTINGS ==========
#define MANUAL_BLACK HIGH
int BLACK_LEVEL = MANUAL_BLACK;
bool LEFT_REVERSED = false;
bool RIGHT_REVERSED = false;
// ==================================================
// MOTOR CONTROL FUNCTIONS
// ==================================================

void leftMotor(int speedValue) {
  speedValue = constrain(speedValue, -255, 255);
  if (LEFT_REVERSED) {
    speedValue = -speedValue;
  }

  if (speedValue > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  }
  else if (speedValue < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }

  analogWrite(ENA, abs(speedValue));
}

void rightMotor(int speedValue) {
  speedValue = constrain(speedValue, -255, 255);
  if (RIGHT_REVERSED) {
    speedValue = -speedValue;
  }

  if (speedValue > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  }
  else if (speedValue < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
  else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }

  analogWrite(ENB, abs(speedValue));
}
void Stop() {
  leftMotor(0);
  rightMotor(0);
}

void forword() {
  leftMotor(forwardSpeed);
  rightMotor(forwardSpeed);
}

// ==================================================
// LINE FOLLOWING FUNCTIONS
// ==================================================
void steerLeft() {
  leftMotor(innerSpeed);
  rightMotor(outerSpeed);
}

void steerRight() {
  leftMotor(outerSpeed);
  rightMotor(innerSpeed);
}

void lineFollowing() {
  int leftValue = digitalRead(LEFT_IR);
  int rightValue = digitalRead(RIGHT_IR);
  bool leftBlack = (leftValue == BLACK_LEVEL);
  bool rightBlack = (rightValue == BLACK_LEVEL);
  // Both sensors on white
  if (!leftBlack && !rightBlack) {
    forword();
  }
  // Left sensor on black
  else if (leftBlack && !rightBlack) {
    steerRight();
  }
  // Right sensor on black
  else if (!leftBlack && rightBlack) {
    steerLeft();
  }
  // Both sensors on black
  else {
    forword();
  }
}

// ==================================================
// ULTRASONIC SENSOR
// ==================================================
long Ultrasonic_read() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  // 12000 us timeout (about 2 m) keeps the loop fast
  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 12000);
  // No echo received
  if (duration == 0) {
    return 400;
  }
  long distance = duration / 29 / 2;
  return distance;
}
// ==================================================
// OBSTACLE RESPONSE: STOP, WAIT UNTIL CLEAR, CONTINUE
// ==================================================
void handleObstacle() {
  Stop();
  Serial.println("Obstacle detected - stopped, waiting for it to be removed");
  int clearReadings = 0;
  // Stay stopped until the way ahead is clear
  while (clearReadings < CLEAR_READINGS) {
    int d = Ultrasonic_read();
    if (d > RESUME_CM) {
      clearReadings++;
    } else {
      clearReadings = 0;             // still blocked, start counting again
    }
    delay(50);
  }
  Serial.println("Path clear - continuing");
  hits = 0;
  lastCheck = millis();
}
// ==================================================
// SETUP
// ==================================================
void setup() {
  Serial.begin(9600);
  // IR sensors
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  // L298N motor driver
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  // Ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);
  // Servo (kept centered, looking straight ahead)
  scanner.attach(SERVO_PIN);

  scanner.write(CENTER_ANGLE);
  // Stop motors initially
  Stop();
  delay(1000);
  Serial.println("Robot ready!");
}

// ==================================================
// MAIN LOOP
// ==================================================
void loop() {
  // Measure the front distance every CHECK_INTERVAL_MS
  if (millis() - lastCheck >= CHECK_INTERVAL_MS) {
    lastCheck = millis();
    distance_F = Ultrasonic_read();
    // Two close readings in a row, to avoid false stops
    if (distance_F <= Set) {
      hits++;
    } else {
      hits = 0;
    }
    if (hits >= 2) {
      hits = 0;
      handleObstacle();
      return;
    }
  }
  // No obstacle: continue line following
  lineFollowing();
}
#include <Arduino.h>

const int irPins[5] = {26, 27, 14, 12, 13};  // Leftmost (S1) to rightmost (S5)

// DRV8833 pins
const int leftIn1 = 33, leftIn2 = 32;
const int rightIn1 = 35, rightIn2 = 34;

float Kp = 0.65;   // Start here — increase until it wobbles
float Ki = 0.001;  // Small integral
float Kd = 1.7;    // Dampens oscillation

int baseSpeed = 145;   // Straight speed (adjust to your motors)
int maxSpeed = 255;

int lastError = 0;
float integral = 0;
bool running = false;

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 5; i++) pinMode(irPins[i], INPUT);
  
  pinMode(leftIn1, OUTPUT); pinMode(leftIn2, OUTPUT);
  pinMode(rightIn1, OUTPUT); pinMode(rightIn2, OUTPUT);
  
  Serial.println("=== ESP32 5ch PID Line Follower ===");
  Serial.println("Send 's' to start/stop, 'p' to increase Kp, 'm' to decrease Kp");
  
  // Quick motor test (forward)
  setMotor(leftIn1, leftIn2, 100, true);
  setMotor(rightIn1, rightIn2, 100, true);
  delay(1500);
  stopMotors();
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's') running = !running;
    if (c == 'p') { Kp += 0.05; Serial.print("Kp = "); Serial.println(Kp); }
    if (c == 'm') { Kp -= 0.05; Serial.print("Kp = "); Serial.println(Kp); }
  }
  
  if (running) {
    pidControl();
  } else {
    stopMotors();
  }
  delay(5);  // ~200 Hz loop — fast enough
}

int getPosition() {
  long weighted = 0;
  int sum = 0;
  for (int i = 0; i < 5; i++) {
    int val = digitalRead(irPins[i]);  // 1 = on black line
    weighted += (long)val * (i * 1000L);  // 0, 1000, 2000, 3000, 4000
    sum += val;
  }
  if (sum == 0) return -1;  // line lost
  return weighted / sum;  // 0–4000, center = 2000
}

void pidControl() {
  int position = getPosition();
  if (position == -1) {
    stopMotors();
    Serial.println("Line lost!");
    return;
  }
  
  int error = 2000 - position;
  integral += error;
  integral = constrain(integral, -400, 400);  // anti-windup (like video)
  
  int derivative = error - lastError;
  lastError = error;
  
  float correction = Kp * error + Ki * integral + Kd * derivative;
  
  int leftSpeed = baseSpeed + correction;
  int rightSpeed = baseSpeed - correction;
  
  leftSpeed = constrain(leftSpeed, 0, maxSpeed);
  rightSpeed = constrain(rightSpeed, 0, maxSpeed);
  
  setMotor(leftIn1, leftIn2, leftSpeed, true);
  setMotor(rightIn1, rightIn2, rightSpeed, true);
  
  // Debug every 20 loops
  static int cnt = 0;
  if (cnt++ % 20 == 0) {
    Serial.printf("Pos:%d Err:%d Corr:%.1f L:%d R:%d\n", position, error, correction, leftSpeed, rightSpeed);
  }
}

void setMotor(int in1, int in2, int speed, bool forward) {
  if (forward) {
    analogWrite(in1, speed);
    digitalWrite(in2, LOW);
  } else {
    analogWrite(in2, speed);
    digitalWrite(in1, LOW);
  }
}

void stopMotors() {
  digitalWrite(leftIn1, LOW); digitalWrite(leftIn2, LOW);
  digitalWrite(rightIn1, LOW); digitalWrite(rightIn2, LOW);
}
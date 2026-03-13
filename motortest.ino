/**
 * SIMPLE MOTOR TEST CODE for DRV8833
 * Tests both motors in various patterns
 * No IR sensor needed
 */

// Motor Control Pins
#define LEFT_FORWARD  12  // IN1
#define LEFT_REVERSE  13  // IN2  
#define RIGHT_FORWARD 14  // IN3
#define RIGHT_REVERSE 15  // IN4

// Built-in LED for status
#define LED_BUILTIN 2

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("=== MOTOR TEST STARTING ===");
  
  // Configure motor pins as outputs
  pinMode(LEFT_FORWARD, OUTPUT);
  pinMode(LEFT_REVERSE, OUTPUT);
  pinMode(RIGHT_FORWARD, OUTPUT);
  pinMode(RIGHT_REVERSE, OUTPUT);
  
  // Configure LED pin
  pinMode(LED_BUILTIN, OUTPUT);
  
  // Stop all motors initially
  stopMotors();
  
  Serial.println("Motors initialized. Starting tests in 2 seconds...");
  delay(2000);
}

void loop() {
  // Run through all test patterns
  testSequence();
}

void testSequence() {
  // Test 1: Both motors forward
  Serial.println("TEST 1: Both Motors FORWARD");
  bothMotorsForward();
  delay(2000);
  
  // Test 2: Both motors reverse
  Serial.println("TEST 2: Both Motors REVERSE");
  bothMotorsReverse();
  delay(2000);
  
  // Test 3: Left forward, right reverse (spin left)
  Serial.println("TEST 3: Spin LEFT (pivot)");
  leftForwardRightReverse();
  delay(2000);
  
  // Test 4: Left reverse, right forward (spin right)
  Serial.println("TEST 4: Spin RIGHT (pivot)");
  leftReverseRightForward();
  delay(2000);
  
  // Test 5: Stop and blink LED
  Serial.println("TEST 5: STOP - Blinking LED");
  stopMotors();
  blinkLED(5);  // Blink 5 times
  
  // Test 6: Left motor only
  Serial.println("TEST 6: Left Motor ONLY");
  leftMotorOnly();
  delay(1500);
  
  // Test 7: Right motor only
  Serial.println("TEST 7: Right Motor ONLY");
  rightMotorOnly();
  delay(1500);
  
  // Test 8: Alternating pattern
  Serial.println("TEST 8: Alternating Pattern");
  for (int i = 0; i < 4; i++) {
    bothMotorsForward();
    delay(500);
    bothMotorsReverse();
    delay(500);
  }
  
  // Test 9: Figure 8 pattern (slow)
  Serial.println("TEST 9: Figure 8 Pattern");
  for (int i = 0; i < 2; i++) {
    // Right turn
    leftForwardRightReverse();
    delay(1000);
    // Left turn
    leftReverseRightForward();
    delay(1000);
  }
  
  // Stop and wait before repeating
  stopMotors();
  Serial.println("=== TEST CYCLE COMPLETE ===");
  Serial.println("Restarting in 3 seconds...");
  delay(3000);
}

// ============ MOTOR CONTROL FUNCTIONS ============

void bothMotorsForward() {
  Serial.println("  → Both FORWARD");
  digitalWrite(LEFT_FORWARD, HIGH);
  digitalWrite(LEFT_REVERSE, LOW);
  digitalWrite(RIGHT_FORWARD, HIGH);
  digitalWrite(RIGHT_REVERSE, LOW);
  digitalWrite(LED_BUILTIN, HIGH);  // LED on when moving
}

void bothMotorsReverse() {
  Serial.println("  → Both REVERSE");
  digitalWrite(LEFT_FORWARD, LOW);
  digitalWrite(LEFT_REVERSE, HIGH);
  digitalWrite(RIGHT_FORWARD, LOW);
  digitalWrite(RIGHT_REVERSE, HIGH);
  digitalWrite(LED_BUILTIN, HIGH);
}

void leftForwardRightReverse() {
  Serial.println("  → Spinning LEFT");
  digitalWrite(LEFT_FORWARD, HIGH);
  digitalWrite(LEFT_REVERSE, LOW);
  digitalWrite(RIGHT_FORWARD, LOW);
  digitalWrite(RIGHT_REVERSE, HIGH);
  digitalWrite(LED_BUILTIN, HIGH);
}

void leftReverseRightForward() {
  Serial.println("  → Spinning RIGHT");
  digitalWrite(LEFT_FORWARD, LOW);
  digitalWrite(LEFT_REVERSE, HIGH);
  digitalWrite(RIGHT_FORWARD, HIGH);
  digitalWrite(RIGHT_REVERSE, LOW);
  digitalWrite(LED_BUILTIN, HIGH);
}

void leftMotorOnly() {
  Serial.println("  → Left motor only");
  digitalWrite(LEFT_FORWARD, HIGH);
  digitalWrite(LEFT_REVERSE, LOW);
  digitalWrite(RIGHT_FORWARD, LOW);
  digitalWrite(RIGHT_REVERSE, LOW);
  digitalWrite(LED_BUILTIN, HIGH);
}

void rightMotorOnly() {
  Serial.println("  → Right motor only");
  digitalWrite(LEFT_FORWARD, LOW);
  digitalWrite(LEFT_REVERSE, LOW);
  digitalWrite(RIGHT_FORWARD, HIGH);
  digitalWrite(RIGHT_REVERSE, LOW);
  digitalWrite(LED_BUILTIN, HIGH);
}

void stopMotors() {
  Serial.println("  → STOP");
  digitalWrite(LEFT_FORWARD, LOW);
  digitalWrite(LEFT_REVERSE, LOW);
  digitalWrite(RIGHT_FORWARD, LOW);
  digitalWrite(RIGHT_REVERSE, LOW);
  digitalWrite(LED_BUILTIN, LOW);
}

void blinkLED(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(200);
    digitalWrite(LED_BUILTIN, LOW);
    delay(200);
  }
}

// ============ MANUAL CONTROL VIA SERIAL ============

// Uncomment this function if you want manual control via Serial Monitor
/*
void serialControl() {
  if (Serial.available()) {
    char command = Serial.read();
    
    switch(command) {
      case 'f':  // forward
        bothMotorsForward();
        Serial.println("Forward");
        break;
      case 'b':  // backward
        bothMotorsReverse();
        Serial.println("Backward");
        break;
      case 'l':  // left
        leftForwardRightReverse();
        Serial.println("Left");
        break;
      case 'r':  // right
        leftReverseRightForward();
        Serial.println("Right");
        break;
      case 's':  // stop
        stopMotors();
        Serial.println("Stop");
        break;
      case '1':  // left only
        leftMotorOnly();
        Serial.println("Left only");
        break;
      case '2':  // right only
        rightMotorOnly();
        Serial.println("Right only");
        break;
    }
  }
}
*/
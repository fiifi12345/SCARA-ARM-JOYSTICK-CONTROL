#include <Servo.h>

// Servo Objects
Servo base;      // Servo 1
Servo shoulder;  // Servo 2
Servo elbow;     // Servo 3
Servo gripper;   // Servo 4

// Positions (Using float for precision)
float basePos = 90.0;
float shoulderPos = 90.0;
float elbowPos = 90.0;

// Gripper Logic
bool gripperClosed = false;
int lastButtonState = HIGH;

void setup() {
  base.attach(6);
  shoulder.attach(9);
  elbow.attach(10);
  gripper.attach(11);
  pinMode(4, INPUT_PULLUP);

  // Home positions
  base.write(basePos);
  shoulder.write(shoulderPos);
  elbow.write(elbowPos);
  gripper.write(90);
}

void loop() {
  int xVal = analogRead(A0); 
  int yVal = analogRead(A1); 
  int button = digitalRead(4);

  // 1. BASE ROTATION (Up=Right, Down=Left)
  if (yVal < 400) basePos -= 0.4; 
  if (yVal > 600) basePos += 0.4;

  // 2. ARM UP/DOWN (Left=Up, Right=Down)
  if (xVal < 400) { 
    shoulderPos += 0.4; 
    elbowPos += 0.4;
  }
  if (xVal > 600) { 
    shoulderPos -= 0.4;
    elbowPos -= 0.4;
  }

  // 3. FIXED CONSTRAINTS
  basePos = constrain(basePos, 0, 180);
  shoulderPos = constrain(shoulderPos, 0, 180);
  elbowPos = constrain(elbowPos, 0, 180);

  // 4. Update Servos
  base.write(basePos);
  shoulder.write(shoulderPos);
  elbow.write(elbowPos);

  // 5. Gripper
  if (button == LOW && lastButtonState == HIGH) {
    gripperClosed = !gripperClosed;
    if (gripperClosed) gripper.write(10); 
    else gripper.write(120);
    delay(250); 
  }
  lastButtonState = button;

  delay(10);
}

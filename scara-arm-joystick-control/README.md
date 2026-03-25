# SCARA Arm Joystick Control

A basic Arduino-based SCARA arm project controlled with a joystick and push button.  
This project uses servo motors to control:

- Base rotation
- Shoulder movement
- Elbow movement
- Gripper open/close

## Project Description

This is a simple hobby SCARA-style robotic arm controller built with Arduino and servo motors.  
The arm is manually controlled using a joystick:

- Joystick Y-axis controls base rotation
- Joystick X-axis controls arm up/down movement
- Push button toggles the gripper open and close

This project is good for learning:

- Arduino servo control
- Joystick input handling
- Basic robotic arm movement
- SCARA arm prototyping

## Features

- Manual joystick control
- Smooth servo movement using small step changes
- Gripper toggle with button
- Home position initialization
- Angle constraints to protect servo movement range

## Components Used

- Arduino Nano / Arduino Uno
- 4 Servo motors
- Joystick module
- Push button
- Jumper wires
- Breadboard
- External power supply for servos
- SCARA-style arm frame

## Pin Connections

| Component | Arduino Pin |
|----------|-------------|
| Base Servo | D6 |
| Shoulder Servo | D9 |
| Elbow Servo | D10 |
| Gripper Servo | D11 |
| Button | D4 |
| Joystick X | A0 |
| Joystick Y | A1 |

## How It Works

- At startup, all servos move to home position (90°)
- Moving the joystick changes the arm position gradually
- Pressing the button toggles the gripper between open and closed
- Servo angles are constrained between 0° and 180°

## Project Images

### Full Prototype
![Full Prototype](images/full-prototype.jpg)

### Arm Testing and Assembly
![Arm Testing 1](images/arm-testing-1.jpg)
![Arm Testing 2](images/arm-testing-2.jpg)

### Gripper Build
![Gripper Build](images/gripper-build.jpg)

### Arduino Nano
![Arduino Nano](images/arduino-nano.jpg)

### Breadboard
![Breadboard](images/breadboard.jpg)

### Joystick Module
![Joystick Module](images/joystick-module.jpg)

### Servo Motor
![Servo Motor](images/servo-motor.jpg)

## Arduino Code

```cpp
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
```

## Notes

- This is a **basic manual SCARA-style arm controller**
- It does **not use inverse kinematics**
- The shoulder and elbow currently move together
- Best suited for educational and prototype purposes

## Future Improvements

- Independent shoulder and elbow control
- Inverse kinematics implementation
- Object pick-and-place routine
- Preset positions
- Bluetooth or wireless control

## Author

**Emmanuel Appiah**

## License

This project is open-source and available under the MIT License.

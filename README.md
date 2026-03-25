# SCARA Arm Joystick Control

A basic Arduino-based SCARA arm project controlled with a joystick and push button.  
This project uses servo motors to control:

- Base rotation  
- Shoulder movement  
- Elbow movement  
- Gripper open/close  

---

## Project Description

This is a simple hobby SCARA-style robotic arm controller built with Arduino and servo motors.  
The arm is manually controlled using a joystick:

- Joystick Y-axis → Base rotation  
- Joystick X-axis → Arm up/down movement  
- Push button → Gripper open/close  

---

## Features

- Manual joystick control  
- Smooth servo movement  
- Gripper toggle system  
- Home position initialization  
- Servo angle constraints  

---

## Components Used

- Arduino Nano / Uno  
- 4 Servo motors (MG996R recommended)  
- Joystick module  
- Push button  
- Breadboard  
- Jumper wires  
- External power supply  

---

## Pin Connections

| Component       | Arduino Pin |
|----------------|------------|
| Base Servo     | D6         |
| Shoulder Servo | D9         |
| Elbow Servo    | D10        |
| Gripper Servo  | D11        |
| Button         | D4         |
| Joystick X     | A0         |
| Joystick Y     | A1         |

---

## Project Images

### Full Prototype
Full Prototype

### Arm Testing
Arm Testing 1  
Arm Testing 2

### Components
Arduino Nano  
Joystick  
Servo Motor

---

## How It Works

- System starts at 90° (home position)  
- Joystick controls movement in real-time  
- Button toggles the gripper  
- Movement is constrained within safe angles  

---

## Notes

- This is a basic SCARA-style robotic arm  
- No inverse kinematics yet  
- Shoulder & elbow move together  

---

## Future Improvements

- Independent joint control  
- Inverse kinematics  
- Pick-and-place automation  
- Bluetooth / wireless control  

---

## Author

Emmanuel Appiah

---

## License

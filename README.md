# Arduino-Based Line Following Robot

An autonomous line-following robot developed using **Arduino Uno, a five-channel IR sensor array, and an L298N motor driver**. The robot detects a black line and automatically adjusts its motor speeds to follow the path using a PD-based control algorithm.

## Project Overview

The robot uses five infrared sensors to detect the position of a black line on a contrasting surface. The Arduino Uno processes sensor readings, calculates the line-position error, and controls two DC motors through the L298N motor driver.

A PD-based control approach provides steering correction, while a line-loss recovery mechanism searches in the last known direction.

## Team Members

| Name | Registration Number | Role |
|---|---|---|
| Ahsan Naaz | 004762/CE/F24 | Group Leader |
| Abdul Rehman | 004738/CE/F24 | Team Member |
| Huzaifa Kaleem | 004762/CE/F24 | Team Member |
| Taha Hussain Khaild | 004783/CE/F24 | Team Member |

## Hardware Components

- Arduino Uno R3
- Five-channel IR sensor array
- L298N dual H-bridge motor driver
- Two DC geared motors
- Robot chassis and wheels
- 11.1V battery for motor supply
- Four 1.5V cells for Arduino supply
- Jumper wires and connecting cables

## Pin Configuration

### IR Sensors

| Sensor | Arduino Pin |
|---|---|
| S1 (Far Left) | A0 |
| S2 (Left) | A1 |
| S3 (Center) | A2 |
| S4 (Right) | A3 |
| S5 (Far Right) | A4 |

### L298N Motor Driver

| L298N Pin | Arduino Pin | Function |
|---|---|---|
| ENA | D6 | Right Motor Speed |
| IN1 | D11 | Right Motor Direction |
| IN2 | D10 | Right Motor Direction |
| ENB | D5 | Left Motor Speed |
| IN3 | D9 | Left Motor Direction |
| IN4 | D8 | Left Motor Direction |

## Power Supply

- **11.1V battery:** Supplies the L298N motor driver.
- **Four 1.5V cells:** Separate Arduino power source, through an appropriate regulated input.
- **Common Ground:** Arduino and L298N share a common ground connection.

## Working Principle

1. Five IR sensors continuously detect the black line.
2. Arduino reads the digital sensor outputs.
3. Each sensor is assigned a position weight.
4. The controller calculates the line-position error.
5. A PD-based algorithm calculates the steering correction.
6. The L298N adjusts the left and right motor speeds using PWM.
7. If the line is lost, the robot searches in its last known direction.

## Control Parameters

| Parameter | Value |
|---|---:|
| Base Speed | 130 |
| Minimum Speed | 65 |
| Maximum Speed | 200 |
| Kp | 22.0 |
| Kd | 12.0 |
| Black Detection | LOW (0) |

## Software Requirements

- Arduino IDE
- Arduino C/C++
- Arduino Uno board support

## How to Run

1. Install Arduino IDE.
2. Connect the Arduino Uno to your computer.
3. Open `Line_Follower.ino` from the `Arduino_Code` folder.
4. Select Arduino Uno as the board.
5. Select the correct COM port.
6. Upload the program to the Arduino.
7. Place the robot on the prepared line-following track and test its operation.

## Project Resources

- **Project Report:** Add your project report file or link here.
- **Demonstration Video:** Add your video link here.
- **Project Images:** See the `Images` folder.

## Learning Outcomes

- Arduino programming and embedded systems.
- IR sensor interfacing and digital signal reading.
- DC motor control using an H-bridge driver.
- PWM-based motor speed adjustment.
- PD-based feedback control.
- Practical robotics and automation.

## Institution

**International Islamic University Islamabad (IIUI)**  
Faculty of Engineering & Technology  
Department of Electrical and Computer Engineering

**Project:** Arduino-Based Line Following Robot  
**Submission Date:** 21 December 2026

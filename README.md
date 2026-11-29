# 🚗 Gesture Controlled Car Using ESP8266

## 📌 Project Overview
This project is a wireless gesture-controlled robotic car that moves according to hand movements. It uses two ESP8266 Wi-Fi modules for wireless communication and an MPU6050 accelerometer and gyroscope sensor to detect hand gestures.

The transmitter reads the hand movements and sends control commands wirelessly to the receiver ESP8266, which controls the motors through an L298N motor driver.

## 🔧 Components Required
- 2 × ESP8266 Wi-Fi Modules
- 1 × MPU6050 Accelerometer and Gyroscope Sensor
- 1 × L298N Motor Driver
- 2 × DC Geared Motors
- Robot Car Chassis
- Battery Pack
- Jumper Wires

## ⚙️ Working Principle
1. The MPU6050 detects hand movements and tilt angles.
2. The transmitter ESP8266 processes the sensor readings.
3. Movement commands are transmitted wirelessly.
4. The receiver ESP8266 receives the commands.
5. The L298N motor driver controls the motors based on the received commands.

## 🎮 Movement Controls
- Tilt Forward – Car moves Forward.
- Tilt Backward – Car moves Backward.
- Tilt Left – Car turns Left.
- Tilt Right – Car turns Right.
- Neutral Position – Car Stops.

## 🛠️ Technologies Used
- Arduino IDE
- ESP8266 Wi-Fi Communication
- MPU6050 Sensor
- Embedded C/C++
- Wireless Robotics

## 🚀 Applications
- Robotics Projects
- Gesture-Based Vehicle Control
- Wireless Automation
- Educational Robotics
- Human-Machine Interaction

## 👨‍💻 Project Credits
Developed as an electronics and robotics project.

**Built with ESP8266, MPU6050, and L298N.**

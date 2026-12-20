# Self-Balancing-Robot

A two-wheeled self-balancing robot built on an ESP32, using a custom
register-level I2C driver for the MPU6050 IMU and PID control.

## Status
In progress: writing the MPU6050 driver

## Hardware
- ESP32-CAM
- MPU6050 IMU
- L298N motor driver + 2× TT gear motors
- 11.1 V LiPo → LM2596 buck converter

## Repo structure
```
self-balancing-robot/
├── firmware/      ← PlatformIO project (IMU driver lives here)
├── simulation/    ← Python PID simulation
├── cad/           ← SolidWorks chassis files
└── README.md
```

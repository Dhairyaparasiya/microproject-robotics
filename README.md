# Smart Plant Watering System 🌱💧

## Overview
This repository contains the source code, schematics, and documentation for the **Smart Plant Watering System**, a Robotics Microproject developed at Shah and Anchor Kutchhi Engineering College (University of Mumbai).

The system automates plant irrigation using an Arduino Uno and an analog soil moisture sensor. To overcome hardware limitations (battery brownouts caused by continuous DC motor current draw), the firmware implements a power-optimized pulsing algorithm, ensuring reliable, autonomous watering without system crashes.

## Project Team
**B.Tech Artificial Intelligence and Data Science**
* **Dhairya A. Parasiya** (Roll No. 38)
* **Vidhi Patil**
* **Chaitali Rupnar**
* **Bhavya Sonaghela**

**Guided by:** Prof. Bhagyashri Deshmukh

## Hardware Components
* Arduino Uno Rev3
* Analog Soil Moisture Sensor (with LM393 Comparator)
* 5V Electromechanical Relay Module
* Submersible DC Water Pump
* External Battery Power Supply

## Repository Structure
* `/code/main/` - Contains the main Arduino C++ sketch (`main.ino`).
* `/docs/report/` - Contains the final academic project report.
* `/docs/schematics/` - Contains circuit diagrams and wiring layouts.

## Software Logic
The logic utilizes a continuous polling mechanism to read moisture levels. If the analog value exceeds the calibrated threshold (`650`), the system classifies the soil as "DRY". Instead of a continuous high-current draw, the pump is actuated in safe 2-second pulses followed by a 1-second recovery period, preventing microcontroller resets. A safety timeout is also included to prevent infinite loops.
# Autonomous Maze Navigation Robot (Pico-based)

An autonomous robotics system built using a Raspberry Pi Pico that explores, maps, and solves a maze environment using real-time sensor fusion, pathfinding algorithms, and motor control.

---

## Overview

This project implements an autonomous robot capable of:

* Exploring an unknown maze environment
* Detecting walls using ultrasonic sensors
* Identifying goal and start lines using infrared sensors
* Building an internal map in real time
* Finding a path to a target using DFS-based exploration
* Returning to the starting point using the discovered path
* Displaying execution time on a 7-segment display

The system is built for embedded real-time execution on the Raspberry Pi Pico platform.

---

## Key Features

* Real-time maze exploration algorithm (DFS-based backtracking)
* Ultrasonic-based wall detection (front, left, right)
* Infrared sensor-based goal detection
* Dynamic maze mapping system
* Path reconstruction and navigation
* Motor control via PCA9685 + TB6612FNG driver
* Servo support for scanning (optional)
* 4-digit 7-segment display for timing feedback

---

## Hardware Components

* Raspberry Pi Pico
* HC-SR04 Ultrasonic Sensors (x3)
* ITR20001 Infrared Sensors
* TB6612FNG Motor Driver
* PCA9685 PWM Controller
* DC Motor chassis (4-wheel drive)
* Servo motor
* 4-digit 7-segment display

---

## Software Architecture

```
main.cpp
 ├── MazeExplorer        → DFS exploration + mapping
 ├── MazeMap             → Grid representation + movement tracking
 ├── PathFollow          → Path execution after exploration
 ├── MazeSolver (A*)     → Optional shortest path planning
 ├── MotorDriver         → Motor control abstraction
 ├── HC-SR04             → Distance sensing
 ├── ITR20001            → Infrared detection
 ├── SevenSegment        → Time display
```

---

## Core Algorithms

### 1. Maze Exploration (DFS)

* Uses stack-based depth-first search
* Visits unexplored cells first
* Backtracks when no valid moves exist

### 2. Path Execution

* Replays stored path from exploration
* Uses directional correction before movement

### 3. Wall Mapping

* Converts ultrasonic sensor readings into grid walls
* Updates maze representation dynamically

---

## Build Instructions

### 1. Setup Pico SDK

Ensure Raspberry Pi Pico SDK is installed and configured.

### 2. Build project

```bash
mkdir build
cd build
cmake ..
make
```

### 3. Flash to Pico

Upload the generated `.uf2` file to the Raspberry Pi Pico.

---

## Run Behavior

1. Robot starts at center of maze `(10,10)`
2. Begins DFS exploration
3. Maps walls and paths in real time
4. Detects goal using IR sensor
5. Stops exploration and stores path
6. Returns to starting point using recorded path
7. Displays execution time on 7-segment display

---

## Example Output

* Console logs show movement decisions and sensor readings
* Maze grid printed using `O` (visited) and `.` (unvisited)
* 7-segment display shows total execution time

---

## Project Structure

```
lib/
 ├── Config/
Devices/
 ├── MazeExplorer/
 ├── MazeMap/
 ├── MazeSolver/
 ├── Motors/
 ├── Sensor/
 ├── Infrared-sensor/
 ├── Servo/
main.cpp
CMakeLists.txt
README.md
```

---

## Team Members

* Member 1: Hoang Nguyen   (class ETI1V.IA)
* Member 2: Son Cao        (class ETI1V.IA)
* Member 3: Edvinas Norkus (class ETI1V.IA)
* Member 4: Mazen Almodares (class ETI1V.IC)

## Author

Developed as part of a group robotics project
Raspberry Pi Pico-based autonomous navigation system

---

## Notes

* Sensor thresholds may require tuning depending on environment
* Motor timing values are calibrated for specific chassis
* DFS exploration can be replaced with A* for optimization



---
title: Path Follower - Software Design Report
author: Edvinas Norkus
studentnumber: 5746669
email: 574669@student.saxion.nl
date: 13/06/2025
---

# Software Design Report – PathFollow

## 1. Introduction

This document describes the design of the `PathFollow` class implemented in C++. The `PathFollow` module is responsible for autonomously following a given path through the maze, using sensor feedback and motor control. It interacts with the `MazeMap` for position and wall data, `Car_UltraSensors` for obstacle detection, `IRSensor` for line and goal detection, and `MotorDriver` for movement control. The design emphasizes modularity, allowing the path-following logic to be easily adapted or extended as the robot's capabilities evolve.

## 2. System Context Diagram

The system consists of the PathFollow algorithm core, which interacts with the MazeMap, IRSensor, Car_UltraSensors, and MotorDriver to follow a path.

```plantuml
skinparam defaultTextAlignment center
scale 250 height

storage "\nPathFollow\n" as Core #white;line.dashed;line:darkgrey;

Rectangle "Maze Map" as Maze
Rectangle "IR Sensors" as IRSensor
Rectangle "Ultrasonic Sensors" as UltraSensors
Rectangle "Motor Driver" as Motor
Rectangle "Path (List<Position>)" as Path

UltraSensors -[hidden]up-> Motor

Core -right-> Maze : getRobotPosition(),\ngetMaze(),\nmoveForward(),\nturnLeft(),\nturnRight()
Core -left-> IRSensor : isPathDetected(),\nisGoalDetected(),\nisStartLineDetected()
Core -left-> UltraSensors : read_all()
Core -down-> Motor : Car_Run(command, speed),\ncenter_the_car(left, right)
Core <-up- Path : vector<Position>
Maze -left-> Core : wall data,\nposition
IRSensor -right-> Core : path/goal/start detection
UltraSensors -right-> Core : distances (left,\nright,\nfront)
```

**Figure 1.** System Context Diagram of the PathFollow module.

## 3. Class Diagram

This diagram shows the structure of the `PathFollow` class, including its interface and interactions with the `MazeMap`, `IRSensor`, `Car_UltraSensors`, and `MotorDriver`.

```plantuml
scale 200 height

class Position {
    + int x
    + int y
    + Direction dir
}

enum Direction {
    NORTH
    EAST
    SOUTH
    WEST
}

class Cell {
    + bool wall[4]
    + bool visited
}

class MazeMap {
    + getRobotPosition() : Position
    + getMaze() : vector<vector<Cell>>
    + moveForward() : void
    + turnLeft() : void
    + turnRight() : void
}

struct distances {
    + float left
    + float right
    + float front
}

class IRSensor {
    + readVoltage() : float
    + isPathDetected() : bool
    + isGoalDetected() : bool
    + isStartLineDetected() : bool
}

class Car_UltraSensors {
    + read_all() : distances
}

class MotorDriver {
    + Car_Run(command, speed) : void
    + center_the_car(left, right) : void
}

class PathFollow {
    + PathFollow(maze_map : MazeMap&, ir_sensor : IRSensor&, sensors : Car_UltraSensors&, motor_driver : MotorDriver&)
    + followPath(path : vector<Position>, num_moves : int = -1) : bool
    + turnToDirection(direction : int) : void
    - moveToNext(next : Position) : bool
    - isPathClear() : bool
}

PathFollow --> MazeMap
PathFollow --> IRSensor
PathFollow --> Car_UltraSensors
PathFollow --> MotorDriver
MazeMap --> Position
MazeMap --> Cell
MazeMap --> Direction
```

**Figure 2.** Class diagram of PathFollow and its dependencies.

## 4. Conclusion

The updated PathFollow module design reflects the integration of the IRSensor for line and goal detection, in addition to the MazeMap and Car_UltraSensors. This modular approach allows the robot to robustly follow paths, detect goals, and avoid obstacles. The design ensures clear separation of concerns, maintainability, and adaptability for
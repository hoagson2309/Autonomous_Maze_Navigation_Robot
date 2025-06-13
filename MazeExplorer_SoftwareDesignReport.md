---
title: Maze Explorer - Software Design Report
author: Edvinas Norkus
studentnumber: 5746669
email: 574669@student.saxion.nl
date: 10/06/2025
---

# Software Design Report – PathFollow

## 1. Introduction

This document describes the design of the `PathFollow` class implemented in C++. It focuses on the architectural understanding and class design using System Context and Class Diagrams, created with PlantUML.

The `PathFollow` class is responsible for autonomously following a given path through the maze. It interacts with the `MazeMap` for position and wall data, `Car_UltraSensors` for obstacle detection, and `MotorDriver` for movement control.

## 2. System Context Diagram

The system consists of the PathFollow algorithm core, which interacts with the MazeMap, Car_UltraSensors, and MotorDriver to follow a path.

<center style="margin-bottom:20px">

```plantuml
skinparam defaultTextAlignment center
scale 250 height

storage "\nPathFollow\n" as Core #white;line.dashed;line:darkgrey;

Rectangle "Maze Map" as Maze
Rectangle "Ultrasonic Sensors" as UltraSensors
Rectangle "Motor Driver" as Motor
Rectangle "Path (List<Position>)" as Path

Core -right-> Maze : getRobotPosition(),\ngetMaze(),\nmoveForward(),\nturnLeft(),\nturnRight()
Core -left-> UltraSensors : read_all()
Core -down-> Motor : Car_Run(command, speed),\ncenter_the_car(left, right)
Core <-up- Path : vector<Position>
Maze -left-> Core : wall data,\nposition
UltraSensors -right-> Core : distances (left,\nright,\nfront)
```

<figcaption>Figure 1. System Context Diagram of the PathFollow module.</figcaption>
</center>

## 3. Class Diagram

This diagram shows the structure of the `PathFollow` class, including its interface and interactions with the `MazeMap`, `Car_UltraSensors`, and `MotorDriver`.

<center style="margin-bottom:20px">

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

class Car_UltraSensors {
    + read_all() : distances
}

class MotorDriver {
    + Car_Run(command, speed) : void
    + center_the_car(left, right) : void
}

class PathFollow {
    + PathFollow(maze_map : MazeMap&, sensors : Car_UltraSensors&, motor_driver : MotorDriver&)
    + followPath(path : vector<Position>, num_moves : int = -1) : bool
    + turnToDirection(direction : int) : void
    - moveToNext(next : Position) : bool
    - isPathClear() : bool
}

PathFollow --> MazeMap
PathFollow --> Car_UltraSensors
PathFollow --> MotorDriver
MazeMap --> Position
MazeMap --> Cell
MazeMap --> Direction
```

<figcaption>Figure 2. Class diagram of PathFollow and its dependencies.</figcaption>
</center>

## 4. Conclusion

This report outlines the architectural and class design of the `PathFollow` module using UML diagrams created in PlantUML. The design ensures modularity and clear separation of concerns, enabling robust and maintainable path-following behavior for the robot.
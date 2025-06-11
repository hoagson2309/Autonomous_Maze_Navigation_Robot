# Software Design Report – MazeExplorer

## 1. Introduction

This document describes the design of the `MazeExplorer` class implemented in C++. It focuses on the architectural understanding and class design using System Context and Class Diagrams, created with PlantUML.

The `MazeExplorer` class is responsible for navigating through a maze using various sensors and motor controls. It interacts with the `MazeMap` to keep track of the robot's position and the maze's structure.

## 2. System Context Diagram

The system consists of the MazeExplorer algorithm core, which interacts with the MazeMap, IRSensor, Car_UltraSensors, and MotorDriver to explore the maze.

<center style="margin-bottom:20px">

```plantuml
skinparam defaultTextAlignment center
scale 250 height

storage "\nMaze Explorer\n" as Core #white;line.dashed;line:darkgrey;

Rectangle "Maze Map" as Maze
Rectangle "IR Sensor" as IRSensor
Rectangle "Ultrasonic Sensors" as UltraSensors
Rectangle "Motor Driver" as Motor
Rectangle "Position Tracking" as Position

Core -left-> Maze : getMaze(),\ngetRobotPosition(),\nupdateWalls()
Core --> IRSensor : isGoalDetected(),\nisStartLineDetected()
Core --> UltraSensors : read_all()
Core --> Motor : Car_Run(command, speed),\nmoveForward(),\nturnLeft(),\nturnRight(),\nturnBack()

Maze -right-> Core : grid with walls,\nrobot position
Position -down-> Core : current_x,\ncurrent_y,\ncurrent_heading
UltraSensors -up-> Core : distances (left,\nright,\nfront)
```

<figcaption>Figure 1. System Context Diagram of the MazeExplorer module.</figcaption>
</center>

## 3. Class Diagram

This diagram shows the structure of the `MazeExplorer` class, including its interface and interactions with the `MazeMap`, `IRSensor`, `Car_UltraSensors`, and `MotorDriver`.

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
    + getMaze() : vector<vector<Cell>>
    + getRobotPosition() : Position
    + updateWalls() : void
    + moveForward() : void
    + turnLeft() : void
    + turnRight() : void
    + turnBack() : void
}

class IRSensor {
    + isGoalDetected() : bool
    + isStartLineDetected() : bool
}

class Car_UltraSensors {
    + read_all() : distances
}

class MotorDriver {
    + Car_Run(command, speed) : void
    + moveForward() : void
    + turnLeft() : void
    + turnRight() : void
    + turnBack() : void
}

class MazeExplorer {
    + MazeExplorer(maze_map : MazeMap&, ir_sensor : IRSensor&, ultra_sensors : Car_UltraSensors&, motor_driver : MotorDriver&)
    + explore() : vector<Position>
    + canMove(direction : int) : bool
    + turnToDirection(direction : int) : void
    + move(direction : int) : void
    + stackToPath(stk : stack<Position>) : vector<Position>
    + isWithinBounds(x : int, y : int) : bool
}

MazeExplorer --> MazeMap
MazeExplorer --> IRSensor
MazeExplorer --> Car_UltraSensors
MazeExplorer --> MotorDriver
MazeMap --> Position
MazeMap --> Cell
MazeMap --> Direction
```

<figcaption>Figure 2. Class diagram of MazeExplorer and its dependencies.</figcaption>
</center>

## 4. Conclusion

This report outlines the architectural and class design of the `MazeExplorer` module using UML diagrams created in PlantUML. The design promotes maintainability and scalability, ensuring the robot can effectively navigate the maze.
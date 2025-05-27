
---
title: Maze Solver - Software Design Report
author: Edvinas
date: May 2025
---

# Software Design Report – Maze Solver

## 1. Introduction

This document describes the design of the Maze Solver project implemented in C++. It focuses on the architectural understanding and class design using System Context and Class Diagrams, created with PlantUML.

The project implements the A* pathfinding algorithm for solving a 2D grid maze using a `MazeSolver` class. It interacts with a `MazeMap` object that represents the maze, using directional logic to navigate from a start to a goal position.

## 2. System Context Diagram

The system consists of a Maze Solver algorithm core and interacts with a Maze Map (environment) to determine a path. It inputs the start and goal positions and outputs a path (sequence of coordinates).

<center style="margin-bottom:20px">

```plantuml
skinparam defaultTextAlignment center
scale 250 height

storage "Maze Solver\n(Core System)" as Core #white;line.dashed;line:darkgrey;

Rectangle "Maze Map" as Maze
Rectangle "Start Position" as Start
Rectangle "Goal Position" as Goal
Rectangle "Path (List<Position>)" as Path

Start --> Core : Position (x, y)
Goal --> Core : Position (x, y)
Core --> Maze : getMaze()
Maze --> Core : grid with walls

Core --> Path : std::vector<Position>
```

<figcaption>Figure 1. System Context Diagram of the Maze Solver.</figcaption>
</center>

## 3. Class Diagram

This diagram shows the structure of the `MazeSolver` class, including its interface and interactions with the `MazeMap`, `Position`, and `Node` structs.

<center style="margin-bottom:20px">

```plantuml
scale 200 height

class Position {
    + int x
    + int y
}

class Node {
    + Position pos
    + int g
    + int f
    + Node(Position p, int g_, int f_)
    + operator>(other) : bool
}

class MazeMap {
    + getMaze() : vector<vector<Cell>>
}

class MazeSolver {
    + MazeSolver(maze_map : MazeMap&)
    + aStar(start : Position, goal : Position) : vector<Position>
    - pos_hash(pos : Position) : int
    - heuristic(a : Position, b : Position) : int
    - reconstructPath(cameFrom : map<int, Position>, start : Position, goal : Position) : vector<Position>
}

MazeSolver --> MazeMap
MazeSolver --> Position
MazeSolver --> Node
```

<figcaption>Figure 2. Class diagram of MazeSolver and its dependencies.</figcaption>
</center>

## 4. Implementation Summary

- **MazeSolver::aStar(...)** is the public method implementing the A* algorithm.
- It utilizes:
  - A priority queue of `Node` structs for efficient frontier selection.
  - A heuristic function based on Manhattan distance.
  - A `cameFrom` map to reconstruct the path once the goal is reached.
- The class depends on:
  - `MazeMap::getMaze()` for checking wall constraints.
  - Internal utility methods (`pos_hash`, `heuristic`, `reconstructPath`) for efficient algorithm execution.

## 5. Conclusion

This report outlines the architectural and class design of the Maze Solver using UML diagrams created in PlantUML. Following the methodology in the tutorial ensures the design is structured and clearly documented, promoting maintainability and scalability.

#ifndef MAZEMAP_H
#define MAZEMAP_H

#include "../Motors/MotorDriver.h"
#include "../Sensor/HC-SR04.h"
#include <stdio.h>

#define MAZE_SIZE 5  

enum Direction { NORTH, EAST, SOUTH, WEST };

struct Position {
    int x;
    int y;
    Direction dir;
};

struct Cell {
    bool wall[4];   // NORTH, EAST, SOUTH, WEST
    bool visited;
};

class MazeMap {
public:
    MazeMap(Car_UltraSensors* sensors, MotorDriver* motor);

    void initMaze();
    void turnLeft();
    void turnRight();
    void moveForward();
    void updateWalls();
    void printMaze();
    const Cell (&getMaze() const)[MAZE_SIZE][MAZE_SIZE];

private:
    Car_UltraSensors* sensor;
    MotorDriver* motor;
    Cell maze[MAZE_SIZE][MAZE_SIZE]; //maze[2][1]; Cell at row 2, column 1
    Position robotPos;
};

#endif

#ifndef __MAZEMAP_H_
#define __MAZEMAP_H_

#include "../Motors/MotorDriver.h"
#include "../Sensor/HC-SR04.h"
#include <stdio.h>

#define MAZE_SIZE 20

enum Direction
{
    NORTH,
    EAST,
    SOUTH,
    WEST
};

struct Position
{
    int x;
    int y;
    Direction dir;
};

struct Cell
{
    bool wall[4]; // NORTH, EAST, SOUTH, WEST
    bool visited;
};

class MazeMap
{
public:
    MazeMap(Car_UltraSensors *sensors, MotorDriver *motor);

    void initMaze();
    void turnLeft();
    void turnRight();
    void turnBack();
    void moveForward();
    void updateWalls();
    void printMaze();
    Cell (&getMaze())[MAZE_SIZE][MAZE_SIZE];
    Position getRobotPosition() const;

private:
    Car_UltraSensors *sensors;
    MotorDriver *motor;
    Cell maze[MAZE_SIZE][MAZE_SIZE]; // maze[2][1]; Cell at row 2, column 1
    Position robotPos;
};

#endif

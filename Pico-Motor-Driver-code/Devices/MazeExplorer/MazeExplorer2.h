#ifndef __MAZE_EXPLORER2_H_
#define __MAZE_EXPLORER2_H_

#include <vector>
#include <iostream>
#include "../Infrared-sensor/ITR20001.h"
#include "../Sensor/HC-SR04.h"
#include "../Motors/MotorDriver.h"

struct Cell
{
    int x;
    int y;
};

enum Direction
{
    NONE = -1,
    FORWARD,
    RIGHT,
    LEFT,
    BACKWARD
};

enum Compass
{
    NORTH,
    EAST,
    SOUTH,
    WEST
};

class MazeExplorer2
{
public:
    MazeExplorer2(IRSensor &ir_sensor, Car_UltraSensors &ultra_sensors, MotorDriver &motor_driver);
    void explore();
    void turn(Direction dir);
    void turnTowards(Cell cell);
    void moveForward(uint distance = 1);
    void updatePosition();
    std::vector<bool> readWalls();
    void backtrack();

private:
    IRSensor &ir_sensor_;
    Car_UltraSensors &ultra_sensors_;
    MotorDriver &motor_driver_;
    Cell robotPos_ = {0, 0};
    Compass robotDir_ = NORTH;
    std::vector<Cell> path_;
    std::vector<Cell> intersections_;
};

#endif

#ifndef __MAZE_EXPLORER2_H_
#define __MAZE_EXPLORER2_H_

#include <vector>
#include <iostream>
#include "../Infrared-sensor/ITR20001.h"
#include "../Sensor/HC-SR04.h"
#include "../Motors/MotorDriver.h"

struct Cell_E
{
    int x;
    int y;
};

enum Direction_E
{
    NONE = -1,
    FORWARD,
    RIGHT,
    LEFT,
    BACKWARD
};

enum Compass_E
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
    void turn(Direction_E dir);
    void turnTowards(Cell_E cell);
    void moveForward(uint distance = 1);
    void updatePosition();
    std::vector<bool> readWalls();
    void backtrack();
    std::vector<Cell_E> getPath() const;

private:
    IRSensor &ir_sensor_;
    Car_UltraSensors &ultra_sensors_;
    MotorDriver &motor_driver_;
    Cell_E robotPos_ = {0, 0};
    Compass_E robotDir_ = NORTH;
    std::vector<Cell_E> path_;
    std::vector<Cell_E> intersections_;
};

#endif

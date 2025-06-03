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
    TURN_NONE = -1,
    TURN_FORWARD = 0,
    TURN_RIGHT = 1,
    TURN_LEFT = 2,
    TURN_BACKWARD = 3
};

enum Compass_E
{
    FACING_NORTH,
    FACING_EAST,
    FACING_SOUTH,
    FACING_WEST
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
    Compass_E robotDir_ = FACING_NORTH;
    std::vector<Cell_E> path_;
    std::vector<Cell_E> intersections_;
};

#endif

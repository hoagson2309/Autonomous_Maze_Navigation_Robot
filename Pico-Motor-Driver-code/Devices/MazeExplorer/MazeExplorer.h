#ifndef __MAZE_EXPLORER_H_
#define __MAZE_EXPLORER_H_

#include <vector>
#include <stack>
#include <iostream>
#include "../MazeMap/MazeMap.h"
#include "../Infrared-sensor/ITR20001.h"
#include "../Sensor/HC-SR04.h"
#include "../Motors/MotorDriver.h"

void directionDelta(int dir, int &dx, int &dy);

Direction getNextDirection(const Position &from, const Position &to);

class MazeExplorer
{
public:
    MazeExplorer(MazeMap &maze_map, IRSensor &ir_sensor, Car_UltraSensors &ultra_sensors, MotorDriver &motor_driver);
    std::vector<Position> explore();
    void blindExplore();
    bool canMove(int direction) const;
    void turnToDirection(int direction);
    void move(int direction);
    std::vector<Position> stackToPath(const std::stack<Position> &stk) const;

private:
    MazeMap &maze_map_;
    IRSensor &ir_sensor_;
    Car_UltraSensors &ultra_sensors_;
    MotorDriver &motor_driver_;
    bool isWithinBounds(int x, int y) const;
};

#endif

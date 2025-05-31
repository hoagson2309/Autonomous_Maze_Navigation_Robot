#ifndef __PATH_FOLLOW_H_
#define __PATH_FOLLOW_H_

#include <vector>
#include "../MazeMap/MazeMap.h"
#include "../MazeExplorer/MazeExplorer.h"
#include "../Sensor/HC-SR04.h"
#include "../Motors/MotorDriver.h"

class PathFollow
{
public:
    PathFollow(MazeMap &maze_map, Car_UltraSensors &sensors, MotorDriver &motor_driver);

    bool followPath(const std::vector<Position> &path, int num_moves = -1);
    void turnToDirection(int direction);

private:
    MazeMap &maze_map_;
    Car_UltraSensors &sensors_;
    MotorDriver &motor_driver_;

    bool moveToNext(const Position &next);
    bool isPathClear() const;
};

#endif

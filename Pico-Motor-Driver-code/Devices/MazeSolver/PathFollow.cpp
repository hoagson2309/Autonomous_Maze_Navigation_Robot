#include "PathFollow.h"

PathFollow::PathFollow(MazeMap &maze_map, Car_UltraSensors &sensors, MotorDriver &motor_driver)
    : maze_map_(maze_map), sensors_(sensors), motor_driver_(motor_driver) {}

bool PathFollow::followPath(const std::vector<Position> &path, int num_moves)
{
    int moves = 0;
    for (size_t i = 1; i < path.size(); ++i)
    {
        if (num_moves != -1 && moves >= num_moves)
            break;
        if (!moveToNext(path[i]))
        {
            return false;
        }
        ++moves;
    }
    return true;
}

void PathFollow::turnToDirection(int direction)
{
    Position pos = maze_map_.getRobotPosition();
    while (pos.dir != direction)
    {
        int diff = (direction - pos.dir + 4) % 4;
        if (diff == 1)
            maze_map_.turnRight();
        else if (diff == 3)
            maze_map_.turnLeft();
        else
            maze_map_.turnRight(), maze_map_.turnRight();
        pos = maze_map_.getRobotPosition();
    }
}

bool PathFollow::moveToNext(const Position &next)
{
    Position current = maze_map_.getRobotPosition();
    Direction next_dir = getNextDirection(current, next);
    if (next_dir == (Direction)-1)
    {
        return false;
    }
    turnToDirection(next_dir);

    const auto &maze = maze_map_.getMaze();
    if (maze[current.y][current.x].wall[next_dir])
    {
        return false;
    }
    if (!isPathClear())
    {
        return false;
    }

    distances d = sensors_.read_all();
    motor_driver_.center_the_car(d.left, d.right);

    maze_map_.moveForward();
    return true;
}

bool PathFollow::isPathClear() const
{
    const float OBSTACLE_DISTANCE_CM = 15.0f;
    float distance = sensors_.read_all().front;
    return distance > OBSTACLE_DISTANCE_CM;
}
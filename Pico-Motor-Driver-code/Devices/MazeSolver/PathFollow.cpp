#include "PathFollow.h"

PathFollow::PathFollow(MazeMap &maze_map)
    : maze_map_(maze_map), sensors_(USSensor(2, 3), USSensor(4, 5), USSensor(0, 1)) {}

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
        distances d = sensors_.read_all();
        motor_driver_.center_the_car(d);
        DEV_Delay_ms(50);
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
            maze_map_.turnBack();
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

    maze_map_.moveForward();
    return true;
}

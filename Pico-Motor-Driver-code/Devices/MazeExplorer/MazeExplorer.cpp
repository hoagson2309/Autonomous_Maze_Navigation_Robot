#include <stack>
#include "MazeExplorer.h"

MazeExplorer::MazeExplorer(MazeMap &maze_map) : maze_map_(maze_map) {}

void MazeExplorer::explore()
{
    std::stack<Position> stk;
    Position start = maze_map_.getRobotPosition();
    stk.push(start);

    while (!stk.empty())
    {
        Position curr = maze_map_.getRobotPosition();
        auto maze = maze_map_.getMaze();
        maze[curr.y][curr.x].visited = true;
        maze_map_.updateWalls();

        bool moved = false;
    }
}

bool MazeExplorer::canMove(int direction) const
{
    Position pos = maze_map_.getRobotPosition();
    auto maze = maze_map_.getMaze();

    if (maze[pos.y][pos.x].wall[direction])
    {
        return false;
    }
}
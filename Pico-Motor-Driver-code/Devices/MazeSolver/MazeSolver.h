#include "MazeMap.h"

class MazeSolver
{
public:
    MazeSolver(MazeMap &maze_map);
    void solveMaze();

private:
    MazeMap *maze_map_;
};
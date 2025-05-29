#include "../MazeMap/MazeMap.h"

static void directionDelta(int dir, int &dx, int &dy);

Direction getNextDirection(const Position &from, const Position &to);

class MazeExplorer
{
public:
    MazeExplorer(MazeMap &maze_map);
    void explore();
    bool canMove(int direction) const;
    void move(int direction);

private:
    MazeMap &maze_map_;
    bool isWithinBounds(int x, int y) const;
};

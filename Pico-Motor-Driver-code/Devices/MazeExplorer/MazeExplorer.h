#include <vector>
#include <stack>
#include "../MazeMap/MazeMap.h"
#include "../Infrared-sensor/ITR20001.h"

static void directionDelta(int dir, int &dx, int &dy);

Direction getNextDirection(const Position &from, const Position &to);

class MazeExplorer
{
public:
    MazeExplorer(MazeMap &maze_map, IRSensor &ir_sensor);
    std::vector<Position> explore();
    bool canMove(int direction) const;
    void turnToDirection(int direction);
    void move(int direction);
    std::vector<Position> stackToPath(const std::stack<Position> &stk) const;

private:
    MazeMap &maze_map_;
    IRSensor &ir_sensor_;
    bool isWithinBounds(int x, int y) const;
};

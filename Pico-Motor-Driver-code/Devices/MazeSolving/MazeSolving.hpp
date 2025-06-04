#include <vector>
#include "MotorDriver.h"
#include "HC-SR04.h"

enum Dir
{
    NORTH,
    EAST,
    SOUTH,
    WEST
}

struct position{
    uint x;
    uint y;
    Dir dir;
}

struct intersection{
    std::vector<Dir> turn,
    Cell cell;
}

struct Cell{
    coordinate position;
    bool visited{false};
    bool deadend{false};
    bool intersection{false};
    //you can add walls for map drawing later.
}

class
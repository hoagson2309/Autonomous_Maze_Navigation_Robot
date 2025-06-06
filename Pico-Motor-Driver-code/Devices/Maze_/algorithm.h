#include <vector>
#include <iostream>
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "ITR20001.h"

enum Dir {N,W,S,E}

enum State {
    exploring,
    backtracing,
}

struct Intersection {
    uint pos[2];
    uint N{0},
    uint w{0},
    uint S{0},
    uint E{0},
}

class MAZE
{
public:
    MAZE();
    void solve();
    void escape();

private:
    MotorDriver car_;
    Car_UltraSensors sensors_;
    IRSensor infrared;
    Dir facing_{N};
    State state_{exploring};
    std::vector<Intersection> intersection;
};
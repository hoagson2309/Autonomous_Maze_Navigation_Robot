#include <vector>
#include <iostream>
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "ITR20001.h"
#include "cstdio"

enum Dir {N,W,S,E};
enum Move {Left, Front, Right, Back};

enum State {
    exploring,
    backtracing,
};



/*
wall (-1)
not visited (0)
path (1)
dead end (2)
*/
struct Intersection {
    int N{0};
    int w{0};
    int S{0};
    int E{0};`
};

class MAZE
{
public:
    MAZE();
    Intersection& add_intersection(wall wall_);
    void solve();
    void backtracing(distances measure_, wall walls_);
    void escape();
    void move_(Move move,time_t time);
    void turn_dir(Dir direction);
private:
    MotorDriver car_;
    Car_UltraSensors sensors_;
    IRSensor infrared;
    Dir facing_{N};
    State state_{exploring};
    std::vector<Intersection> intersections;
};
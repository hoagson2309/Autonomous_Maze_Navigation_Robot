#include <vector>
#include <iostream>
#include <ctime>
#include "../Motors/MotorDriver.h"
#include "../Sensor/HC-SR04.h"
#include "../Infrared-sensor/ITR20001.h"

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
    int dir[4]{0};
};

class MAZE
{
public:
    MAZE();
    Intersection& add_intersection(wall wall_,Intersection* last_inter);
    void solve();
    void backtracing(distances measure_, wall walls_);
    void escape();
    void move_(Move move,time_t time = 1);
    void turn_dir(Dir direction);
    void test_infrared();
    void hug_wall_right();
private:
    MotorDriver car_;
    Car_UltraSensors sensors_;
    IRSensor infrared;
    Dir facing_{N};
    State state_{exploring};
    std::vector<Intersection> intersections;
};
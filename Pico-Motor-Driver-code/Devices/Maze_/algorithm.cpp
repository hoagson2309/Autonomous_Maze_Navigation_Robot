#include "algorithm.h"

MAZE::MAZE() : sensors_(USSensor(2, 3), USSensor(4, 5), USSensor(0, 1)) {}

void MAZE::solve()
{
    distances measure = sensors_.read_all();
    wall walls = sensors_.read_wall(measure);
    while (!infrared.isGoalDetected())
    {
        measure = sensors_.read_all();
        walls = sensors_.read_wall(measure);
        switch (state_)
        {
        case exploring:
            if (walls.front + walls .left + walls.right < 2)
            {
                Intersection new_inter{pos={}};
                switch (false)
                {
                case walls.left:
                    //MAZE.turnleft(); change Dir facing and turn the car
                    break;
                case walls.front:
                    break;
                case walls.right:
                    break;
                }
            }
            break;
        case backtracing:
            break;
        }
    }
}

void MAZE::escape()
{

}
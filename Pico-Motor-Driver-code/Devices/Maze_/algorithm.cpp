#include "algorithm.h"

MAZE::MAZE() : sensors_(USSensor(2, 3), USSensor(4, 5), USSensor(0, 1)) {}

void MAZE::solve()
{
    distances measure = sensors_.read_all();
    while (!infrared.isGoalDetected())
    {
        measure = sensors_.read_all();
        switch (state_)
        {
        case exploring:
            if (measure.front + measure .left + measure.right < 2)
            {
                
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
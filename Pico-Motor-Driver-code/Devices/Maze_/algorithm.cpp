#include "algorithm.h"

MAZE::MAZE() : sensors_(USSensor(2, 3), USSensor(4, 5), USSensor(0, 1)) {}

Intersection& MAZE::add_intersection(wall wall_)
{
    Intersection new_inter;
    switch (facing_)
    {
    case N:
        new_inter.S++;
        if(wall_.front)
            new_inter.N = -1;
        if(wall_.left)
            new_inter.E = -1;
        if(wall_.right)
            new_inter.w = -1;
        break;
    case W:
        new_inter.E++;
        if(wall_.front)
            new_inter.W = -1;
        if(wall_.left)
            new_inter.N = -1;
        if(wall_.right)
            new_inter.S = -1;
        break;
    case S:
        new_inter.N++;
        if(wall_.front)
            new_inter.S = -1;
        if(wall_.left)
            new_inter.W = -1;
        if(wall_.right)
            new_inter.E = -1;
        break;
    case E:
        new_inter.W++;
        if(wall_.front)
            new_inter.E = -1;
        if(wall_.left)
            new_inter.S = -1;
        if(wall_.right)
            new_inter.W = -1;
        break;
    }
    
    intersection.push_back(new_inter);
    return intersection.back();
}

void MAZE::solve()
{
    distances measure;
    wall walls;
    bool same_intersection = false;
    Intersection last_inter;
    while (!infrared.isGoalDetected())
    {
        measure = sensors_.read_all();
        walls = sensors_.read_wall(measure);
        if (walls.front + walls.left + walls.right < 2)
        {
            if(!same_intersection){
                last_inter = add_intersection();
                switch (false)
                {
                case walls.left:
                    move_(Left); // change Dir facing and turn the car
                    switch (facing_)
                    {
                    case N:
                        last_inter.N++;
                        break;
                    case W:
                        last_inter.W++;
                        break;
                    case S:
                        last_inter.S++;
                        break;
                    case E:
                        last_inter.E++;
                        break;
                    }
                    break;
                case walls.front:

                    break;
                case walls.right:
                    MAZE.move_(Right);
                    switch (facing_)
                    {
                    case N:
                        last_inter.w++;
                        break;
                    case W:
                        last_inter.S++;
                        break;
                    case S:
                        last_inter.E++;
                        break;
                    case E:
                        last_inter.N++;
                        break;
                    }
                    break;
                }
            }
            else // come back from dead end, continue old intersection
            {
                switch (0)
                {
                case last_inter.N:
                    turn_dir(N);
                    last_inter.N++;
                    break;
                case last_inter.W:
                    turn_dir(W);
                    last_inter.W++;
                    break;
                case last_inter.S:
                    turn_dir(S);
                    last_inter.S++;
                    break;
                case last_inter.E:
                    turn_dir(E);
                    last_inter.E++;
                    break;
                
                default:
                    break;
                }
            }
            same_intersection = false;
            
        }
        if (!walls.front)
        {
            move_(Front);
        }
        else if (!walls.right)
        {
            move_(Right);
        }
        else if (!walls.left)
        {
            move_(Left);
        }
        else
        {
            backtracing(measure, walls);
            same_intersection = true;
        }
    } // while loop
}

void MAZE::backtracing(distances measure_, wall walls_)
{
    move_(Back);
    while(walls.front + walls.left + walls.right == 2) {
        measure = sensors_.read_all();
        walls = sensors_.read_wall(measure);
        if (!walls.front)
        {
            move_(Front);
        }
        else if (!walls.right)
        {
            move_(Right);
        }
        else if (!walls.left)
        {
            move_(Left);
        }
    }
}

void MAZE::move_(Move move, time_t time = 1s)
{
    absolute_time_t start_time = get_absolute_time();
    absolute_time_t end_time = get_absolute_time();
    switch (move)
    {
    case Left:
        car_.Car_Run(turnleft, speed);
        while ((absolute_time_diff_us(start_time, end_time) / 1000000) < time)
        {
            car_.Car_Run(forward, speed);
            end_time = get_absolute_time();
        }
        car_.Car_Run(brake, speed);
        facing_ = (facing_ + 1) % 4;
        break;
    case Front:
        car_.Car_Run(forward, speed);
    case Right:
        car_.Car_Run(turnright, speed);
        while ((absolute_time_diff_us(start_time, end_time) / 1000000) < time)
        {
            car_.Car_Run(forward, speed);
            end_time = get_absolute_time();
        }
        car_.Car_Run(brake, speed);
        facing_ = (facing_ + 3) % 4;
        break;
    case Back:
        car_.Car_Run(turnaround, speed);
        car_.Car_Run(brake, speed);
        facing_ = (facing_ + 2) % 4;
        break;
    default:
        break;
    }
}

void Maze::turn_dir(Dir direction)
{
    auto diff = (direction - facing_ + 4) % 4;
    switch (diff)
    {
    case 3:
        move_(Left);
        break;
    case 2:
        move_(Back);
        break;
    case 1:
        move_(Right);
        break;
        // case 0: break;
    }
}

void MAZE::escape()
{
}
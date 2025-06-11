#include "algorithm.h"

MAZE::MAZE() : sensors_(USSensor(2, 3), USSensor(4, 5), USSensor(0, 1)) {}

Intersection& MAZE::add_intersection(wall wall_, Intersection* last_inter)
{
    bool deadend_inter = true;
    for (int i = 0; i < 4; i++)
    {
        if (last_inter->dir[i] == 0 || last_inter->dir[i] == 1)
        {
            deadend_inter = false;
        }
    }

    if (!deadend_inter)
    {
        Intersection new_inter;
        switch (facing_)
        {
        case N:
            new_inter.dir[2]++;
            if (wall_.front)
                new_inter.dir[0] = -1;
            if (wall_.left)
                new_inter.dir[3] = -1;
            if (wall_.right)
                new_inter.dir[1] = -1;
            break;
        case W:
            new_inter.dir[3]++;
            if (wall_.front)
                new_inter.dir[1] = -1;
            if (wall_.left)
                new_inter.dir[0] = -1;
            if (wall_.right)
                new_inter.dir[2] = -1;
            break;
        case S:
            new_inter.dir[0]++;
            if (wall_.front)
                new_inter.dir[2] = -1;
            if (wall_.left)
                new_inter.dir[1] = -1;
            if (wall_.right)
                new_inter.dir[3] = -1;
            break;
        case E:
            new_inter.dir[1]++;
            if (wall_.front)
                new_inter.dir[3] = -1;
            if (wall_.left)
                new_inter.dir[2] = -1;
            if (wall_.right)
                new_inter.dir[0] = -1;
            break;
        }

        intersections.push_back(new_inter);
        return intersections.back();
    }
    else
    {
        intersections.pop_back();
        return intersections.back();
    }

}

void MAZE::solve()
{
    distances measure;
    wall walls;
    bool same_intersection = false;
    bool moved = false;
    Intersection* last_inter = nullptr;
    while (!infrared.isGoalDetected())
    {
        measure = sensors_.read_all();
        walls = sensors_.read_wall(measure);
        moved = false;
        if (walls.front + walls.left + walls.right < 2) // find a intersection
        {
            // car_.center_the_car(measure.left, measure.right);
            if (!same_intersection)
            {
                last_inter = &add_intersection(walls, last_inter);
            }

            for (int i = 0; i < 4; i++)
            {
                if (last_inter->dir[i] == 0)
                {
                    turn_dir(static_cast<Dir>(i));;
                    last_inter->dir[i]++;
                    moved = true;
                    break;
                }
            }
            if (!moved) // dead-end intersection, go back to preveous intersection
            {
                for (int i = 0; i < 4; i++)
                {
                    if (last_inter->dir[i] == 1)
                    {
                        turn_dir(static_cast<Dir>(i));;
                        move_(Back);
                        backtracing(measure, walls);
                        last_inter->dir[facing_]++;
                        same_intersection = true;
                        moved = true;
                        break;
                    }
                }
            }else 
            {
                same_intersection = false;
            }
        }
        else if (!walls.front)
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
            last_inter->dir[facing_]++;
            same_intersection = true;
        }
        DEV_Delay_ms(10);
    } // while loop
    move_(Back);
    car_.Car_Run(brake,speed);
}

void MAZE::backtracing(distances measure_, wall walls_)
{
    move_(Back);
    while (walls_.front + walls_.left + walls_.right == 2)
    {
        measure_ = sensors_.read_all();
        walls_ = sensors_.read_wall(measure_);
        if (!walls_.front)
        {
            move_(Front);
        }
        else if (!walls_.right)
        {
            move_(Right);
        }
        else if (!walls_.left)
        {
            move_(Left);
        }
    }
}

void MAZE::move_(Move move, time_t time)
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
        facing_ = static_cast<Dir>((facing_ + 1) % 4);
        break;
    case Front:
        car_.Car_Run(forward, speed);
        break;
    case Right:
        car_.Car_Run(turnright, speed);
        while ((absolute_time_diff_us(start_time, end_time) / 1000000) < time)
        {
            car_.Car_Run(forward, speed);
            end_time = get_absolute_time();
        }
        car_.Car_Run(brake, speed);
        facing_ = static_cast<Dir>((facing_ + 3) % 4);
        break;
    case Back:
        car_.Car_Run(turnaround, speed);
        car_.Car_Run(brake, speed);
        facing_ = static_cast<Dir>((facing_ + 2) % 4);
        break;
    default:
        break;
    }
}

void MAZE::turn_dir(Dir direction)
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
    case 0: 
        move_(Front);
        break;
    }
}

void MAZE::escape()
{
    wall wall_;
    int index = intersections.size() - 1;
    Intersection* last_inter = nullptr;
    while (!infrared.isStartLineDetected())
    {
        wall_ = sensors_.read_wall(sensors_.read_all());
        if (index >= 0)
            last_inter = &intersections[index];
        if (wall_.front + wall_.left + wall_.right < 2) // find a intersection
        {
            for (int i = 0; i < 4; i++)
            {
                if (last_inter->dir[i] == 1)
                {
                    turn_dir(static_cast<Dir>(i));;
                    index --;
                    break;
                }
            }
        }
        else if (!wall_.front)
        {
            move_(Front);
        }
        else if (!wall_.right)
        {
            move_(Right);
        }
        else if (!wall_.left)
        {
            move_(Left);
        }
    }
    car_.Car_Run(brake,speed);
}

void MAZE::test_infrared()
{
    while (!infrared.isGoalDetected())
    {
        car_.Car_Run(forward,speed);
        DEV_Delay_ms(1000);
        car_.Car_Run(backward,speed);
        DEV_Delay_ms(1000);
        std::cout << "Running...\n";
    }
    car_.Car_Run(brake,speed);
    std::cout << "Treasaure found\n";
}

void MAZE::hug_wall_right()
{
    while(1)
    {
        distances measure = sensors_.read_all();
        wall wall_ = sensors_.read_wall(measure);
        std::cout << "Reading wall " << wall_.left << " "<< wall_.front << " "<< wall_.right << '\n';
        std::cout << measure.left << " "<< measure.front << " "<< measure.right << '\n';
        if (!wall_.right)
        {
            DEV_Delay_ms(500);
            car_.Car_Run(turnright, speed);
        } else if (!wall_.front)
        {
            car_.Car_Run(forward, speed);
        } else if (!wall_.left)
        {
            car_.Car_Run(turnleft, speed);
        } else 
        {
            car_.Car_Run(turnaround, speed);
        }
        DEV_Delay_ms(50);
    }
    car_.Car_Run(brake,speed);
}

    // MAZE maze;
    // maze.hug_wall_right();
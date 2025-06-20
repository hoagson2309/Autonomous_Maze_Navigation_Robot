#include <cstdio>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <iostream>
#include "pico/stdlib.h"
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "ITR20001.h"
#include "MazeMap.h"
#include "servo.h"
#include "MazeExplorer.h"
#include "PathFollow.h"
#include "seven-segment.h"

int main(void)
{
    stdio_init_all();
    DEV_Delay_ms(2000);
    if (DEV_Module_Init() != 0)
    {
        return 1;
    }

    // Maze
    MazeMap maze_map;

    std::cout << "Beginning maze exploration..." << std::endl;
    absolute_time_t start_time, end_time;
    start_time = get_absolute_time();

    // 1. Explore the maze and search for treasure, get path to treasure
    MazeExplorer explorer(maze_map);
    std::vector<Position> path_to_treasure = explorer.explore();

    std::cout << "Treasure found! Maze mapped." << std::endl;

    end_time = get_absolute_time();
    uint time_ms = absolute_time_diff_us(start_time, end_time) / 1000;
    uint time_s = time_ms / 1000;
    std::cout << "Time: " << time_ms << " | " << time_s << "\n";

    absolute_time_t show_time = get_absolute_time();
    SevenSegment display;
    display.set_number(time_s);
    while (true)
    {
        display.update();
        DEV_Delay_us(500);
        if (absolute_time_diff_us(show_time, get_absolute_time()) / 1000 > 5000)
        {
            display.turn_off();
            break;
        }
    }

    // // 2. Return to entrance using the path (reverse the path to treasure)

    PathFollow path_follower(maze_map);
    std::cout << "Returning to entrance..." << std::endl;
    path_follower.followPath(path_to_treasure);

    std::cout << "Exit (entrance) reached. Mission complete!" << std::endl;
    end_time = get_absolute_time();
    time_ms = absolute_time_diff_us(start_time, end_time) / 1000;
    time_s = time_ms / 1000;
    show_time = get_absolute_time();
    display.set_number(time_s);
    while (true)
    {
        display.update();
        DEV_Delay_us(500);
        if (absolute_time_diff_us(show_time, get_absolute_time()) / 1000 > 5000)
        {
            display.turn_off();
            break;
        }
    }
}

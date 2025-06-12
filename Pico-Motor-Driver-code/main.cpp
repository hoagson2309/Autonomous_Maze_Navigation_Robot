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
#include "lcd.h"

int main(void)
{
    stdio_init_all();
    DEV_Delay_ms(2000);
    if (DEV_Module_Init() != 0)
    {
        return 1;
    }
    LCD myLCD;
    myLCD.init();
    myLCD.set_backlight(1);
    myLCD.clear();

    // Maze
    MazeMap maze_map;

    std::cout << "Beginning maze exploration..." << std::endl;
    absolute_time_t start_time, end_time;
    start_time = get_absolute_time();
    end_time = get_absolute_time();

    // 1. Explore the maze and search for treasure, get path to treasure
    MazeExplorer explorer(maze_map);
    std::vector<Position> path_to_treasure = explorer.explore();

    std::cout << "Treasure found! Maze mapped." << std::endl;

    uint time_ms = absolute_time_diff_us(start_time, end_time) / 1000;
    float time_s = round(time_ms / 10.0f) / 100.0f;
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << time_s;
    std::string time_str = oss.str();
    myLCD.print(time_str.c_str());

    DEV_Delay_ms (2000);
    // // 2. Return to entrance using the path (reverse the path to treasure)

    PathFollow path_follower(maze_map);
    std::cout << "Returning to entrance..." << std::endl;
    path_follower.followPath(path_to_treasure);

    std::cout << "Exit (entrance) reached. Mission complete!" << std::endl;
}

// int main()
// {
//     stdio_init_all();

//     LCD myLCD;
//     myLCD.init();
//     myLCD.clear();
//     myLCD.print("HELLO   ");
//     sleep_ms(1500);
//     myLCD.set_backlight(0);
//     sleep_ms(1500);
//     myLCD.clear();
//     myLCD.print_wrapped("0123456789012345BYE");
//     sleep_ms(2500);
//     myLCD.clear();
//     myLCD.set_backlight(1);

//     while (true)
//     {
//         sleep_ms(1000);
//     }
// }

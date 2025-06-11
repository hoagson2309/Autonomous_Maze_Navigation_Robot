#include <cstdio>
#include <cmath>
#include <iostream>
#include "pico/stdlib.h"
#include "MotorDriver.h"
#include "HC-SR04.h"
#include "ITR20001.h"
#include "MazeMap.h"
#include "servo.h"
#include "MazeExplorer.h"
#include "PathFollow.h"
<<<<<<< HEAD
#include "lcd_display.hpp"
=======


int main(void)
{
    stdio_init_all();
    DEV_Delay_ms(2000);
    if (DEV_Module_Init() != 0)
    {
        return 1;
    }

    // // Initialize LCD
    // LCD_Init();
    // LCD_Clear();
    // LCD_SetCursor(0, 0);
    // LCD_Print("Maze Explorer");
    // DEV_Delay_ms(1000);
    // LCD_Clear();

    // Maze
    MazeMap maze_map;

    // Timer
    // absolute_time_t start_time, end_time;

    // start_time = get_absolute_time();
    std::cout << "Beginning maze exploration..." << std::endl;

    // 1. Explore the maze and search for treasure, get path to treasure
    MazeExplorer explorer(maze_map);
    std::vector<Position> path_to_treasure = explorer.explore();
    // explorer.blindExplore();

    std::cout << "Gold coin detected — timer calculating...\n";
    // end_time = get_absolute_time();
    // int64_t time_ms = round(absolute_time_diff_us(start_time, end_time) / 1000);
    // float time_s = round(time_ms / 10.0f) / 100.0f;

    // // Display result on LCD
    // LCD_Clear();
    // LCD_SetCursor(0, 0);
    // LCD_Print("Treasure Found");

    // char buffer[17];  // 16 chars + null terminator
    // snprintf(buffer, sizeof(buffer), "Time: %.2f s", time_s);
    // LCD_SetCursor(0, 1);
    // LCD_Print(buffer);

    std::cout << "Treasure found! Maze mapped." << std::endl;

    // // 2. Return to entrance using the path (reverse the path to treasure)

    PathFollow path_follower(maze_map);
    std::cout << "Returning to entrance..." << std::endl;
    path_follower.followPath(path_to_treasure);

    std::cout << "Exit (entrance) reached. Mission complete!" << std::endl;
}

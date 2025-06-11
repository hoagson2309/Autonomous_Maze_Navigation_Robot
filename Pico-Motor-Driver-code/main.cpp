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

    // start_time = get_absolute_time();
    std::cout << "Beginning maze exploration..." << std::endl;

    // 1. Explore the maze and search for treasure, get path to treasure
    MazeExplorer explorer(maze_map);
    std::vector<Position> path_to_treasure = explorer.explore();

    std::cout << "Treasure found! Maze mapped." << std::endl;
    DEV_Delay_ms (2000);
    // // 2. Return to entrance using the path (reverse the path to treasure)

    PathFollow path_follower(maze_map);
    std::cout << "Returning to entrance..." << std::endl;
    path_follower.followPath(path_to_treasure);

    std::cout << "Exit (entrance) reached. Mission complete!" << std::endl;
}

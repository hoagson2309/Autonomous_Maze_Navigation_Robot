// #include <cstdio>
// #include <iostream>
// #include "pico/stdlib.h"
// #include "MotorDriver.h"
// #include "HC-SR04.h"
// #include "ITR20001.h"
// #include "MazeMap.h"
// #include "servo.h"
// #include "MazeExplorer.h"
// #include "PathFollow.h"

// int main(void)
// {
//     stdio_init_all();
//     DEV_Delay_ms(3000);
//     if (DEV_Module_Init() != 0)
//     {
//         return 1;
//     }

//     // Sensors
//     auto f_sensor = USSensor(0, 1);
//     auto l_sensor = USSensor(2, 3);
//     auto r_sensor = USSensor(4, 5);
//     auto car_sensors = Car_UltraSensors(l_sensor, r_sensor, f_sensor);

//     uint infrared_pins[3] = {26, 27, 28};
//     auto infrared = IRSensor(infrared_pins);
    
//     // Motors
//     auto motor_driver = MotorDriver();

//     // Maze
//     MazeMap maze_map(&car_sensors, &motor_driver);

//     // Timer
//     absolute_time_t start_time, end_time;

//     // Wait for start line
//     start_time = get_absolute_time();
//     std::cout << "Start line detected. Beginning maze exploration..." << std::endl;
    
//     // 1. Explore the maze and search for treasure, get path to treasure
//     MazeExplorer explorer(maze_map, infrared, car_sensors, motor_driver);
//     std::vector<Position> path_to_treasure = explorer.explore();

//     // std::vector<Cell_E> path_to_treasure = explorer.getPath();
//     std::cout << "Gold coin detected — timer calculating...\n";
//     end_time = get_absolute_time();
//     int64_t time_ms = absolute_time_diff_us(start_time, end_time) / 1000;

//     std::cout << "Gold coin detected — timer stopped\n";
//     std::cout << "Time taken from start to treasure: " << time_ms << " ms (" << time_ms/1000.0f << " s)\n" ;
//     std::cout << "Treasure found! Maze mapped." << std::endl;

//     // 2. Return to entrance using the path (reverse the path to treasure)

//     // PathFollow path_follower(maze_map, car_sensors, motor_driver);
//     // std::cout << "Returning to entrance..." << std::endl;
//     // // path_follower.followPath(path_to_treasure);
//     // // needs changes in PathFollow to support Cell_E instead of Position

//     // std::cout << "Exit (entrance) reached. Mission complete!" << std::endl;
//     // motor_driver.Car_Run(brake, 0);
// }


#include "algorithm.h"

int main(void)
{
    stdio_init_all();
    DEV_Delay_ms(3000);
    if (DEV_Module_Init() != 0)
    {
        return 1;
    }
    
    MAZE maze;
    maze.hug_wall_right();
    // maze.solve();
}
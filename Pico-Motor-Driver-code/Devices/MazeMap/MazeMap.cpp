#include "MazeMap.h"

MazeMap::MazeMap(USSensor* sensor, MotorDriver* motor) : sensor(sensor), motor(motor) {
    robotPos = {0, 0, NORTH};
    initMaze();
}

void MazeMap::initMaze() {                                //initialize the maze
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            for (int d = 0; d < 4; d++) {
                maze[i][j].wall[d] = false;     //set all walls to false
            }
            maze[i][j].visited = false;         //marks all the cell as unvisited
        }
    }
}

void MazeMap::turnLeft() {
    motor->Car_Run(turnleft, 50);         //command robot to turn 90 degree left
    DEV_Delay_ms(turn_90deg);
    motor->Car_Run(brake, 0);
    robotPos.dir = (Direction)((robotPos.dir + 3) % 4); //left turn: +3 % 4 = -1 mod 4 = rotate counter-clockwise.
}

void MazeMap::turnRight() {
    motor->Car_Run(turnright, 50);         //command robot to turn 90 degree right
    DEV_Delay_ms(turn_90deg);
    motor->Car_Run(brake, 0);
    robotPos.dir = (Direction)((robotPos.dir + 1) % 4); //right turn: +1 % 4 = rotate clockwise.
}

void MazeMap::moveForward() {   
    motor->Car_Run(forward, 50);      //move forward a fixed amount
    DEV_Delay_ms(500); 
    motor->Car_Run(brake, 0);

    // Save old position in case we hit a wall or boundary
    int prevX = robotPos.x;
    int prevY = robotPos.y;

    // update position (x, y) based on direction
    switch(robotPos.dir) {
        case NORTH: robotPos.y++; break;    //move up
        case EAST:  robotPos.x++; break;    //move right
        case SOUTH: robotPos.y--; break;    //move down
        case WEST:  robotPos.x--; break;    //move left
    }

    // Check bounds
    if (robotPos.x < 0 || robotPos.x >= MAZE_SIZE || robotPos.y < 0 || robotPos.y >= MAZE_SIZE) {
        robotPos.x = prevX;
        robotPos.y = prevY;
        printf("Move blocked: Out of bounds!\n");
        return;
    }

    maze[robotPos.y][robotPos.x].visited = true;   //mark new cell as visited
}

void MazeMap::updateWalls() {                    //use ultrasonic sensor to detect walls
    // float front = sensor->readSensor();         //while facing forward, read the distance to the object directly in front of the robot and store it in "front"
    
    // turnLeft();                         
    // float left = sensor->readSensor();         //read the distance and store it in left
    
    // turnRight(); turnRight();           //180 degree from the current heading, robot is now facing what was originally its right side
    // float right = sensor->readSensor();         //read the distance and store it in "right"
    
    // turnLeft();                         //back to its original direction
    // ^ Fix this, we're using 3 sensors now, and a 'distances' struct to store the mesurements (in HS-SR04 file)
    int x = robotPos.x, y = robotPos.y;

    // convert relative readings to absolute directions
    if (front < 10) maze[y][x].wall[robotPos.dir] = true;            //if the wall is closer than 10cm, it marks that wall as true in the current cell
    if (left < 10)  maze[y][x].wall[(robotPos.dir + 3) % 4] = true;  // robotPos.dir gives the front, (robotPos.dir + 3) % 4
    if (right < 10) maze[y][x].wall[(robotPos.dir + 1) % 4] = true;  //(robotPos.dir + 1) % 4 = right
}

void MazeMap::printMaze() {
    for (int y = MAZE_SIZE - 1; y >= 0; y--) {        //starts from top row goes downward to 0
        for (int x = 0; x < MAZE_SIZE; x++) {         //goes from left to right
            printf(maze[y][x].visited ? "O" : ".");   //"O" for visited cell "." for unvisited cell
        }
        printf("\n");                     // new line after each row
    }
}

const Cell (&MazeMap::getMaze() const)[MAZE_SIZE][MAZE_SIZE] {
    return maze;
}
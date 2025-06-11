#include "MazeExplorer.h"

void directionDelta(int dir, int &dx, int &dy)
{
    switch (dir)
    {
    case NORTH:
        dx = 0;
        dy = 1;
        break;
    case EAST:
        dx = 1;
        dy = 0;
        break;
    case SOUTH:
        dx = 0;
        dy = -1;
        break;
    case WEST:
        dx = -1;
        dy = 0;
        break;
    default:
        dx = 0;
        dy = 0;
        break;
    }
}

Direction getNextDirection(const Position &from, const Position &to)
{
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    if (dx == 1 && dy == 0)
        return EAST;
    else if (dx == -1 && dy == 0)
        return WEST;
    else if (dx == 0 && dy == 1)
        return NORTH;
    else if (dx == 0 && dy == -1)
        return SOUTH;
    else
        return (Direction)-1;
}

MazeExplorer::MazeExplorer(MazeMap &maze_map, IRSensor &ir_sensor, Car_UltraSensors &ultra_sensors, MotorDriver &motor_driver)
    : maze_map_(maze_map), ir_sensor_(ir_sensor), ultra_sensors_(ultra_sensors), motor_driver_(motor_driver) {}

bool MazeExplorer::canMove(int direction) const
{
    Position pos = maze_map_.getRobotPosition();
    auto maze = maze_map_.getMaze();

    if (maze[pos.y][pos.x].wall[direction])
    {
        return false;
    }
    return true;
}

void MazeExplorer::turnToDirection(int direction)
{
    Position pos = maze_map_.getRobotPosition();
    while (pos.dir != direction)
    {
        std::cout << "Turning from " << pos.dir << " to " << direction << "\n";
        int diff = (direction - pos.dir + 4) % 4;
        if (diff == 1)
            maze_map_.turnRight();
        else if (diff == 3)
            maze_map_.turnLeft();
        else
            maze_map_.turnBack();
        pos = maze_map_.getRobotPosition();
    }
}

void MazeExplorer::move(int direction)
{
    turnToDirection(direction);
    if (canMove(direction))
    {
        maze_map_.moveForward();
        maze_map_.updateWalls();

        distances d = ultra_sensors_.read_all();
        motor_driver_.center_the_car(d.left, d.right);
    }
}

bool MazeExplorer::isWithinBounds(int x, int y) const
{
    return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE;
}

std::vector<Position> MazeExplorer::stackToPath(const std::stack<Position> &stk) const
{
    std::vector<Position> path;
    std::stack<Position> temp = stk;
    while (!temp.empty())
    {
        path.push_back(temp.top());
        temp.pop();
    }
    return path;
}

void MazeExplorer::blindExplore()
{
    auto wall_threshold = 30;
    auto move_speed = 75;
    auto forward_delay = 1150;

    while (true)
    {
        if (ir_sensor_.isGoalDetected() || ir_sensor_.isStartLineDetected())
        {
            std::cout << "Goal or start line detected, stopping exploration.\n";
            motor_driver_.Car_Run(brake, 0);
            return;
        }
        distances d = ultra_sensors_.read_all();
        if (d.right > wall_threshold)
        {
            motor_driver_.Car_Run(turnright, move_speed);
            motor_driver_.Car_Run(brake, 0);
        }
        else if (d.front > wall_threshold)
        {
            motor_driver_.Car_Run(forward, move_speed);
            DEV_Delay_ms(forward_delay);
            motor_driver_.Car_Run(brake, 0);
        }
        else if (d.left > wall_threshold)
        {
            motor_driver_.Car_Run(turnleft, move_speed);
            motor_driver_.Car_Run(brake, 0);
        }
        else
        {
            motor_driver_.Car_Run(turnaround, move_speed);
            motor_driver_.Car_Run(forward, move_speed);
            DEV_Delay_ms(forward_delay);
            motor_driver_.Car_Run(brake, 0);
        }
    }
}

std::vector<Position> MazeExplorer::explore()
{
    std::stack<Position> stk;
    Position start = maze_map_.getRobotPosition();
    stk.push(start);

    while (!stk.empty())
    {
        std::cout << "------------------------------------\n";

        if (ir_sensor_.isGoalDetected() || ir_sensor_.isStartLineDetected())
        {
            maze_map_.printMaze();
            return stackToPath(stk);
        }
        Position curr = maze_map_.getRobotPosition();
        auto maze = maze_map_.getMaze();
        maze[curr.y][curr.x].visited = true;
        maze_map_.updateWalls();
        std::cout << "  " << maze[curr.y][curr.x].wall[0] << "\n"  // North
                  << maze[curr.y][curr.x].wall[3] << "   "         // West
                  << maze[curr.y][curr.x].wall[1] << "\n"          // East
                  << "  " << maze[curr.y][curr.x].wall[2] << "\n"; // South

        bool moved = false;
        int dir_order[4];
        dir_order[0] = (curr.dir + 1) % 4; // right
        dir_order[1] = curr.dir;           // straight
        dir_order[2] = (curr.dir + 3) % 4; // left
        dir_order[3] = (curr.dir + 2) % 4; // back

        for (int dir : dir_order)
        {
            int dx, dy;
            directionDelta(dir, dx, dy);
            int nx = curr.x + dx;
            int ny = curr.y + dy;
            std::cout << "Checking direction: " << dir << " (nx: " << nx << ", ny: " << ny << ")\n";
            if (canMove(dir) && isWithinBounds(nx, ny) && !maze[ny][nx].visited)
            {
                std::cout << "Moving to (" << nx << ", " << ny << ") in direction " << dir << "\n";
                move(dir);
                Position afterMove = maze_map_.getRobotPosition();
                std::cout << "Robot actual position after move: (" << afterMove.x << ", " << afterMove.y << ", dir=" << afterMove.dir << ")\n";
                stk.push({nx, ny, (Direction)dir});
                moved = true;
                std::cout << "Moved to (" << nx << ", " << ny << ")." << "\n";
                std::cout << "Current stack size: " << stk.size() << "\n";
                break;
            }
        }
        if (!moved)
        {
            std::cout << "No valid moves from (" << curr.x << ", " << curr.y << "). Backtrackking...\n";
            stk.pop();
            if (!stk.empty())
            {
                Position back = stk.top();
                int backDir = getNextDirection(curr, back);
                if (backDir != -1)
                    move(backDir);
            }
        }
    }
    std::cout << "MazeExplorer::explore() finished: stack empty, returning path.\n";

    return stackToPath(stk);
}

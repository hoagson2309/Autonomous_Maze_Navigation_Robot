#include "MazeExplorer2.h"

MazeExplorer2::MazeExplorer2(IRSensor &ir_sensor, Car_UltraSensors &ultra_sensors, MotorDriver &motor_driver)
    : ir_sensor_(ir_sensor), ultra_sensors_(ultra_sensors), motor_driver_(motor_driver) {}

void MazeExplorer2::turn(Direction_E dir)
{
    switch (dir)
    {
    case TURN_RIGHT:
        motor_driver_.Car_Run(turnright, 75);
        robotDir_ = (Compass_E)((robotDir_ + 1) % 4);
        std::cout << "Turning right, new direction: " << robotDir_ << "\n";
        break;
    case TURN_LEFT:
        motor_driver_.Car_Run(turnleft, 75);
        robotDir_ = (Compass_E)((robotDir_ + 3) % 4);
        std::cout << "Turning left, new direction: " << robotDir_ << "\n";
        break;
    case TURN_BACKWARD:
        motor_driver_.Car_Run(turnaround, 75);
        robotDir_ = (Compass_E)((robotDir_ + 2) % 4);
        std::cout << "Turning around, new direction: " << robotDir_ << "\n";
        break;
    default:
        break;
    }
}

void MazeExplorer2::turnTowards(Cell_E cell)
{
    int dx = cell.x - robotPos_.x;
    int dy = cell.y - robotPos_.y;

    if (dx == 1 && dy == 0)
    {
        turn((Direction_E)((4 - robotDir_ + FACING_EAST) % 4));
    }
    else if (dx == -1 && dy == 0)
    {
        turn((Direction_E)((4 - robotDir_ + FACING_WEST) % 4));
    }
    else if (dx == 0 && dy == 1)
    {
        turn((Direction_E)((4 - robotDir_ + FACING_NORTH) % 4));
    }
    else if (dx == 0 && dy == -1)
    {
        turn((Direction_E)((4 - robotDir_ + FACING_SOUTH) % 4));
    }
    else
    {
        std::cerr << "Error: Invalid direction to turn towards.\n";
    }
}

void MazeExplorer2::moveForward(uint distance)
{
    motor_driver_.Car_Run(forward, 75);
    DEV_Delay_ms(1000 * distance);
    motor_driver_.Car_Run(brake, 0);
    std::cout << "Moved forward " << distance << " cell(s).\n";
}

std::vector<bool> MazeExplorer2::readWalls()
{
    std::vector<bool> sensor_data(3, 0);
    distances d = ultra_sensors_.read_all();
    sensor_data[0] = d.right < 15;
    sensor_data[1] = d.front < 15;
    sensor_data[2] = d.left < 15;
    std::cout << "Sensor data: Right: " << sensor_data[0] << ", Front: " << sensor_data[1] << ", Left: " << sensor_data[2] << "\n";
    return sensor_data;
}

void MazeExplorer2::updatePosition()
{
    switch (robotDir_)
    {
    case FACING_NORTH:
        robotPos_.y -= 1;
        break;
    case FACING_EAST:
        robotPos_.x += 1;
        break;
    case FACING_SOUTH:
        robotPos_.y += 1;
        break;
    case FACING_WEST:
        robotPos_.x -= 1;
        break;
    default:
        std::cerr << "Error: Invalid robot direction.\n";
        break;
    }
    std::cout << "Updated robot position: (" << robotPos_.x << ", " << robotPos_.y << ")\n";
}

void MazeExplorer2::backtrack()
{
    while (!intersections_.empty() && (robotPos_.x != intersections_.back().x || robotPos_.y != intersections_.back().y))
    {
        path_.pop_back();
        turnTowards(path_.back());
        moveForward();
        updatePosition();
    }
}

void MazeExplorer2::explore()
{
    path_.push_back(robotPos_);
    std::vector<bool> walls = readWalls();
    while (!path_.empty())
    {
        DEV_Delay_ms(1500); // Delay for debugging purposes
        if (ir_sensor_.isGoalDetected())
        {
            std::cout << "Goal detected! Stopping exploration.\n";
            return;
        }

        // Check if the robot on an intersection
        if (walls[0] + walls[1] + walls[2] < 2)
        {
            intersections_.push_back(robotPos_);
        }

        // Check if the robot is at a dead end
        if (walls[0] + walls[1] + walls[2] == 3)
        {
            std::cout << "Dead end detected at (" << robotPos_.x << ", " << robotPos_.y << "). Backtracking...\n";
            backtrack();
            std::cout << "Backtracked to (" << robotPos_.x << ", " << robotPos_.y << "). Continuing exploration...\n";
            continue;
        }

        // move based on wall detection
        if (!walls[0])
        {
            turn(TURN_RIGHT);
        }
        else if (!walls[1])
        {
        }
        else if (!walls[2])
        {
            turn(TURN_LEFT);
        }
        moveForward();
        updatePosition();
        path_.push_back(robotPos_);
        walls = readWalls();
        std::cout << "Path length: " << path_.size() << "\n";
    }
}

std::vector<Cell_E> MazeExplorer2::getPath() const
{
    return path_;
}
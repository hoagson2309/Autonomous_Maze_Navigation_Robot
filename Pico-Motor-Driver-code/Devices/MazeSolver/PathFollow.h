#include <vector>
#include "../MazeMap/MazeMap.h"
#include "../Motors/MotorDriver.h"
#include "../Sensor/HC-SR04.h"

enum class PathFollowerState
{
    FORWARD,
    TURN_LEFT,
    TURN_RIGHT,
    AVOID_OBSTACLE,
    STOP
};

class PathFollower
{
public:
    PathFollower(MotorDriver *motor, USSensor *sensor);

    void setPath(const std::vector<Position> &path);
    void start();
    void update();
    bool isFinished() const;

private:
    PathFollowerState state_;
    std::vector<Position> path_;
    size_t currentPositionIndex_;
    MotorDriver *motor_;
    USSensor *sensor_;
    Direction currentDirection_;

    Direction getNextDirection(const Position &from, const Position &to) const;

    void handleIdle();
    void handleFetchNext();
    void handleTurn();
    void handleMoveForward();
    void handleCheckObstacle();
    void handleArrived();
    void handleStopped();
};

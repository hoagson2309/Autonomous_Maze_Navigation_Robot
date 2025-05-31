#include <vector>
#include "../MazeMap/MazeMap.h"
#include "../MazeExplorer/MazeExplorer.h"
#include "../Sensor/HC-SR04.h"

class PathFollow
{
public:
    PathFollow(MazeMap &maze_map, Car_UltraSensors &sensors);

    bool followPath(const std::vector<Position> &path, int num_moves = -1);
    void turnToDirection(int direction);

private:
    MazeMap &maze_map_;
    Car_UltraSensors &sensors_;

    bool moveToNext(const Position &next);
    bool isPathClear() const;
};

#ifndef __MAZESOLVER_H_
#define __MAZESOLVER_H_

#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include "../MazeMap/MazeMap.h"

struct Node
{
    Position pos;
    int g;
    int f;

    bool operator>(const Node &other) const
    {
        return f > other.f;
    }

    Node(Position p, int g_, int f_) : pos(p), g(g_), f(f_) {}
};

class MazeSolver
{
public:
    MazeSolver(MazeMap &maze_map);
    std::vector<Position> aStar(Position start, Position goal);

private:
    MazeMap *maze_map_;

    int pos_hash(const Position &pos) const;
    int heuristic(const Position &a, const Position &b) const;
    std::vector<Position> reconstructPath(const std::unordered_map<int, Position> &cameFrom, Position start, Position goal) const;
};

#endif

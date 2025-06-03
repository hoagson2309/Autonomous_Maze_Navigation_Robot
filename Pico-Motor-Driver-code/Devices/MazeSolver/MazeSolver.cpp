#include "MazeSolver.h"

MazeSolver::MazeSolver(MazeMap &maze_map)
    : maze_map_(&maze_map) {}

std::vector<Position> MazeSolver::aStar(Position start, Position goal)
{
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openSet;
    std::unordered_map<int, Position> cameFrom;
    std::unordered_map<int, int> gScore;

    gScore[pos_hash(start)] = 0;
    int fScore = heuristic(start, goal);
    openSet.push({start, 0, fScore});

    const std::vector<Position> directions = {
        Position{-1, 0, WEST}, Position{0, 1, SOUTH}, Position{1, 0, EAST}, Position{0, -1, NORTH}}; // WEST, SOUTH, EAST, NORTH

    const auto &maze = maze_map_->getMaze();

    while (!openSet.empty())
    {
        Node current = openSet.top();
        openSet.pop();

        if (current.pos.x == goal.x && current.pos.y == goal.y)
        {
            return reconstructPath(cameFrom, start, goal);
        }

        for (int dir = 0; dir < 4; ++dir)
        {
            int nx = current.pos.x + directions[dir].x;
            int ny = current.pos.y + directions[dir].y;
            if (nx < 0 || nx >= MAZE_SIZE || ny < 0 || ny >= MAZE_SIZE)
                continue;
            if (maze[current.pos.y][current.pos.x].wall[dir])
                continue;

            Position neighbor = {nx, ny, directions[dir].dir};
            int tentative_gScore = gScore[pos_hash(current.pos)] + 1;

            if (!gScore.count(pos_hash(neighbor)) || tentative_gScore < gScore[pos_hash(neighbor)])
            {
                cameFrom[pos_hash(neighbor)] = current.pos;
                gScore[pos_hash(neighbor)] = tentative_gScore;
                fScore = tentative_gScore + heuristic(neighbor, goal);
                openSet.push({neighbor, tentative_gScore, fScore});
            }
        }
    }
    return {};
}

int MazeSolver::pos_hash(const Position &pos) const
{
    return pos.y * MAZE_SIZE + pos.x;
}

int MazeSolver::heuristic(const Position &a, const Position &b) const
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}

std::vector<Position> MazeSolver::reconstructPath(const std::unordered_map<int, Position> &cameFrom, Position start, Position goal) const
{
    std::vector<Position> path;
    Position p = goal;
    while (!(p.x == start.x && p.y == start.y))
    {
        path.push_back(p);
        p = cameFrom.at(pos_hash(p));
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}
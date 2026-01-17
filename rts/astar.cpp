#include "astar.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <list>
#include <vector>




int AStar::octileDistance(int x1, int y1, int x2, int y2) {
    int dx = abs(x1 - x2);
    int dy = abs(y1 - y2);
    int D = 10;
    int D2 = 14;
    return D * (dx + dy) + (D2 - 2 * D) * std::min(dx, dy);
}

Node* AStar::min_f(std::vector<Node*>& openSet) {
    Node* best = openSet[0];
    for (size_t i = 1; i < openSet.size(); i++)
        if (openSet[i]->f < best->f) best = openSet[i];
    return best;
}

std::vector<Node*> AStar::GetNeighbours(const std::vector<std::vector<bool>>& grid, Node* current, std::list<Node>& allNodes) {
    std::vector<Node*> neighbours;
    int rows = grid.size();
    int cols = grid[0].size();
    Vector2 directions[8] = { {0,1},{0,-1},{1,0},{-1,0},{1,1},{1,-1},{-1,1},{-1,-1} };

    for (auto& dir : directions) {
        int nx = int(current->pos.x + dir.x);
        int ny = int(current->pos.y + dir.y);

        if (nx < 0 || nx >= cols || ny < 0 || ny >= rows) continue;
        if (grid[ny][nx]) continue;

        if (dir.x != 0 && dir.y != 0) {
            if (grid[int(current->pos.y)][nx] || grid[ny][int(current->pos.x)]) continue;
        }

        Node* neighbour = nullptr;
        for (auto& n : allNodes)
            if ((int)n.pos.x == nx && (int)n.pos.y == ny)
                neighbour = &n;

        if (!neighbour) {
            allNodes.emplace_back(Vector2{ static_cast<float>(nx), static_cast<float>(ny) });
            neighbour = &allNodes.back();
        }

        neighbours.push_back(neighbour);
    }

    return neighbours;
}

std::vector<Vector2> AStar::reconstruct_path(Node* goal) {
    std::vector<Vector2> path;
    Node* current = goal;
    while (current) {
        path.push_back(current->pos);
        current = current->parent;
    }
    std::reverse(path.begin(), path.end());
	return path;
    
}
std::vector<Vector2> AStar::a_star(const std::vector<std::vector<bool>>& grid, Vector2 start, Vector2 goal) {
    int rows = grid.size();
    int cols = grid[0].size();

    if (start.x < 0 || start.x >= cols || start.y < 0 || start.y >= rows ||
        goal.x < 0 || goal.x >= cols || goal.y < 0 || goal.y >= rows) {
        std::cout << "Start or goal out of grid!\n";
        return {};
    }

    if (grid[int(start.y)][int(start.x)] ||
        grid[int(goal.y)][int(goal.x)]) {
        std::cout << "Start or goal is blocked!\n";
        return {};
    }

    std::vector<Node*> openSet;
    std::vector<Node*> closedSet;
    std::list<Node> allNodes;

    allNodes.emplace_back(start);
    Node* startNode = &allNodes.back();

    startNode->h = octileDistance(int(start.x), int(start.y),
        int(goal.x), int(goal.y));
    startNode->f = startNode->h;

    openSet.push_back(startNode);

    while (!openSet.empty()) {
        Node* current = min_f(openSet);

        if ((int)current->pos.x == (int)goal.x &&
            (int)current->pos.y == (int)goal.y) {
            
            return reconstruct_path(current);
        }

        openSet.erase(
            std::remove(openSet.begin(), openSet.end(), current),
            openSet.end()
        );
        closedSet.push_back(current);

        auto neighbours = GetNeighbours(grid, current, allNodes);
        for (auto neighbour : neighbours) {
            if (!neighbour) continue;
            if (std::find(closedSet.begin(), closedSet.end(), neighbour)
                != closedSet.end()) continue;

            int cost = ((int)current->pos.x != (int)neighbour->pos.x &&
                (int)current->pos.y != (int)neighbour->pos.y)
                ? 14 : 10;
            int tentative_g = current->g + cost;

            bool inOpen = std::find(openSet.begin(), openSet.end(), neighbour)
                != openSet.end();
            if (!inOpen) {
                neighbour->h = octileDistance(int(neighbour->pos.x),
                    int(neighbour->pos.y),
                    int(goal.x),
                    int(goal.y));
                openSet.push_back(neighbour);
            }

            if (!inOpen || tentative_g < neighbour->g) {
                neighbour->parent = current;
                neighbour->g = tentative_g;
                neighbour->f = neighbour->g + neighbour->h;
            }
        }
    }

    std::cout << "No path found.\n";
}
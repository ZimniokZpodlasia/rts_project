#include <vector>
#include <list>
#include "raylib.h"


struct Node {
    Vector2 pos;
    int g = 0;
    int h = 0;
    int f = 0;
    Node* parent = nullptr;

    Node(Vector2 p) : pos(p) {}
};

class AStar {
public:
   
 

    std::vector<Vector2> a_star(const std::vector<std::vector<bool>>& grid,Vector2 start, Vector2 goal);

private:
    std::vector<std::vector<bool>> grid;

    int octileDistance(int x1, int y1, int x2, int y2);

    Node* min_f(std::vector<Node*>& openSet);

    std::vector<Node*> GetNeighbours(
        const std::vector<std::vector<bool>>& grid,
        Node* current,
        std::list<Node>& allNodes
    );

    std::vector<Vector2> reconstruct_path(Node* goal);
};

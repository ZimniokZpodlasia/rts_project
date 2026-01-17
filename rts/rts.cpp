#include "raylib.h"
#include "Unit.h"
#include <vector>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include "astar.h"





int main()
{
    

	const int screenWidth = 2000;
	const int screenHeight = 1000;

	const int cellSize = 64;
    InitWindow(screenWidth
        , screenHeight, "RTS");
    SetTargetFPS(60);

    Vector2 selectionStart = { 0, 0 };
    Vector2 selectionEnd = { 0, 0 };
    bool selecting = false;
    srand(time(nullptr)); 

    int gridWidth = screenWidth / cellSize;
    int gridHeight = screenHeight / cellSize;

    std::vector<std::vector<bool>> grid(gridHeight, std::vector<bool>(gridWidth, false));
	AStar astar;
    

    


    std::vector<Unit> units;
    Vector2 startCell = { 8, 4 };
    Vector2 startPos = { startCell.x * cellSize,
                         startCell.y * cellSize};
    units.emplace_back(startPos);
    startCell = { 1, 4 };
    startPos = { startCell.x * cellSize,
                         startCell.y * cellSize };
    units.emplace_back(startPos);
    

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            selectionStart = GetMousePosition();
            selectionEnd = selectionStart;
            selecting = true;

            
            for (auto& u : units)
                u.selected = false;
        }

       
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && selecting)
        {
            selectionEnd = GetMousePosition();
        }

       
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && selecting)
        {
            selecting = false;

            Rectangle selectionRect = {
                std::fmin(selectionStart.x, selectionEnd.x),
                std::fmin(selectionStart.y, selectionEnd.y),
                std::fabs(selectionEnd.x - selectionStart.x),
                std::fabs(selectionEnd.y - selectionStart.y)
            };

            
            if (selectionRect.width < 5 && selectionRect.height < 5)
            {
                for (auto& u : units)
                {
                    if (CheckCollisionPointCircle(
                        GetMousePosition(), u.position , 16))
                    {
                        u.selected = true;
                        break;
                    }
                }
            }
            else 
            {
                for (auto& u : units)
                {
                    if (CheckCollisionPointRec(u.position, selectionRect))
                        u.selected = true;
                }
            }
        }

       
        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            Vector2 targetMouse = GetMousePosition();
            for (auto& u : units) {
                if (!u.selected) continue;
				u.setAstarTarget(targetMouse);
                Vector2 startCell = { floor(u.position.x / cellSize), floor(u.position.y / cellSize) };
                Vector2 goalCell = { floor(targetMouse.x / cellSize), floor(targetMouse.y / cellSize) };
				
                auto path = astar.a_star(grid, startCell, goalCell);
                if (!path.empty()) {
                    std::vector<Vector2> worldPath;
                    for (auto& p : path) {
                        worldPath.push_back({
                            p.x * cellSize + cellSize / 2.0f,
                            p.y * cellSize + cellSize / 2.0f
                            });
                    }
                    u.SetPath(worldPath);
                }
            }
        }
		if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
			Vector2 obstacleMouse = GetMousePosition();
			int gridX = static_cast<int>(obstacleMouse.x) / cellSize;
			int gridY = static_cast<int>(obstacleMouse.y) / cellSize;
			if (gridX >= 0 && gridX < gridWidth &&
				gridY >= 0 && gridY < gridHeight)
			{
                grid[gridY][gridX] = true;
			}
		}
        if (IsMouseButtonDown(MOUSE_BUTTON_EXTRA)) {
            Vector2 obstacleMouse = GetMousePosition();
            int gridX = static_cast<int>(obstacleMouse.x) / cellSize;
            int gridY = static_cast<int>(obstacleMouse.y) / cellSize;
            if (gridX >= 0 && gridX < gridWidth &&
                gridY >= 0 && gridY < gridHeight)
            {
                grid[gridY][gridX] = false;
            }
        }




        for (auto& u : units)
            u.Update(dt);

        

        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        for (int y = 0; y < gridHeight; y++)
        {
            for (int x = 0; x < gridWidth; x++)
            {
                Rectangle cell = { x * cellSize, y * cellSize, (float)cellSize, (float)cellSize };

                if (grid[y][x] == 1)
                    DrawRectangleRec(cell, DARKGRAY);

                
            }
        }
        for (auto& u : units)
        {
            u.Draw();
            if (u.selected)
                
                
				DrawCircleLines((int)u.position.x, (int)u.position.y, 25, RED);
		

                    
            
			            
			       
			        

            
        }

        
        if (selecting)
        {
            Rectangle r = {
                std::fmin(selectionStart.x, selectionEnd.x),
                std::fmin(selectionStart.y, selectionEnd.y),
                std::fabs(selectionEnd.x - selectionStart.x),
                std::fabs(selectionEnd.y - selectionStart.y)
            };

            DrawRectangleLinesEx(r, 1.5f, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}





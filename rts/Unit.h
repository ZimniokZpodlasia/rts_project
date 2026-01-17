#pragma once
#include "raylib.h"
#include "Animation.h"
#include <map>
#include <vector>

enum class UnitState {
    Idle, Up, Down, Left, Right,
    UpLeft, UpRight, DownLeft, DownRight
};

class Unit {
public:
    Unit(Vector2 startPos);

    void Update(float dt);
    void Draw();
    Vector2 position;
	bool selected = false;
	void SetPath(std::vector<Vector2> path);
    void SetTarget(Vector2 target);
	void setAstarTarget(Vector2 astartarget);
	

private:
    
    void UpdateMovement(float dt);
    void UpdateState();
	int currentPathIndex = 0;
    std::vector<Vector2> path;
    Vector2 target;
	Vector2 astarTarget;
    float speed;
	float colradius = 15.0f;

    UnitState state;
    std::map<UnitState, Animation> animations;
};


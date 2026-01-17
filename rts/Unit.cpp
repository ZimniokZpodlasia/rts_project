#include "Unit.h"
#include <cmath>
#include <vector>

Unit::Unit(Vector2 startPos)
    : position(startPos), target(startPos), astarTarget(startPos), speed(200.0f), state(UnitState::Idle)
{
    animations[UnitState::Idle] = Animation(LoadTexture("resources/idle.png"), 4, 4);
    animations[UnitState::Up] = Animation(LoadTexture("resources/up.png"), 4, 8);
    animations[UnitState::Down] = Animation(LoadTexture("resources/down.png"), 4, 8);
    animations[UnitState::Left] = Animation(LoadTexture("resources/left.png"), 4, 8);
    animations[UnitState::Right] = Animation(LoadTexture("resources/right.png"), 4, 8);
    animations[UnitState::UpLeft] = Animation(LoadTexture("resources/upleft.png"), 4, 8);
    animations[UnitState::UpRight] = Animation(LoadTexture("resources/upright.png"), 4, 8);
    animations[UnitState::DownLeft] = Animation(LoadTexture("resources/downleft.png"), 4, 8);
    animations[UnitState::DownRight] = Animation(LoadTexture("resources/downright.png"), 4, 8);
}

void Unit::setAstarTarget(Vector2 t) {
    astarTarget = t;
}

void Unit::SetTarget(Vector2 t) {
    target = t;
}

void Unit::SetPath(std::vector<Vector2> newpath) {
    path = newpath;
    currentPathIndex = 0;
}

void Unit::Update(float dt) {
    UpdateMovement(dt);
    animations[state].Update(dt);
}
// to do :
//* bezier curve movement
//* acceleration/deceleration



void Unit::UpdateMovement(float dt) {
    if (path.empty()) return;

    if (currentPathIndex >= path.size()) {
        currentPathIndex = 0;
        state = UnitState::Idle;
        path.clear();
        return;
    }

    bool isLastNode = (currentPathIndex == path.size() - 1);
    target = isLastNode ? astarTarget : path[currentPathIndex];
    
    
    
    
    Vector2 d = { target.x - position.x, target.y - position.y };
    float dist = sqrtf(d.x * d.x + d.y * d.y);

    if (dist < speed * dt) {
        position = target;
        currentPathIndex++;
        if (currentPathIndex >= path.size()) {
            state = UnitState::Idle;
            path.clear();
            currentPathIndex = 0;
        }
        return;
    }

    if (dist > 0) {
        d.x /= dist;
        d.y /= dist;
    }

    position.x += d.x * speed * dt;
    position.y += d.y * speed * dt;

    if (d.x <= -0.5f && d.y <= -0.5f) state = UnitState::UpLeft;
    else if (d.x >= 0.5f && d.y <= -0.5f) state = UnitState::UpRight;
    else if (d.x <= -0.5f && d.y >= 0.5f) state = UnitState::DownLeft;
    else if (d.x >= 0.5f && d.y >= 0.5f) state = UnitState::DownRight;
    else if (d.y <= -0.5f) state = UnitState::Up;
    else if (d.y >= 0.5f) state = UnitState::Down;
    else if (d.x <= -0.5f) state = UnitState::Left;
    else if (d.x >= 0.5f) state = UnitState::Right;
}

void Unit::Draw() {
    animations[state].Draw(position, 3.0f);
}

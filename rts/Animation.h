
#pragma once
#include "raylib.h"

class Animation {
public:
    Animation();
    Animation(Texture2D tex, int frames, float speed);

    void Update(float dt);
    void Draw(Vector2 pos, float scale);

    void SetSpeed(float speed);
    void Reset();

private:
    Texture2D texture;
    Rectangle frameRec;
    int frameCount;
    int currentFrame;
    float frameSpeed;
    float timer;
};


#include "Animation.h"

Animation::Animation()
    : texture{}, frameCount(0), currentFrame(0),
    frameSpeed(8.0f), timer(0.0f) {
}

Animation::Animation(Texture2D tex, int frames, float speed)
    : texture(tex), frameCount(frames), frameSpeed(speed),
    currentFrame(0), timer(0.0f)
{
    frameRec = {
        0, 0,
        (float)tex.width / frames,
        (float)tex.height
    };
}

void Animation::Update(float dt) {
    timer += dt;
    if (timer >= 1.0f / frameSpeed) {
        timer = 0.0f;
        currentFrame = (currentFrame + 1) % frameCount;
        frameRec.x = frameRec.width * currentFrame;
    }
}

void Animation::Draw(Vector2 pos, float scale)
{
    Rectangle dest = {
        pos.x,                  
        pos.y,
        frameRec.width * scale,
        frameRec.height * scale
    };

    Vector2 origin = {
        frameRec.width / 2.0f * scale,  
        frameRec.height / 2.0f * scale
    };

    DrawTexturePro(texture, frameRec, dest, origin, 0.0f, WHITE);
}

void Animation::SetSpeed(float speed) {
    frameSpeed = speed;
}

void Animation::Reset() {
    currentFrame = 0;
    timer = 0;
    frameRec.x = 0;
}

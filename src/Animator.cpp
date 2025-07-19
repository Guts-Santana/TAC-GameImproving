#include "Animator.h"

Animator::Animator(GameObject& associated): Component(associated),
    frameStart(0), frameEnd(0), frameTime(0), currentFrame(0), timeElapsed(0), flip(SDL_FLIP_NONE){}

void Animator::Update(float dt) {
    if(frameTime != 0){
        timeElapsed+=dt;
    }
    if(timeElapsed >  frameTime){
        currentFrame++;
        timeElapsed-=frameTime;
        if(currentFrame > frameEnd){
            currentFrame = frameStart;
        }

        SpriteRenderer* spriteRenderer = dynamic_cast<SpriteRenderer*>(associated.GetComponent("SpriteRenderer"));
        spriteRenderer->SetFrame(currentFrame, flip);
    }



}
void Animator::Render() {}

bool Animator::Is(const char* type) const {
    return strcmp(type, "Animator")==0;
}

void Animator::SetAnimation(const char* name) {
    if (currentAnimation == name) return;
    currentAnimation = name;
    auto it = animations.find(name);
    if (it != animations.end()) {
        frameStart = it->second.frameStart;
        frameEnd = it->second.frameEnd;
        frameTime = it->second.frameTime;
        currentFrame = frameStart;
        timeElapsed = 0;
        if (strcmp(name, "idle")!=0 && strcmp(name, "dead")!=0 && strcmp(name, "hit")!=0)
            flip = it->second.flip;
        SpriteRenderer* spriteRenderer = dynamic_cast<SpriteRenderer*>(associated.GetComponent("SpriteRenderer"));
        if (spriteRenderer != nullptr) {
            spriteRenderer->SetFrame(currentFrame, flip);
        }
    }
}



void Animator::AddAnimation(const char* name, Animation anim){
    auto it = animations.find(name);
    if (it == animations.end()) {
        animations[name] = anim;
    }

};

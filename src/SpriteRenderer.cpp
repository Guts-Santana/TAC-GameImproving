#include "SpriteRenderer.h"
#include "GameObject.h"
#include <iostream>


SpriteRenderer::SpriteRenderer(GameObject& associated): Component(associated), sprite(){
}

SpriteRenderer::SpriteRenderer(GameObject& associated, const char* file, int frameCountW, int frameCountH): Component(associated),
    sprite(file, frameCountW, frameCountH){
    sprite.SetFrame(0);
}


void SpriteRenderer::Open(const char* file){
    sprite.Open(file);
}
void SpriteRenderer::SetFrameCount(int frameCountW, int frameCountH){
    sprite.SetFrameCount(frameCountW, frameCountH);
}

void SpriteRenderer::SetFrame(int frame){
    sprite.SetFrame(frame);
}

void SpriteRenderer::Update(float dt) {};
void SpriteRenderer::Render() {
    sprite.Render(associated.box.x, associated.box.y, associated.box.w, associated.box.h);
}

bool SpriteRenderer::Is(const char* type) const {
    return (strcmp(type, "SpriteRenderer")==0);
}

void SpriteRenderer::SetCameraFollower(bool cameraFollower){
    sprite.cameraFollower = cameraFollower;
}

#include "SpriteRenderer.h"
#include "GameObject.h"
#include <iostream>


SpriteRenderer::SpriteRenderer(GameObject& associated): Component(associated), sprite(){
}

SpriteRenderer::SpriteRenderer(GameObject& associated, const char* file, int frameCountW, int frameCountH): Component(associated),
    sprite(file, frameCountW, frameCountH), angle(0){
    sprite.SetFrame(0);
}


void SpriteRenderer::Open(const char* file){
    sprite.Open(file);
}
void SpriteRenderer::SetFrameCount(int frameCountW, int frameCountH){
    sprite.SetFrameCount(frameCountW, frameCountH);
}

void SpriteRenderer::SetFrame(int frame, SDL_RendererFlip flip){
    sprite.SetFrame(frame);
    sprite.SetFlip(flip);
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

void SpriteRenderer::SetScale(float x, float y){
    Vec2 center = associated.box.Center();
    sprite.SetScale(x,y);

    associated.box.w = sprite.GetWidth();
    associated.box.h = sprite.GetHeight();

    associated.box.x = center.x - associated.box.w / 2;
    associated.box.y = center.y - associated.box.h / 2;
}

void SpriteRenderer::SetAngle(float angle){
    float angle_graus = angle*(180.0/M_PI);
    sprite.SetAngle(angle_graus);

}

void SpriteRenderer::SetFlip(SDL_RendererFlip flip){
    sprite.SetFlip(flip);
    
}
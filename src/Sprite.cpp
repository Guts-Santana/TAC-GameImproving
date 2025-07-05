#include "Sprite.h"
#include "Game.h"
#include "Camera.h"

#include <iostream>
using namespace std;

Sprite::Sprite(){
    texture = nullptr;
    cameraFollower = false;
}

Sprite::Sprite(const char* file, int frameCountW, int frameCoutH):
    frameCountW(frameCountW), frameCountH(frameCoutH), scale(1,1), 
    flip(SDL_FLIP_NONE), angle(0)
{
    texture = nullptr;
    cameraFollower = false;
    Open(file);
}

Sprite::~Sprite(){}

void Sprite::Open(const char* file){
    if (texture != nullptr){
        SDL_DestroyTexture(texture);
    }

    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    texture = IMG_LoadTexture(renderer, file);
    if (texture == nullptr){
        cerr << "SDL LoadTexture Error: "<< IMG_GetError() << '\n';
    }

    if (SDL_QueryTexture(texture, nullptr, nullptr, &width, &height)){
        cerr << "SDL QueryTexture Error: " << SDL_GetError() << '\n';
    }
    SetClip(0, 0, width, height);
}

void Sprite::SetClip(int x, int y, int w, int h){
    clipRect.x = x;
    clipRect.y = y;
    clipRect.w = w;
    clipRect.h = h;

}

void Sprite::Render(int x, int y, int w, int h,float zoom){
    int renderX = x;
    int renderY = y;
    if (!cameraFollower) {
        renderX -= (int)Camera::pos.x;
        renderY -= (int)Camera::pos.y;
    }
    SDL_Rect rect = {renderX, renderY, (int)((float)w*zoom), (int)((float)h*zoom)};
    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    SDL_RenderCopyEx(renderer, texture, &clipRect, &rect, angle, nullptr, flip);
}

int Sprite::GetWidth(){
    return (width/frameCountW)*scale.x;
}

int Sprite::GetHeight(){
    return (height/frameCountH)*scale.y;
}

bool Sprite::IsOpen(){
    if (texture!=nullptr)
        return true;
    return false;
}

void Sprite::SetFrame(int frame, SDL_RendererFlip flip){
    int frameWidth = width / frameCountW;
    int frameHeight = height / frameCountH;

    
    int row = frame / frameCountW;
    int col = frame % frameCountW; 

    int x = col * frameWidth;
    int y = row * frameHeight;

    
    if (x + frameWidth <= width && y + frameHeight <= height) {
        SetClip(x, y, frameWidth, frameHeight); // Define o recorte
    } else {
        cerr << "Frame: " << frame << " está fora do espaço da imagem!" << endl;
    }
}

void Sprite::SetFrameCount(int frameCountW, int FrameCountH){
    this->frameCountW = frameCountW;
    this->frameCountH = frameCountH;
}

void Sprite::SetScale(float x, float y){
    scale = Vec2(x,y);

}

Vec2 Sprite::GetScale(){
    return scale;
}

void Sprite::SetFlip(SDL_RendererFlip flip){
    this->flip=flip;
}

void Sprite::SetAngle(float angle){
    this->angle=angle;
}
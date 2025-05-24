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
    frameCountW(frameCountW), frameCountH(frameCoutH)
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

void Sprite::Render(int x, int y, int w, int h){
    int renderX = x;
    int renderY = y;
    if (!cameraFollower) {
        renderX -= (int)Camera::pos.x;
        renderY -= (int)Camera::pos.y;
    }
    SDL_Rect rect = {renderX, renderY, w, h};
    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    SDL_RenderCopy(renderer, texture, &clipRect, &rect);
}

int Sprite::GetWidth(){
    return width/frameCountW;
}

int Sprite::GetHeight(){
    return height/frameCountH;
}

bool Sprite::IsOpen(){
    if (texture!=nullptr)
        return true;
    return false;
}

void Sprite::SetFrame(int frame){
    // Calcula a largura e altura de cada frame
    int frameWidth = width / frameCountW;
    int frameHeight = height / frameCountH;

    // Calcula o índice da linha (y) e da coluna (x) do frame
    int row = frame / frameCountW; // Número de linhas a pular
    int col = frame % frameCountW; // Número de colunas a pular

    // Calcula o ponto de início do frame
    int x = col * frameWidth;
    int y = row * frameHeight;

    // Verifica se o frame está dentro do espaço da imagem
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
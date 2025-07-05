#ifndef SPRITE_H
#define SPRITE_H

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"
#include "Vec2.h"


class Sprite {
    private:
        SDL_Texture* texture;
        int width;
        int height;
        SDL_Rect clipRect;

        int frameCountW;
        int frameCountH;

        SDL_RendererFlip flip;
        Vec2 scale;
        float angle;


    public:
        bool cameraFollower;

        Sprite();
        Sprite(const char*, int frameCountW = 1, int frameCountH = 1);
        ~Sprite();
        void Open(const char*);
        void SetClip(int, int, int, int);
        void Render(int, int, int, int,float=1);
        int GetWidth();
        int GetHeight();
        bool IsOpen();
        void SetFrame(int, SDL_RendererFlip = SDL_FLIP_NONE);
        void SetFrameCount(int, int);

        void SetScale(float, float);
        Vec2 GetScale();
        void SetFlip(SDL_RendererFlip flip);
        void SetAngle(float angle);
};

#endif
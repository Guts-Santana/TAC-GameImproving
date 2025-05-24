#ifndef SPRITE_H
#define SPRITE_H

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"


class Sprite {
    private:
        SDL_Texture* texture;
        int width;
        int height;
        SDL_Rect clipRect;

        int frameCountW;
        int frameCountH;


    public:
        bool cameraFollower;

        Sprite();
        Sprite(const char*, int frameCountW = 1, int frameCountH = 1);
        ~Sprite();
        void Open(const char*);
        void SetClip(int, int, int, int);
        void Render(int, int, int, int);
        int GetWidth();
        int GetHeight();
        bool IsOpen();
        void SetFrame(int);
        void SetFrameCount(int, int);
};

#endif
#ifndef ANIMATION_H
#define ANIMATION_H

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"

class Animation{
    public:
    int frameStart;
    int frameEnd;
    float frameTime;
    SDL_RendererFlip flip;

    Animation();
    //Animation(int, int, float);
    Animation(int, int, float, SDL_RendererFlip flip = SDL_FLIP_NONE);
    void SetFlip(SDL_RendererFlip flip) {
        this->flip = flip;
    };
};

#endif
#ifndef MUSIC_H
#define MUSIC_H 

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"


class Music{
    private:
        Mix_Music* music;
    
    public:
        Music();
        Music(const char*);
        ~Music();
        void Play(int);
        void Stop(int);
        void Open(const char*);
        bool IsOpen();
};

#endif
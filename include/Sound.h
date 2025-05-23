#ifndef SOUND_H
#define SOUND_H

#define INCLUDE_SDL
#define INCLUDE_SDL_MIXER

#include <string>
#include "SDL_include.h"

class Sound {
    private:
    Mix_Chunk* chunk;
    int channel;

    public:
        Sound();
        Sound(const char*);
        ~Sound();

        void Play(int = 1);
        void Stop();
        void Open(const char*);
        bool IsOpen() const;


};

#endif
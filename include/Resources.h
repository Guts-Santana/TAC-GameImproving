#ifndef RESOURCES_H
#define RESOURCES_H

#define INCLUDE_SDL
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"
#include <unordered_map>
#include "Game.h"

class Resources {
public:
    static SDL_Texture* GetImage(const char* file);
    static void ClearImages();

    static Mix_Music* GetMusic(const char* file);
    static void ClearMusics();

    static Mix_Chunk* GetSound(const char* file);
    static void ClearSounds();

    static void ClearAll();

private:
    static std::unordered_map<std::string, SDL_Texture*> imageTable;
    static std::unordered_map<std::string, Mix_Music*> musicTable;
    static std::unordered_map<std::string, Mix_Chunk*> soundTable;
};

#endif
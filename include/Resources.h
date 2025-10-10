#ifndef RESOURCES_H
#define RESOURCES_H

#define INCLUDE_SDL
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"
#include <unordered_map>
#include "Game.h"
#include "SDL2/SDL_ttf.h"


class Resources {
public:
    static SDL_Texture* GetImage(const char* file);
    static void ClearImages();

    static Mix_Music* GetMusic(const char* file);
    static void ClearMusics();

    static Mix_Chunk* GetSound(const char* file);
    static void ClearSounds();

    static void ClearAll();
    static TTF_Font* GetFont(const std::string& file, int ptsize);
    static void ClearFonts();
    static SDL_Color GetColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255);

private:
    static std::unordered_map<std::string, SDL_Texture*> imageTable;
    static std::unordered_map<std::string, Mix_Music*> musicTable;
    static std::unordered_map<std::string, Mix_Chunk*> soundTable;
    static std::unordered_map<std::string, TTF_Font*> fontTable;
};

#endif
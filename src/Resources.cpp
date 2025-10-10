#include "Resources.h"
#include <SDL2/SDL_image.h>
#include <iostream>


// inicializar as tabelas
std::unordered_map<std::string, SDL_Texture*> Resources::imageTable;
std::unordered_map<std::string, Mix_Music*> Resources::musicTable;
std::unordered_map<std::string, Mix_Chunk*> Resources::soundTable;
std::unordered_map<std::string, TTF_Font*> Resources::fontTable;



SDL_Texture* Resources::GetImage(const char* file) {
    auto it = imageTable.find(file);
    if (it != imageTable.end()) {
        return it->second;
    }

    SDL_Texture* texture = IMG_LoadTexture(Game::GetInstance().GetRenderer(), file);

    if (texture == nullptr) {
        std::cerr << "Erro no IMG_LoadTexture: " << SDL_GetError() << std::endl;
        exit(1);
    }

    imageTable[file] = texture;
    return texture;
}

void Resources::ClearImages() {
    for (auto& pair : imageTable) {
        if (pair.second) {
            SDL_DestroyTexture(pair.second);
        }
    }
    imageTable.clear();
}

Mix_Music* Resources::GetMusic(const char* file) {
    auto it = musicTable.find(file);
    if (it != musicTable.end()) {
        return it->second;
    }

    Mix_Music* music = Mix_LoadMUS(file);

    if (!music) {
        std::cerr << "Erro no Mix_LoadMUS: " << Mix_GetError() << std::endl;
        return nullptr;
    }

    musicTable[file] = music;
    return music;
}

void Resources::ClearMusics() {
    for (auto& pair : musicTable) {
        if (pair.second) {
            Mix_FreeMusic(pair.second);
        }
    }
    musicTable.clear();
}

Mix_Chunk* Resources::GetSound(const char* file) {
    auto it = soundTable.find(file);
    if (it != soundTable.end()) {
        return it->second;
    }

    Mix_Chunk* chunk = Mix_LoadWAV(file);
    if (!chunk) {
        std::cerr << "Mix_LoadWAV error: " << Mix_GetError() << std::endl;
        return nullptr;
    }

    soundTable[file] = chunk;
    return chunk;
}

void Resources::ClearSounds() {
    for (auto& pair : soundTable) {
        if (pair.second) {
            Mix_FreeChunk(pair.second);
        }
    }
    soundTable.clear();
}

void Resources::ClearAll() {
    ClearImages();
    ClearMusics();
    ClearSounds();
    ClearFonts();
}

SDL_Color Resources::GetColor(Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    return SDL_Color{r, g, b, a};
}


TTF_Font* Resources::GetFont(const std::string& file, int ptsize) {
    std::string key = file + std::to_string(ptsize);
    auto it = fontTable.find(key);
    if (it != fontTable.end()) {
        return it->second;
    }

    TTF_Font* font = TTF_OpenFont(file.c_str(), ptsize);
    if (!font) {
        std::cerr << "Erro ao carregar fonte: " << file << " - " << TTF_GetError() << std::endl;
        return nullptr;
    }
    fontTable[key] = font;
    return font;
}

void Resources::ClearFonts() {
    for (auto& pair : fontTable) {
        TTF_CloseFont(pair.second);
    }
    fontTable.clear();
}
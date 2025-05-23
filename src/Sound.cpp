#include "Sound.h"
#include <iostream>
//#include "Resources.h"

Sound::Sound() : chunk(nullptr) {}

Sound::Sound(const char* file) : Sound() {
    Open(file);
}


void Sound::Play(int times) {
    if (chunk != nullptr) {
        channel = Mix_PlayChannel(-1, chunk, times-1);
        if (channel == -1) {
            std::cerr << "Erro ao tocar musica: " << Mix_GetError() << std::endl;
        }
    }
}

void Sound::Stop() {
    if (chunk != nullptr) {
        Mix_HaltChannel(channel);
    }
}

void Sound::Open(const char* file) {
    chunk = Mix_LoadWAV(file);
    if (chunk == nullptr) {
        std::cerr << "Erro ao carregar o som: " << Mix_GetError() << std::endl;
    }
    //chunk = Resources::GetSound(file);
}

bool Sound::IsOpen() const {
    return chunk != nullptr;
}

Sound::~Sound() {
    if (chunk != nullptr) {
        Mix_HaltChannel(channel);
        Mix_FreeChunk(chunk);
    }
}
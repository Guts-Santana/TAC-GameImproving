#include "Music.h"
#include <iostream>

using namespace std;

Music::Music(){
    music = nullptr;
}

Music::Music(const char* file){
    Open(file);
}

void Music::Play(int time){
    Mix_PlayMusic(music, time);
}

void Music::Stop(int time){
    Mix_FadeOutMusic(time);
}

void Music::Open(const char* file){
    music = Mix_LoadMUS(file);
    if (music == nullptr){
        cerr << "LoadMUS Error"  << '\n';
    }
}

bool Music::IsOpen(){
    if (music != nullptr){
        return true;
    }
    return false;
}

Music::~Music(){
    Mix_FreeMusic(music);
}
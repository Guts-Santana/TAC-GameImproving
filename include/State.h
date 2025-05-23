#ifndef STATE_H
#define STATE_H

#define INCLUDE_SDL
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER

#include "SDL_include.h"

#include "Sprite.h"
#include "Music.h"
#include "GameObject.h"
#include "SpriteRenderer.h"
#include "Zombie.h"

#include <memory>

class State {
    private:
        Music music;
        bool quitRequested;
        std::vector<std::unique_ptr<GameObject>> objectArray;
    
    public:
        State();
        bool QuitRequested();
        void LoadAssets();
        void Update(float);
        void Render();

        ~State();
        void AddObject(GameObject*);
        void EspecialZombie();
};

#endif
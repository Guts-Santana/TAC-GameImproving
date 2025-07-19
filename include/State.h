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
        bool started;
        std::vector<std::shared_ptr<GameObject>> objectArray;
    
    public:
        State();
        bool QuitRequested();
        void LoadAssets();
        void Update(float);
        void Render();

        ~State();
        void EspecialZombie(int, int);

        void Start();
        std::weak_ptr<GameObject> AddObject(GameObject* go);
        std::weak_ptr<GameObject> GetObjectPrt(GameObject* go);

        bool IsColliding(Rect&, Rect&);
};

#endif
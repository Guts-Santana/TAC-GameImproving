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
#include "TileMap.h"

#include <memory>

class State {

    protected:
        bool StartArray;
        bool popRequested;
        bool started;
        bool quitRequested;
        std::vector<std::shared_ptr<GameObject>> objectArray;
    
    public:
        State();
        bool QuitRequested(){return quitRequested;}
        void virtual Update(float);
        void virtual Render();
        int virtual GetTileAt(int x, int y, int z = 0);

        virtual ~State();
        void virtual EspecialZombie(int, int);

        void virtual Start();
        std::weak_ptr<GameObject> virtual AddObject(GameObject* go);
        std::weak_ptr<GameObject> virtual GetObjectPrt(GameObject* go);

        bool virtual LoadAssets();
        void virtual Pause();
        void virtual Resume();
        bool PopRequest(){return popRequested;};

        bool virtual IsColliding(Rect&, Rect&);
        Vec2 virtual SpawnPosition(){};
        TileMap* tilemap;
};

#endif
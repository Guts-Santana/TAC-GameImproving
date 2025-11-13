#ifndef STAGESTATE_H
#define STAGESTATE_H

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
#include "State.h"
#include "Tombstone.h"
#include "cstdlib"

#include <memory>

class StageState: public State {
    private:
        Music music;
 
    public:
        StageState(const char* character);
        void Update(float);
        void Render();
        int GetTileAt(int x, int y, int z = 0);

        ~StageState();
        void EspecialZombie(int, int);
        void Tombstones(int, int);

        void Start();
        std::weak_ptr<GameObject> AddObject(GameObject* go);
        std::weak_ptr<GameObject> GetObjectPrt(GameObject* go);

        bool LoadAssets();
        void Pause();
        void Resume();
        bool PopRequest();


        bool IsColliding(Rect&, Rect&);
        Vec2 SpawnPosition();
        void SpawnTombstones(int quantity);
        void SpawnChests(int quantity);
};

#endif
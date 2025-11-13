#include "State.h"
#include "Text.h"

#ifndef TITLESTATE_H
#define TITLESTATE_H

 class TitleState: public State
 {
 public:
   Text* textSprite;

    TitleState();
    ~TitleState();
    bool LoadAssets();
    void Update(float dt);
    void Render();
    Vec2 SpawnPosition(){};

    void Start();
    void Pause();
    void Resume();
 };
 








#endif
#include "State.h"

#ifndef TITLESTATE_H
#define TITLESTATE_H

 class TitleState: public State
 {
 public:
    TitleState();
    ~TitleState();
    bool LoadAssets();
    void Update(float dt);
    void Render();

    void Start();
    void Pause();
    void Resume();
 };
 








#endif
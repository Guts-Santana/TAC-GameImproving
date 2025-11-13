#include "State.h"

#ifndef NEXTLEVEL_H
#define NEXTLEVEL_H

 class NextLevel: public State
 {
   private:
   Timer timer;
 public:
   static int level;
   NextLevel();
   ~NextLevel();
   bool LoadAssets();
   void Update(float dt);
   void Render();
   Vec2 SpawnPosition(){};

   void Start();
   void Pause();
   void Resume();
 };
 








#endif
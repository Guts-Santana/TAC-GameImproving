#ifndef CAMERA_H
#define CAMERA_H

#include "GameObject.h"

class Camera{
    private:
        static GameObject* focus;
    public:
        static Vec2 pos;
        static Vec2 speed;
        
        static void Follow(GameObject*);
        static void Unfollow();
        static void Update(float);
    };



#endif
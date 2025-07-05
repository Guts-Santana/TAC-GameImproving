#ifndef PLAYER_CONTROLLER
#define PLAYER_CONTROLLER

#include "Component.h"

class PlayerController : public Component{
        
    public:
        PlayerController();
        ~PlayerController();
        void Start();
        void Update(float dt);
        void Render();
        bool Is(const char* type) const;

};



















#endif
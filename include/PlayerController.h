#ifndef PLAYER_CONTROLLER
#define PLAYER_CONTROLLER

#include "Character.h"
#include "Component.h"

class PlayerController : public Component{
        
    public:
        PlayerController(GameObject& associated);
        ~PlayerController();
        void Start() override;
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;

};



















#endif
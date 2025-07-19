#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "Component.h" 
#include "Timer.h" 
#include "Vec2.h"


class AIController: public Component {
    private:
        GameObject* npc;
        enum AIState { MOVING, RESTING};
        AIState state;
        Timer restTimer;

    public:
        static int npcCounter;
        AIController(GameObject& associated);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
};





















#endif
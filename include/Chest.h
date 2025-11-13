#ifndef CHEST_H
#define CHEST_H

#include "Component.h"
#include "Sound.h"
#include "Timer.h"
#include "Vec2.h"
#include "Character.h"



class Chest : public Component {
    private:
        static int chestCount;
        int type;
        Timer cooldown;
        const float cooldownDuration = 3.0f;
        bool open;
        static bool spawned;
    public:
        Chest(GameObject& associated, int type);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void NotifyCollision(GameObject& other);
        static int GetQuantity();
        int Type();
        GameObject& GetAssociated() {return associated;}
        static bool Spawned(){return spawned;}
        static void Reset(){spawned=false;}
        static void SetSpawned(){spawned=true;}
};




#endif
#ifndef TOMBSTONE_H
#define TOMBSTONE_H

#include "Component.h"
#include "Sound.h"
#include "Timer.h"
#include "Vec2.h"



class Tombstone : public Component {
    private:
        int hitpoints;
        Sound* zombieSound;
        Sound* damageSound;
        Timer hitTimer;
        Timer deathTimer;
        bool hit;
        int damage;

    public:
        Tombstone(GameObject& associated, int hp, int damage);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void Damage(int damage);
        int GetLife();
        void NotifyCollision(GameObject& other);
        int InflictsDamage();
        static int GetQuantity();
        GameObject& GetAssociated() {return associated;}
};


#endif
#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Component.h"
#include "Sound.h"
#include "Timer.h"



class Zombie : public Component {
    private:
        int hitpoints;
        Sound* zombieSound;
        Sound* damageSound;
        Timer hitTimer;
        Timer deathTimer;
        bool hit;
        int damage;
        static int zombieCount;

    public:
        Zombie(GameObject& associated, int hp, int damage=20);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void Damage(int damage);
        int GetLife();
        void NotifyCollision(GameObject& other);
        int InflictsDamage();
        static int GetQuantity();

};


#endif
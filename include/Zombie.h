#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Component.h"
#include "Sound.h"
#include "Timer.h"
#include "Vec2.h"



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
        Vec2 knockback;
        Timer knockbackTimer;
        const float knockbackDuration = 0.2f;
        const float knockbackForce = 10.0f;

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
        GameObject& GetAssociated() {return associated;}
        void ApplyKnockback(Vec2 source);
        void Move(float dt, float speed);

};


#endif
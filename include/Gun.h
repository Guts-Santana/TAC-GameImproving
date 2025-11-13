#ifndef GUN_H
#define GUN_H

#include "Component.h"
#include "Sound.h"
#include "Timer.h"
#include "Vec2.h"
#include "GameObject.h"
#include "Animator.h"
#include "Character.h"
#include "Game.h"
#include <memory>
#include "Bullet.h"
#include "Camera.h"

class Gun : public Component {
    public:
        Gun(GameObject& associated, std::weak_ptr<GameObject> character, int damage);
        Gun(GameObject& associated);
        ~Gun(){};

        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void Shoot(Vec2 target);
        float angle;
        void SetDamage(float multiplier);


    private:
        Sound* shotSound;
        Sound* reloadSound;
        int cooldown;
        Timer cdTimer;
        std::weak_ptr<GameObject> character;
        int Damage;
        
};

#endif
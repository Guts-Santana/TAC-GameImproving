#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Component.h"
#include "Sound.h"


class Zombie : public Component {
    private:
        int hitpoints;
        Sound* zombieSound;

    public:
        Zombie(GameObject& associated, int hp);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void Damage(int damage);
};


#endif
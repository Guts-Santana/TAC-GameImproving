#ifndef CHARACTER_H
#define CHARACTER_H

#include "SDL_include.h"
#include "Component.h"
#include "GameObject.h"
#include "Vec2.h"
#include "Timer.h"
#include "Gun.h"
#include <memory>
#include <queue>


class Character : public Component {
    public:
        class Command {
            public:
                enum CommandType{
                    MOVE,
                    SHOOT
                };
                CommandType type;
                Vec2 pos;

                Command(CommandType type, float x, float y){
                    this->type = type;
                    pos = Vec2(x, y);
                }
        };

    private:
        std::queue<Command> taskQueue;
        Vec2 speed;
        int hp;
        Timer deathTimer;
        float linearSpeed;
        Sound* hitSound;
        Sound* deathSound;
        float cooldown;
        Timer cdTimer;
        int damage;
        int maxHealth;
        float resistence;

        Vec2 knockback;
        Timer knockbackTimer;
        const float knockbackDuration = 0.2f;
        const float knockbackForce = 10.0f;
        
        bool nextMap;

    public:
        Character(GameObject& associated, const char* sprite, int hp, float speed, int damage);
        ~Character();

        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void Start() override;
        void Issue(Command task);
        void GunAngle(Vec2 target);
        static Character* player;
        std::weak_ptr<GameObject> gun;
    
        void NotifyCollision(GameObject& other)override;

        int GetLife();
        void Damage(int damage);
        static Vec2 GetPlayer();
        void ApplyKnockback(Vec2 source);
        
        bool GetNextMap();
        void SetNextMap();
        void Move(float dt);

        void SetSpeed(float multiplier);
        void SetLife(float multiplier);
        void SetDamage(float multiplier);
        void SetResistence(float multiplier);

        int GetUserDamage(){return damage;}
        int GetUserSpeed(){return (int)linearSpeed;}
        int GetUserResistence(){return (int)(100*resistence);}

};



















#endif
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

    public:
        Character(GameObject& associated, const char* sprite, int hp);
        ~Character();

        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        void Start() override;
        void Issue(Command task);
        void GunAngle(Vec2 target);
        static Character* player;
        std::weak_ptr<GameObject> gun;
    
};



















#endif
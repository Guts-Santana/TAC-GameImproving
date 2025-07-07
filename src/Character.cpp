#include "Character.h"
#include "SpriteRenderer.h"
#include "Animation.h"
#include "Animator.h"
#include "Gun.h"
#include "InputManager.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"
#include <SDL2/SDL.h>


Character* Character::player = nullptr;
Character::Character(GameObject& associated, const char* sprite, int hp)
    : Component(associated), speed(0, 0), hp(hp) {
    if (player==nullptr)
        player=this;

    linearSpeed = 200.0f; // Velocidade linear do personagem
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking_left", Animation(0,5, 0.2,SDL_FLIP_HORIZONTAL));
    anim->AddAnimation("walking_right", Animation(0,5, 0.2));
    anim->AddAnimation("dead", Animation(10,11,0.2));
    anim->AddAnimation("idle", Animation(6,9,0.2));

    anim->SetAnimation("idle");
    associated.AddComponent(anim);

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Player.png", 3, 4);
    associated.AddComponent(spriteRenderer);
}

Character::~Character() {
    if (player == this) 
        player = nullptr;
}

void Character::Start(){
    GameObject* gunObject = new GameObject();
    gunObject->box = Rect(0, 0, 64, 32);
    Gun* gunSprite = new Gun(*gunObject, Game::GetInstance().GetState().GetObjectPrt(&associated));
    gunObject->AddComponent(gunSprite);
    Game::GetInstance().GetState().AddObject(gunObject);
    gun = Game::GetInstance().GetState().GetObjectPrt(gunObject);

}

void Character::Update(float dt) {
        
    if (hp <= 0) {
        deathTimer.Update(dt);
        if (deathTimer.Get() > 1.0f) {
            associated.RequestDelete();
        }
        return;
    }

    Animator* anim = static_cast<Animator*>(associated.GetComponent("Animator"));

    if (taskQueue.empty()) {
        speed = Vec2(0, 0);
    } else {
        Command task = taskQueue.front();
        taskQueue.pop();
        if (task.type == Command::MOVE) {
            speed = task.pos;
            speed.Normalize();
            speed = speed * linearSpeed;
            
        } else if (task.type == Command::SHOOT) {
            Vec2 target = task.pos;
            if (auto gunObj = gun.lock()) {
                Gun* gunComponent = static_cast<Gun*>(gunObj->GetComponent("Gun"));
                if (gunComponent) {
                    gunComponent->Shoot(target);


                }
            }
        }
    }

    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;

    
    if (anim) {
        if (speed.Magnitude() > 0.1f) {
            if (speed.x < 0)
                anim->SetAnimation("walking_left");
            else
                anim->SetAnimation("walking_right");

        } else {
            anim->SetAnimation("idle");
        }
    }
}

void Character::Render() {
}

bool Character::Is(const char* type) const {
    return (strcmp(type, "Character") == 0);
};

void Character::Issue(Command task) {
    if (task.type == Command::MOVE || task.type == Command::SHOOT) {
        taskQueue.push(task);
    }
}

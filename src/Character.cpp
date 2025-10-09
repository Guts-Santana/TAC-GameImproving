#include "Character.h"
#include "SpriteRenderer.h"
#include "Animation.h"
#include "Animator.h"
#include "Gun.h"
#include "InputManager.h"
#include "Game.h"
#include "State.h"
#include "Camera.h"
#include "Collider.h"
#include "AIController.h"
#include "TileMap.h"
#include <SDL2/SDL.h>


Character* Character::player = nullptr;
Character::Character(GameObject& associated, const char* sprite, int hp, float speed)
    : Component(associated), speed(0, 0), hp(hp), nextMap(false) {
    if (player==nullptr)
        player=this;
    cooldown = 0;
    linearSpeed = speed; // Velocidade linear do personagem
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking_left", Animation(0,5, 0.2,SDL_FLIP_HORIZONTAL));
    anim->AddAnimation("walking_right", Animation(0,5, 0.2));
    anim->AddAnimation("dead", Animation(10,11,0.2));
    anim->AddAnimation("idle", Animation(6,9,0.2));

    anim->SetAnimation("idle");
    associated.AddComponent(anim);

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, sprite, 3, 4);
    associated.AddComponent(spriteRenderer);


    hitSound = new Sound("Resources/audio/Hit1.wav");
    deathSound = new Sound("Resources/audio/Dead.wav");
    

}

Character::~Character() {
    if (player == this) 
        player = nullptr;
}

void Character::Start(){

    Collider* collider = new Collider(associated);
    associated.AddComponent(collider);
    GameObject* gunObject = new GameObject();
    gunObject->box = Rect(0, 0, 64, 32);

    Gun* gunSprite = new Gun(*gunObject, Game::GetInstance().GetState().GetObjectPrt(&associated));
    gunObject->AddComponent(gunSprite);
    Game::GetInstance().GetState().AddObject(gunObject);
    
    gun = Game::GetInstance().GetState().GetObjectPrt(gunObject);

}

void Character::Update(float dt) {
    Animator* anim = static_cast<Animator*>(associated.GetComponent("Animator"));
    Character* character_ptr = static_cast<Character*>(associated.GetComponent("Character"));

    if (cooldown > 0) {
        cdTimer.Update(dt);
        if (cdTimer.Get() >= cooldown){
            cooldown = 0;
        }
    }

    if (hp <= 0) {
        if (character_ptr==Character::player) {
            Camera::Unfollow();
            anim->SetAnimation("dead");
        }
        deathTimer.Update(dt);
        if (deathTimer.Get() > 5.0f) {
            if (character_ptr == Character::player) {
                character_ptr->Start();
                Camera::Follow(&associated);
                anim->SetAnimation("idle");
                hp = 100;
                cooldown = 2;
                cdTimer.Restart();
            }
            else {
                AIController::npcCounter--;
                associated.RequestDelete();
            }
            
        }
        return;
    }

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
    

    TileMap* tileMap = Game::GetInstance().GetState().tilemap;
    int tileX = (int)((associated.box.x + speed.x * dt) / (tileMap->GetTileSetWidth()*2)); //+ associated.box.w/2
    int tileY = (int)((associated.box.y + speed.y * dt ) / (tileMap->GetTileSetHeight()*2)); //+ associated.box.h
    int tile = tileMap->At(tileX, tileY);
    std::cout << tile << '\n';
    if (tile != 0 && tile != 1 && tile != 2 && tile != 3 && tile != 5 && tile != 6 && tile != 7 && tile != 8)
    {
        associated.box.x += speed.x * dt;
        associated.box.y += speed.y * dt;

        if (knockbackTimer.Get() < knockbackDuration) {
            knockbackTimer.Update(dt);
            associated.box.x += knockback.x * dt;
            associated.box.y += knockback.y * dt;
        }
    }
    if (tile == 34){
        nextMap = true;
    }
    

    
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
        if (hp>0)
            taskQueue.push(task);
    }
}

void Character::NotifyCollision(GameObject& other){
    if (cooldown > 0) return;
    cooldown = 0.5f;
    cdTimer.Restart();

    if (other.GetComponent("Zombie") || other.GetComponent("Bullet")) {
        if (hp <= 0)
        {
            return;
        }
        Zombie* zombie_ptr = dynamic_cast<Zombie*>(other.GetComponent("Zombie"));
        Bullet* bullet_ptr = dynamic_cast<Bullet*>(other.GetComponent("Bullet"));
        Character* character_ptr = dynamic_cast<Character*>(associated.GetComponent("Character"));
        if(zombie_ptr != nullptr && character_ptr == Character::player) {
            Damage(zombie_ptr->InflictsDamage());
            ApplyKnockback(zombie_ptr->GetAssociated().box.Center());
            hitSound->Play();
        }
        else if (zombie_ptr != nullptr && character_ptr != Character::player) {
        }
        else{
            if (bullet_ptr->targetsPlayer){
                if (character_ptr != nullptr && character_ptr == Character::player){
                    Damage(bullet_ptr->InflictsDamage());
                    ApplyKnockback(bullet_ptr->GetAssociated().box.Center());

                    hitSound->Play();
                }
            }
            else if (bullet_ptr->targetsPlayer == false && character_ptr != Character::player){
                Damage(bullet_ptr->InflictsDamage());
                ApplyKnockback(bullet_ptr->GetAssociated().box.Center());
                hitSound->Play();
            }
        }
        if (hp <= 0) {
            Animator* anim = static_cast<Animator*>(associated.GetComponent("Animator"));
            if (character_ptr == Character::player) {
                Camera::Unfollow();
            }

            if (auto gunObj = gun.lock()) {
                gunObj->RequestDelete();
            }
            Collider* collider = static_cast<Collider*>(associated.GetComponent("Collider"));
            if (collider) {
                associated.RemoveComponent(collider);
            }
            if (anim) {
                anim->SetAnimation("dead");
                deathSound->Play();

            }
            deathTimer.Restart();
        }
    }
}

int Character::GetLife(){
    return hp;
}

void Character::Damage(int damage){
    hp-=damage;
}

Vec2 Character::GetPlayer(){
    return player->associated.box.Center();
}

void Character::ApplyKnockback(Vec2 source) {
    Vec2 dir = associated.box.Center() - source; // direção contrária do ataque
    dir.Normalize();
    knockback = dir * knockbackForce;
    knockbackTimer.Restart();
}

bool Character::GetNextMap(){
    return nextMap;
}

void Character::SetNextMap(){
    nextMap = false;
}
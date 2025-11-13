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
#include "Skeleton.h"
#include "Tombstone.h"
#include "Chest.h"
#include <SDL2/SDL.h>


Character* Character::player = nullptr;
Character::Character(GameObject& associated, const char* sprite, int hp, float speed, int damage)
    : Component(associated), speed(0, 0), hp(hp), nextMap(false), damage(damage) {
    if (player==nullptr)
        player=this;
    cooldown = 0;
    resistence = 0;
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
    
    maxHealth = hp;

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

    Gun* gunSprite = new Gun(*gunObject, Game::GetInstance().GetState().GetObjectPrt(&associated), damage);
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
                hp = maxHealth;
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

    Move(dt);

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
    float newX = associated.box.x + speed.x * dt;
    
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

    if (other.GetComponent("Zombie") || other.GetComponent("Bullet") || other.GetComponent("Skeleton") || other.GetComponent("Tombstone")) {
        if (hp <= 0)
        {
            return;
        }
        Zombie* zombie_ptr = dynamic_cast<Zombie*>(other.GetComponent("Zombie"));
        Bullet* bullet_ptr = dynamic_cast<Bullet*>(other.GetComponent("Bullet"));
        Skeleton* skeleton_ptr = dynamic_cast<Skeleton*>(other.GetComponent("Skeleton"));
        Tombstone* tombstone_ptr = dynamic_cast<Tombstone*>(other.GetComponent("Tombstone"));
        
        Character* character_ptr = dynamic_cast<Character*>(associated.GetComponent("Character"));
        if((zombie_ptr != nullptr || skeleton_ptr != nullptr || tombstone_ptr != nullptr) && character_ptr == Character::player) {
            if (zombie_ptr)
            {
                Damage(zombie_ptr->InflictsDamage());
                ApplyKnockback(zombie_ptr->GetAssociated().box.Center());
            }
            else if (skeleton_ptr)
            {
                Damage(skeleton_ptr->InflictsDamage());
                ApplyKnockback(skeleton_ptr->GetAssociated().box.Center());
            }
            else if (tombstone_ptr)
            {
                Damage(tombstone_ptr->InflictsDamage());
            }
            
            hitSound->Play();
        }
        else if ((zombie_ptr != nullptr || skeleton_ptr != nullptr) && character_ptr != Character::player) {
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
    else if (other.GetComponent("Chest"))
    {
        Chest* chest_ptr = dynamic_cast<Chest*>(other.GetComponent("Chest"));
        int type = chest_ptr->Type();
        
        switch (type)
        {
        case 1:
            SetLife(1.15);
            break;
        case 2:
            SetDamage(1.15);
            break;        
        case 3:
        SetSpeed(1.15);
            break;        
        case 4:
            SetResistence(0.10);
            break;
        default:
            SetLife(1.15);
            break;
        }
    }
    
}

int Character::GetLife(){
    return hp;
}

void Character::Damage(int damage){
    hp-=(int)((float)damage*(1-resistence));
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
    if (nextMap)
        hp = maxHealth;
    return nextMap;
}

void Character::SetNextMap(){
    nextMap = false;
}

void Character::Move(float dt){
    TileMap* tileMap = Game::GetInstance().GetState().tilemap;
    if(!tileMap) return;

    // --- Movimento normal ---
    float moveX = speed.x * dt;
    float moveY = speed.y * dt;
    // Horizontal
    float newX = associated.box.x + moveX;
    int leftTile = (int)((newX) / (tileMap->GetTileSetWidth()*2));
    int rightTile = (int)((newX + associated.box.w) / (tileMap->GetTileSetWidth()*2));
    int yTile = (int)associated.box.y/ (tileMap->GetTileSetHeight()*2);

    if (tileMap->At(leftTile, yTile) == 34)
    {
        Character::player->nextMap = true;
    }
    

    bool canMoveX = true;
    if(tileMap->At(leftTile, yTile) <= 7 ||  tileMap->At(leftTile, yTile) >= 35 || 
    tileMap->At(rightTile, yTile) <= 7 || tileMap->At(leftTile, yTile) >= 35){
        canMoveX = false;
    } 
    if(canMoveX) associated.box.x = newX;

    // Vertical
    float newY = associated.box.y + moveY;
    int topTile   = (int)(newY / (tileMap->GetTileSetHeight()*2));
    int bottomTile = (int)(newY + associated.box.h) / (tileMap->GetTileSetHeight()*2);

    bool canMoveY = true;
    if(tileMap->At(leftTile, topTile) <= 7 || tileMap->At(leftTile, bottomTile) <= 7){
        canMoveY = false;
    }
    if(canMoveY) associated.box.y = newY;

    // --- Knockback ---
    if(knockbackTimer.Get() < knockbackDuration){
        knockbackTimer.Update(dt);
        float kbX = knockback.x * dt;
        float kbY = knockback.y * dt;

        // Horizontal knockback
        newX = associated.box.x + kbX;
        leftTile  = newX / (tileMap->GetTileSetWidth()*2);
        rightTile = (newX + associated.box.w) / (tileMap->GetTileSetWidth()*2);

        canMoveX = true;
        if(tileMap->At(leftTile, yTile) < 7 || tileMap->At(rightTile, yTile) < 7){
            canMoveX = false;
        }

        if(canMoveX) associated.box.x = newX;

        // Vertical knockback
        newY = associated.box.y + kbY;
        topTile = newY / (tileMap->GetTileSetHeight()*2);
        bottomTile = (newY + associated.box.h) / (tileMap->GetTileSetHeight()*2);

        canMoveY = true;
        if(tileMap->At(leftTile, topTile) < 7 || tileMap->At(leftTile, bottomTile) < 7){
            canMoveY = false;
        }
        if(canMoveY) associated.box.y = newY;
    }

}

void Character::SetSpeed(float multiplier){
    linearSpeed = linearSpeed * multiplier;
}
void Character::SetLife(float multiplier){
    hp+=  maxHealth * (multiplier-1);
    maxHealth = maxHealth * multiplier;
    
}
void Character::SetDamage(float multiplier){
    damage = damage * multiplier;
}

void Character::SetResistence(float multiplier){
    
    if (resistence>=0.5) return;
    resistence = resistence + multiplier;
}
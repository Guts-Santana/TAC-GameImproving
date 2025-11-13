#include "Zombie.h"
#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Animator.h"
#include "InputManager.h"
#include "Camera.h"
#include "Collider.h"
#include "Bullet.h"
#include "Character.h"

int Zombie::zombieCount = 0;
Zombie::Zombie(GameObject& associated, int hp, int damage, float speed): Component(associated), hitpoints(hp), hit(false), damage(damage), speed(speed) {
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking_left", Animation(0,3, 0.2, SDL_FLIP_HORIZONTAL));
    anim->AddAnimation("walking_right", Animation(0,3, 0.2));
    anim->AddAnimation("dead", Animation(5,5,0));
    anim->AddAnimation("hit", Animation(4,4,0));

    anim->SetAnimation("walking_left");
    associated.AddComponent(anim);

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);
    zombieSound = new Sound("Resources/audio/Dead.wav");
    damageSound = new Sound("Resources/audio/Hit0.wav");

    Collider* collider = new Collider(associated);
    associated.AddComponent(collider);
    zombieCount++;
}

void Zombie::Damage(int damage){
    if (hitpoints <= 0) return;
    hitpoints -= damage;

    Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));
    if (hitpoints <= 0) {
        zombieSound->Play();
        anim->SetAnimation("dead");
    }
    else{
        damageSound->Play();
        hit = true;
        hitTimer.Restart();
        anim->SetAnimation("hit");
    }  
}

void Zombie::Update(float dt)  {

    if (hitpoints<=0)
    {
        deathTimer.Update(dt);
        if (deathTimer.Get() >= 5.0f)
        {
            associated.RequestDelete();
            zombieCount--;
        }
        
    }

    hitTimer.Update(dt);
    Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));
    if (hit && hitpoints > 0 && (hitTimer.Get() >=0.5f))
    {
        anim->SetAnimation("walking_left");
        hit = false;

    }

     if (Character::player != nullptr && hitpoints > 0 && Character::player->GetLife() > 0) {
        Move(dt);
            Vec2 playerPos = Character::GetPlayer();
        Vec2 zombiePos = associated.box.Center();

        Vec2 direction = (playerPos - zombiePos).Normalize();
        float angle = direction.Angle();
        if (angle > M_PI/2 || angle < -M_PI/2)
            anim->SetAnimation("walking_left");
        else
            anim->SetAnimation("walking_right");   
    }
}

void Zombie::Render() {
}

bool Zombie::Is(const char* type) const {
    return (strcmp(type, "Zombie") == 0);
}


void Zombie::NotifyCollision(GameObject& other){
    if (other.GetComponent("Bullet")) {
        Bullet* bullet_ptr = static_cast<Bullet*>(other.GetComponent("Bullet"));
        Damage(bullet_ptr->InflictsDamage());
        ApplyKnockback(bullet_ptr->GetAssociated().box.Center());

        if (hitpoints <= 0) {
            Animator* anim = static_cast<Animator*>(associated.GetComponent("Animator"));
            Collider* collider = static_cast<Collider*>(associated.GetComponent("Collider"));
            if (collider)
                associated.RemoveComponent(collider);
            if (anim) {
                anim->SetAnimation("dead");
            }
        }
    }
}

int Zombie::GetLife(){
    return hitpoints;
}

int Zombie::InflictsDamage(){
    return damage;
}

int Zombie::GetQuantity(){
    return zombieCount;
}


void Zombie::ApplyKnockback(Vec2 source) {
    Vec2 dir = associated.box.Center() - source; // direção contrária do ataque
    dir.Normalize();
    knockback = dir * knockbackForce;
    knockbackTimer.Restart();
}


void Zombie::Move(float dt){
    TileMap* tileMap = Game::GetInstance().GetState().tilemap;
    if(!tileMap) return;

    // --- Movimento normal ---
    Vec2 playerPos = Character::GetPlayer();
    Vec2 zombiePos = associated.box.Center();

    Vec2 direction = (playerPos - zombiePos).Normalize();
    Vec2 velocity = direction * speed * dt;

    float moveX = velocity.x;
    float moveY = velocity.y;
    // Horizontal
    float newX = associated.box.x + moveX;
    int leftTile = (int)((newX) / (tileMap->GetTileSetWidth()*2));
    int rightTile = (int)((newX + associated.box.w) / (tileMap->GetTileSetWidth()*2));
    int yTile = (int)associated.box.y/ (tileMap->GetTileSetHeight()*2);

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
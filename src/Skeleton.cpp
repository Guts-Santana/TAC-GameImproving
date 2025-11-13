#include "Skeleton.h"
#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Animator.h"
#include "InputManager.h"
#include "Camera.h"
#include "Collider.h"
#include "Bullet.h"
#include "Character.h"

int Skeleton::skeletonCount = 0;
Skeleton::Skeleton(GameObject& associated, int hp, int damage, float speed, int type, bool knockbackActive): Component(associated), 
hitpoints(hp), hit(false), damage(damage), 
speed(speed), knockbackActive(knockbackActive) {
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking_left", Animation(0,5, 0.2, SDL_FLIP_HORIZONTAL));
    anim->AddAnimation("walking_right", Animation(0,5, 0.2));
    anim->AddAnimation("dead", Animation(7,7,0));
    anim->AddAnimation("hit", Animation(6,6,0));

    anim->SetAnimation("walking_left");
    associated.AddComponent(anim);

    const char* typeStr;
    switch (type)
    {
    case 1:
        typeStr = "Resources/img/Skeleton.png";
        break;
    
    case 2:
        typeStr = "Resources/img/SpecialSkeleton.png";
        break;
    case 3: 
        typeStr = "Resources/img/SpecialZombie.png";
        break;
    default:
        typeStr = "Resources/img/Skeleton.png";
        break;
    }
    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, typeStr, 3, 3);
    associated.AddComponent(spriteRenderer);
    zombieSound = new Sound("Resources/audio/Dead.wav");
    damageSound = new Sound("Resources/audio/Hit0.wav");

    Collider* collider = new Collider(associated);
    associated.AddComponent(collider);
    skeletonCount++;
}

void Skeleton::Damage(int damage){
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

void Skeleton::Update(float dt)  {

    if (hitpoints<=0)
    {
        deathTimer.Update(dt);
        if (deathTimer.Get() >= 5.0f)
        {
            associated.RequestDelete();
            skeletonCount--;
        }
        
    }

    hitTimer.Update(dt);
    Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));
    if (hit && hitpoints > 0 && (hitTimer.Get() >=2.0f))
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

void Skeleton::Render() {
}

bool Skeleton::Is(const char* type) const {
    return (strcmp(type, "Skeleton") == 0);
}


void Skeleton::NotifyCollision(GameObject& other){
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

int Skeleton::GetLife(){
    return hitpoints;
}

int Skeleton::InflictsDamage(){
    return damage;
}

int Skeleton::GetQuantity(){
    return skeletonCount;
}


void Skeleton::ApplyKnockback(Vec2 source) {
    if (!knockbackActive) return;
    Vec2 dir = associated.box.Center() - source; // direção contrária do ataque
    dir.Normalize();
    knockback = dir * knockbackForce;
    knockbackTimer.Restart();
}


void Skeleton::Move(float dt){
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
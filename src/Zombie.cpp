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
Zombie::Zombie(GameObject& associated, int hp, int damage): Component(associated), hitpoints(hp), hit(false), damage(damage){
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
        Vec2 playerPos = Character::GetPlayer();
        Vec2 zombiePos = associated.box.Center();

        Vec2 direction = (playerPos - zombiePos).Normalize();
        float speed = 700.0f;
        Vec2 velocity = direction * speed * dt;
        TileMap* tileMap = Game::GetInstance().GetState().tilemap;
        int tileX = (int)((associated.box.x + velocity.x * dt ) / (tileMap->GetTileSetWidth()*2));
        int tileY = (int)((associated.box.y + velocity.y * dt) / (tileMap->GetTileSetHeight()*2));
        int tile = tileMap->At(tileX, tileY);
        if (tile != 0 && tile != 1 && tile != 2 && tile != 3 && tile != 5 && tile != 6 && tile != 7 && tile != 8)
        {
            associated.box.x += velocity.x * dt;
            associated.box.y += velocity.y * dt;
            
            if (knockbackTimer.Get() < knockbackDuration) {
                knockbackTimer.Update(dt);
                associated.box.x += knockback.x * dt;
                associated.box.y += knockback.y * dt;
            }
        }   
        
        // Opcional: ajustar rotação para "olhar" para o player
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
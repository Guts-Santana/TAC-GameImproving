#include "Tombstone.h"
#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Animator.h"
#include "InputManager.h"
#include "Camera.h"
#include "Collider.h"
#include "Bullet.h"
#include "Character.h"

Tombstone::Tombstone(GameObject& associated, int hp, int damage): Component(associated), hitpoints(hp), hit(false), damage(damage) {
    Animator* anim = new Animator(associated);
    anim->AddAnimation("idle", Animation(0,1, 0.2));
    anim->AddAnimation("dead", Animation(3,3,0));
    anim->AddAnimation("hit", Animation(2,2,0));

    anim->SetAnimation("idle");
    associated.AddComponent(anim);

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Tombstone.png", 3, 2);
    associated.AddComponent(spriteRenderer);
    zombieSound = new Sound("Resources/audio/Dead.wav");
    damageSound = new Sound("Resources/audio/Hit0.wav");

    Collider* collider = new Collider(associated);
    associated.AddComponent(collider);
}

void Tombstone::Damage(int damage){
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

void Tombstone::Update(float dt)  {

    if (hitpoints<=0)
    {
        deathTimer.Update(dt);
        if (deathTimer.Get() >= 5.0f)
        {
            associated.RequestDelete();
        }
        
    }

    hitTimer.Update(dt);
    Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));
    if (hit && hitpoints > 0 && (hitTimer.Get() >=0.5f))
    {
        anim->SetAnimation("idle");
        hit = false;

    }

}

void Tombstone::Render() {
}

bool Tombstone::Is(const char* type) const {
    return (strcmp(type, "Tombstone") == 0);
}


void Tombstone::NotifyCollision(GameObject& other){
    if (other.GetComponent("Bullet")) {
        Bullet* bullet_ptr = static_cast<Bullet*>(other.GetComponent("Bullet"));
        Damage(bullet_ptr->InflictsDamage());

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

int Tombstone::GetLife(){
    return hitpoints;
}

int Tombstone::InflictsDamage(){
    return damage;
}


#include "Bullet.h"
#include "Animator.h"
#include <cmath>
#include "Collider.h"
#include "Character.h"

Bullet::Bullet(GameObject& associated, float angle, float speed, int damage, float maxDistance, bool targetsPlayer)
    : Component(associated), targetsPlayer(targetsPlayer){

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Bullet.png", 1, 1);
    spriteRenderer->SetAngle(angle+M_PI/2);
    associated.AddComponent(spriteRenderer);
    this->speed = Vec2(cos(angle) * speed, sin(angle) * speed);
    this->distanceLeft = maxDistance;
    this->damage = damage;

    Animator* anim = new Animator(associated);
    anim->AddAnimation("idle", Animation(0,0, 0));
    anim->SetAnimation("idle");
    associated.AddComponent(anim);
    Collider* collider = new Collider(associated);
    associated.AddComponent(collider);
}


void Bullet::Update(float dt) {
    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;
    distanceLeft -= speed.Magnitude() * dt;

    if (distanceLeft <= 0) {
        associated.RequestDelete();
    }
}

void Bullet::Render() {
}

bool Bullet::Is(const char* type) const {
    return (strcmp(type, "Bullet") == 0);
}

int Bullet::InflictsDamage() {
    return damage;
}

void Bullet::NotifyCollision(GameObject& other){
    if (other.GetComponent("Zombie") || other.GetComponent("Character") || other.GetComponent("Skeleton")) {
        Character* character_ptr = dynamic_cast<Character*>(other.GetComponent("Character"));
        if (character_ptr != nullptr){
            if(character_ptr == Character::player && targetsPlayer) {
                associated.RequestDelete();
            } else if (character_ptr != Character::player && !targetsPlayer) {
                associated.RequestDelete();
            }
        } 
        if (!character_ptr)
            associated.RequestDelete();
        else if (targetsPlayer)
        {
            if (character_ptr == Character::player) {
                associated.RequestDelete();
            }
            
        }
        
        
    }
}
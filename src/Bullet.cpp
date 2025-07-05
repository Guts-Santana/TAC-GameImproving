#include "Bullet.h"
#include "Animator.h"
#include "math.h"

Bullet::Bullet(GameObject& associated, float angle, float speed, int damage, float maxDistance)
    : Component(associated){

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

int Bullet::GetDamage() {
    return damage;
}
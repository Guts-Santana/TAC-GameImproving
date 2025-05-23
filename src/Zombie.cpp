#include "Zombie.h"
#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Animator.h"

Zombie::Zombie(GameObject& associated, int hp): Component(associated), hitpoints(hp){
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking", Animation(0,3, 10));
    anim->AddAnimation("dead", Animation(5,5,0));

    anim->SetAnimation("walking");
    associated.AddComponent(anim);

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);
    zombieSound = new Sound("Resources/audio/Dead.wav");
}

void Zombie::Damage(int damage){
    if (hitpoints <= 0) return;
    hitpoints -= damage;
    if (hitpoints <= 0) {
        zombieSound->Play();
        Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));
        anim->SetAnimation("dead");
    }   
}

void Zombie::Update(float dt)  {
    Damage(1);
}

void Zombie::Render() {
};
bool Zombie::Is(const char* type) const {
    return (strcmp(type, "Zombie") == 0);
};
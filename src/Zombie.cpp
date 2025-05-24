#include "Zombie.h"
#include "SpriteRenderer.h"
#include "GameObject.h"
#include "Animator.h"
#include "InputManager.h"
#include "Camera.h"

Zombie::Zombie(GameObject& associated, int hp): Component(associated), hitpoints(hp), hit(false){
    Animator* anim = new Animator(associated);
    anim->AddAnimation("walking", Animation(0,3, 0.1));
    anim->AddAnimation("dead", Animation(5,5,0));
    anim->AddAnimation("hit", Animation(4,4,0));

    anim->SetAnimation("walking");
    associated.AddComponent(anim);

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Enemy.png", 3, 2);
    associated.AddComponent(spriteRenderer);
    zombieSound = new Sound("Resources/audio/Dead.wav");
    damageSound = new Sound("Resources/audio/Hit0.wav");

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
        }
        
    }

    hitTimer.Update(dt);

    if (hit && hitpoints > 0 && (hitTimer.Get() >=0.5f))
    {
        Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));
        anim->SetAnimation("walking");
        hit = false;

    }
    
    
    InputManager& input = InputManager::GetInstance();
    int mouseX = input.GetMouseX() + (int)Camera::pos.x;
    int mouseY = input.GetMouseY() + (int)Camera::pos.y;
    if(input.MousePress(LEFT_MOUSE_BUTTON)){
        if (associated.box.Contains(Vec2(mouseX,mouseY))) {
            Damage(40);
        }
    }
}

void Zombie::Render() {
};
bool Zombie::Is(const char* type) const {
    return (strcmp(type, "Zombie") == 0);
};
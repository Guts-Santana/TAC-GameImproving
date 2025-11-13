#include "Chest.h"
#include "Collider.h"
#include "GameObject.h"
#include "Animator.h"

int Chest::chestCount=0;
bool Chest::spawned=false;
Chest::Chest(GameObject& associated, int type): Component(associated), type(type){
    open = false;
    cooldown.Restart();
    std::cerr << "tipo " << type;
    Animator* anim = new Animator(associated);
    anim->AddAnimation("life", Animation(0, 0, 0));
    anim->AddAnimation("damage", Animation(16, 16, 0));
    anim->AddAnimation("speed", Animation(4, 4, 0));
    anim->AddAnimation("resistence", Animation(32, 32, 0));
    anim->AddAnimation("life_open", Animation(2, 2, 0));
    anim->AddAnimation("damage_open", Animation(18, 18, 0));
    anim->AddAnimation("speed_open", Animation(6, 6, 0));
    anim->AddAnimation("resistence_open", Animation(34, 34, 0));

    
    associated.AddComponent(anim);

    const char* typeStr;
    switch (type)
    {
    case 1:
        typeStr = "life";
        break;
    case 2:
        typeStr = "damage";
        break;
    case 3: 
        typeStr = "speed";
        break;
    case 4:
        typeStr = "resistence";
        break;
    default:
        typeStr = "life";
        break;
    }
std::cerr << typeStr << '\n';
    anim->SetAnimation(typeStr);
    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Chest.png", 8, 5);
    associated.AddComponent(spriteRenderer);
    Collider* collider = new Collider(associated);
    associated.AddComponent(collider);
    chestCount++;

}

void Chest::Update(float dt)  {
    if (open)
    {
        cooldown.Update(dt);
        if (cooldown.Get() >= cooldownDuration){
            associated.RequestDelete();
            chestCount--;
        }
    }
    
}

void Chest::Render() {
}

bool Chest::Is(const char* type) const {
    return (strcmp(type, "Chest") == 0);
}

void Chest::NotifyCollision(GameObject& other){
    if (other.GetComponent("Character")) {
        std::cerr << "chegou";
        Character* character_ptr = dynamic_cast<Character*>(other.GetComponent("Character"));
        if (character_ptr == Character::player){
            
            open = true;
            const char* typeStr;
            switch (type)
            {
            case 1:
                typeStr = "life_open";
                break;
            case 2:
                typeStr = "damage_open";
                break;
            case 3: 
                typeStr = "speed_open";
                break;
            case 4:
                typeStr = "resistence_open";
                break;
            default:
                typeStr = "life_open";
                break;
            }
            Animator* anim = static_cast<Animator*>(associated.GetComponent("Animator"));
            Collider* collider = static_cast<Collider*>(associated.GetComponent("Collider"));
            if (collider)
                associated.RemoveComponent(collider);
            if (anim) {
                anim->SetAnimation(typeStr);
            }
        }
    }
}

int Chest::GetQuantity(){
    return chestCount;
}

int Chest::Type(){
    return type;
}

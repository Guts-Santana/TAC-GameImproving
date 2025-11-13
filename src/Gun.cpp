#include "Gun.h"

#include <iostream>

Gun::Gun(GameObject& associated, std::weak_ptr<GameObject> character, int damage):
Component(associated), character(character){
    Animator* anim = new Animator(associated);
    anim->AddAnimation("reloading_invertido", Animation(1,5, 0.2,SDL_FLIP_VERTICAL));
    anim->AddAnimation("idle_invertido", Animation(5,5,0,SDL_FLIP_VERTICAL));
    anim->AddAnimation("reloading", Animation(1,5, 0.2));
    anim->AddAnimation("idle_normal", Animation(5,5,0));

    anim->SetAnimation("idle_normal");
    associated.AddComponent(anim);
    cooldown = 0;

    SpriteRenderer* spriteRenderer = new SpriteRenderer(associated, "Resources/img/Gun.png", 3, 2);
    associated.AddComponent(spriteRenderer);

    shotSound = new Sound("Resources/audio/Range.wav");
    reloadSound = new Sound("Resources/audio/PumpAction.mp3");

    Damage=damage;
}

void Gun::Update(float dt) {
    
    Animator* anim = dynamic_cast<Animator*>(associated.GetComponent("Animator"));

    if (cooldown > 0) {
        cdTimer.Update(dt);
        if (cdTimer.Get() >= cooldown){
            cooldown = 0;
        }
        else{
            if (angle > M_PI/2 || angle < -M_PI/2)
                anim->SetAnimation("reloading_invertido");
            else
                anim->SetAnimation("reloading");
        }
    }
    if(cooldown==0){
        if (angle > M_PI/2 || angle < -M_PI/2)
            anim->SetAnimation("idle_invertido");
        else
            anim->SetAnimation("idle_normal");
    }

    if (auto characterPtr = character.lock()) {
        associated.box.x = characterPtr->box.x+24;
        associated.box.y = characterPtr->box.Center().y;
    }

    Character* character_ptr = static_cast<Character*>(character.lock()->GetComponent("Character"));
    if (!character_ptr){
        associated.RequestDelete();
    }
    SpriteRenderer* spriteRenderer = dynamic_cast<SpriteRenderer*>(associated.GetComponent("SpriteRenderer"));
    spriteRenderer->SetAngle(angle);
}

void Gun::Render() {
}

bool Gun::Is(const char* type) const {
    return (strcmp(type, "Gun") == 0);
}

void Gun::Shoot(Vec2 target) {
    if (cooldown > 0) return;

    cooldown = 1;//a ser definido
    cdTimer.Restart();
    shotSound->Play();
    //std::cout << "target " << target.x+Camera::pos.x-associated.box.x << " " << target.y+Camera::pos.y-associated.box.y << std::endl;
    Vec2 direction = target;
    //direction.Normalize();
    
    GameObject* bulletObj = new GameObject();
    bulletObj->box = Rect(associated.box.x, associated.box.y, 20, 36);
    if (character.lock()->GetComponent("Character") == Character::player) {
        Bullet* bullet = new Bullet(*bulletObj, direction.Angle(), 300, Damage, 1000, false);
        bulletObj->AddComponent(bullet);

    } else {
        Bullet* bullet = new Bullet(*bulletObj, direction.Angle(), 300, Damage, 1000, true);
        bulletObj->AddComponent(bullet);

    }
    Game::GetInstance().GetState().AddObject(bulletObj);
}

void Gun::SetDamage(float multiplier){
    Damage = (int) ((float)Damage * multiplier);
}
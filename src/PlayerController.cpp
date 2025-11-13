#include "PlayerController.h"
#include "InputManager.h"

PlayerController::PlayerController(GameObject& associated): Component(associated){}
PlayerController::~PlayerController(){}
void PlayerController::Start(){}
void PlayerController::Update(float dt){

    ;
    InputManager& input = InputManager::GetInstance();
    float offset = 1.0f;
    Vec2 center = Vec2(0,0);
    if (input.IsKeyDown(SDLK_w) || input.IsKeyDown(SDLK_UP)) {
        center.y -= offset;

    }
    if (input.IsKeyDown(SDLK_s) || input.IsKeyDown(SDLK_DOWN)) {
        center.y += offset;
    }
    if (input.IsKeyDown(SDLK_a) || input.IsKeyDown(SDLK_LEFT)) {
        center.x -= offset;

    }
    if (input.IsKeyDown(SDLK_d) || input.IsKeyDown(SDLK_RIGHT)) {
        center.x += offset;
    }

    if (center.Magnitude() > 0)
        Character::player->Issue(Character::Command(Character::Command::MOVE,center.x,center.y));

    Vec2 target = Vec2(input.GetMouseX()+Camera::pos.x, input.GetMouseY()+Camera::pos.y);
    target= target - associated.box.Center();
    if (input.MousePress(LEFT_MOUSE_BUTTON)) {
        Character::player->Issue(Character::Command(Character::Command::SHOOT,target.x, target.y));
    }
    if (auto gunObj = Character::player->gun.lock()) {
        Gun* gunComponent = static_cast<Gun*>(gunObj->GetComponent("Gun"));
        gunComponent->angle=target.Angle();
    }
}

void PlayerController::Render(){}
bool PlayerController::Is(const char* type) const{
    return (strcmp(type, "PlayerController") == 0);
}
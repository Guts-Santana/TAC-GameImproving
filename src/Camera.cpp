#include "Camera.h"
#include "Game.h"
#include "InputManager.h"
#include "State.h"


Vec2 Camera::pos;
Vec2 Camera::speed;
GameObject* Camera::focus = nullptr;

void Camera::Follow(GameObject* newfocus){
    focus = newfocus;
}

void Camera::Unfollow(){
    focus = nullptr;
}

void Camera::Update(float dt){
    if (focus) {
        int screenWidth, screenHeight;
        SDL_GetWindowSize(Game::GetInstance().GetWindow(), &screenWidth, &screenHeight);
        pos.x = focus->box.x + focus->box.w/2 - screenWidth/2;
        pos.y = focus->box.y + focus->box.h/2 - screenHeight/2;
        speed = {0, 0};
    } else {
        InputManager& input = InputManager::GetInstance();
        speed = {0, 0};
        float camSpeed = 300.0f; // pixels por segundo

        if (input.IsKeyDown(SDLK_a) || input.IsKeyDown(SDLK_LEFT))  speed.x -= camSpeed;
        if (input.IsKeyDown(SDLK_d) || input.IsKeyDown(SDLK_RIGHT)) speed.x += camSpeed;
        if (input.IsKeyDown(SDLK_w) || input.IsKeyDown(SDLK_UP))    speed.y -= camSpeed;
        if (input.IsKeyDown(SDLK_s) || input.IsKeyDown(SDLK_DOWN))  speed.y += camSpeed;

        pos = pos + speed * dt;
    }
}
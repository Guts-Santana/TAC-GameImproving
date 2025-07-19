#include "AIController.h"
#include "GameObject.h"
#include "Character.h"


int AIController::npcCounter = 0;
AIController::AIController(GameObject& associated) : Component(associated), state(RESTING), restTimer(Timer()) {
    npc = &associated;
}

void AIController::Update(float dt) {

    restTimer.Update(dt);


    Character* character = dynamic_cast<Character*>(npc->GetComponent("Character"));
  
    if (state == MOVING) {
        Vec2 currentPos = npc->box.Center();
        Vec2 direction = (Character::GetPlayer() - currentPos).Normalize();
        character->Issue(Character::Command(Character::Command::MOVE, direction.x, direction.y));

        if (currentPos.Distance(Character::GetPlayer()) <= 350.0f) {
    std::cerr << "AIController Update called" << std::endl;

            character->Issue(Character::Command(Character::Command::SHOOT, direction.x, direction.y));
            state = RESTING;
            restTimer.Restart();
        }
    } else if (state == RESTING) {
        if (restTimer.Get() > 4.0f) {
            state = MOVING;
        }
    }

}

void AIController::Render() {
}

bool AIController::Is(const char* type) const {
    return (strcmp(type, "AIController") == 0);
}   
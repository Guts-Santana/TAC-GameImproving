#include "TitleState.h"
#include "InputManager.h"
#include "StageState.h"
#include "Game.h"

TitleState::TitleState(){
    GameObject* titleObject = new GameObject();
    SpriteRenderer* titleSprite = new SpriteRenderer(*titleObject, "Resources/img/Title.png");
    titleSprite->SetCameraFollower(true);
    titleObject->AddComponent(titleSprite);
    titleObject->box = Rect(0, 0, 1200, 900);
    AddObject(titleObject);
    
}
TitleState::~TitleState(){}

bool TitleState::LoadAssets(){}
void TitleState::Update(float dt){
    InputManager& input = InputManager::GetInstance();
    if (input.KeyPress(SDLK_ESCAPE) || input.QuitRequested()) {
        quitRequested = true;
    }
    else if (input.KeyPress(SDLK_SPACE)) {
        StageState* stageState = new StageState();
        Game::GetInstance().Push(stageState);
    }
}
void TitleState::Render(){
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Render();
    }
}
void TitleState::Start(){}
void TitleState::Pause(){}
void TitleState::Resume(){}
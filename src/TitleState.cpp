#include "TitleState.h"
#include "InputManager.h"
#include "StageState.h"
#include "Game.h"
#include "Text.h"
#include "Resources.h"
#include "Camera.h"

TitleState::TitleState(){
    GameObject* titleObject = new GameObject();
    SpriteRenderer* titleSprite = new SpriteRenderer(*titleObject, "Resources/img/Title.png");
    titleSprite->SetCameraFollower(true);
    titleObject->AddComponent(titleSprite);
    titleObject->box = Rect(0, 0, 1200, 900);
    AddObject(titleObject);

    GameObject* textObject = new GameObject();
    textObject->box = Rect(375, 500, 500, 50);


    textSprite = new Text(*textObject, "inicio", "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,255,255),
        "Press SPACE to continue");
    textObject->AddComponent(textSprite);

    AddObject(textObject);
    
}
TitleState::~TitleState(){}

bool TitleState::LoadAssets(){}
void TitleState::Update(float dt){
    InputManager& input = InputManager::GetInstance();

    if (input.KeyPress(SDLK_ESCAPE) || input.QuitRequested()) {
        quitRequested = true;
    }
    else if (input.KeyPress(SDLK_SPACE)) {
    
        StageState* stageState = new StageState("Resources/img/Player.png");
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
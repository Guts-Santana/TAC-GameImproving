#include "NextLevel.h"
#include "InputManager.h"
#include "StageState.h"
#include "Game.h"
#include "Text.h"
#include "Resources.h"
#include "Camera.h"

int NextLevel::level = 0;
NextLevel::NextLevel(){
    NextLevel::level++;
    GameObject* titleObject = new GameObject();
    SpriteRenderer* titleSprite = new SpriteRenderer(*titleObject, "Resources/img/Win.png");
    titleSprite->SetCameraFollower(true);
    titleObject->AddComponent(titleSprite);
    titleObject->box = Rect(0, 0, 1200, 900);
    AddObject(titleObject);

    GameObject* textObject = new GameObject();
    textObject->box = Rect(375, 425, 500, 50);

    Text* textSprite = new Text(*textObject, "next", "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,255,255),
        "Level " +  std::to_string(level) + " Complete");
    textObject->AddComponent(textSprite);

    AddObject(textObject);
    
}
NextLevel::~NextLevel(){}

bool NextLevel::LoadAssets(){}
void NextLevel::Update(float dt){
    if(timer.Get() >= 5.0f){
        popRequested = true;
    }
    else
        timer.Update(dt);
}
void NextLevel::Render(){
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Render();
    }
}
void NextLevel::Start(){}
void NextLevel::Pause(){}
void NextLevel::Resume(){}
#include "State.h"
#include <iostream>

State::State(): music("Resources/audio/BGM.wav"), quitRequested(false) {
    music.Play(-1);
}

void State::LoadAssets(){
    //BackGround
    GameObject* bgObject = new GameObject();
    bgObject->box = Rect(0, 0, 1200, 900);
    SpriteRenderer* bgSprite = new SpriteRenderer(*bgObject, "Resources/img/Background.png");
    bgObject->AddComponent(bgSprite);
    AddObject(bgObject);

    //Zombie
    GameObject* zombieObject = new GameObject();
    zombieObject->box = Rect(600, 450, 100, 100);
    Zombie* zombieSprite = new Zombie(*zombieObject, 150);
    zombieObject->AddComponent(zombieSprite);
    AddObject(zombieObject);

}

void State::Update(float dt){

    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Update(dt); // Chama o método Update de cada GameObject
    }

    // Remove objetos mortos
    for (size_t i = 0; i < objectArray.size(); ) {
        if (objectArray[i]->IsDead()) {
            delete &objectArray[i];
            objectArray.erase(objectArray.begin() + i);
        } 
        else
            i++;
        
    }
    if(SDL_QuitRequested())
        quitRequested = true;

}

void State::Render(){
    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Render();
    }
}

bool State::QuitRequested(){
    return quitRequested;
}

State::~State(){
    for(size_t i = 0; i < objectArray.size();i++){
        delete &objectArray[i];
    }
    objectArray.clear();
}

void State::AddObject(GameObject* go){
    objectArray.emplace_back(go);
}


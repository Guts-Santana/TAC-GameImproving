
#include "State.h"
#include "TileMap.h"
#include "TileSet.h"
#include "InputManager.h"
#include "Camera.h"
#include "Character.h"
#include "PlayerController.h"
#include "Collider.h"
#include "WaveSpawner.h"
#include "AIController.h"
#include <iostream>

State::State(): quitRequested(false), started(false), popRequested(false){

};

bool State::LoadAssets(){

}

void State::Update(float dt){
    Camera::Update(dt);
                std::cerr << "Aqui";

    InputManager& input = InputManager::GetInstance();
                std::cerr << "Aqui";

    if (Character::player->GetNextMap()){
        tilemap->ChangeMap("Resources/map/dungeon_aberta.txt");
    }

    if (Character::player->GetNextMap()){
        std::cout << "Olá, próxima fase";
    }
    
    if (input.KeyPress(SDLK_ESCAPE) || input.QuitRequested()) {
        quitRequested = true;
    }

    if (input.KeyPress(SDLK_SPACE)) {
        int mouseX = input.GetMouseX() + (int)Camera::pos.x;
        int mouseY = input.GetMouseY() + (int)Camera::pos.y;
        GameObject* zombieObject = new GameObject();
        zombieObject->box = Rect(mouseX, mouseY, 100, 100);
        Zombie* zombieSprite = new Zombie(*zombieObject, 100);
        zombieObject->AddComponent(zombieSprite);
        AddObject(zombieObject);
    }

    for (size_t i = 0; i < objectArray.size(); i++) {
        objectArray[i]->Update(dt); // Chama o método Update de cada GameObject
    }

    // Remove objetos mortos
    for (size_t i = 0; i < objectArray.size(); ) {
        if (objectArray[i]->IsDead()) {
            //delete objectArray[i];
            objectArray.erase(objectArray.begin() + i);
        } 
        else
            i++;
        
    }
    if(SDL_QuitRequested())
        quitRequested = true;


    for (size_t i = 0; i < objectArray.size(); ++i) {
    if (objectArray[i]->GetComponent("Collider") == nullptr)
        continue;

    for (size_t j = i + 1; j < objectArray.size(); ++j) {
        if (objectArray[j]->GetComponent("Collider") == nullptr) 
            continue;

        if (IsColliding(objectArray[i]->box, objectArray[j]->box)) {
            objectArray[j]->NotifyCollision(*objectArray[i]);
            objectArray[i]->NotifyCollision(*objectArray[j]);
        }
        
            
    
        }
    }
}

void State::Render(){
    std::vector<std::shared_ptr<GameObject>> ordered;
    std::vector<std::shared_ptr<GameObject>> unordered;

    for (const auto& obj : objectArray) {
        if (obj->GetComponent("Character") || obj->GetComponent("Zombie")
        || obj->GetComponent("Gun") || obj->GetComponent("Bullet")) {
            ordered.push_back(obj);
        } else {
            unordered.push_back(obj);
        }
    }
    std::sort(ordered.begin(), ordered.end(),
        [](const std::shared_ptr<GameObject>& a, const std::shared_ptr<GameObject>& b) {
            return (a->box.Center().y) < (b->box.Center().y);
        });

    for (size_t i = 0; i < unordered.size(); i++) {
        unordered[i]->Render();
    }

    for (size_t i = 0; i < ordered.size(); i++) {
        ordered[i]->Render();
    }

}

State::~State(){
    // for(size_t i = 0; i < objectArray.size();i++){
    //     delete &objectArray[i];
    // }
    objectArray.clear();
}

std::weak_ptr<GameObject> State::AddObject(GameObject* go){
    std::shared_ptr<GameObject> sharedPtr(go);
    objectArray.push_back(sharedPtr);
    if (started) {
        go->Start(); // Inicia o GameObject se o estado já tiver iniciado
    }
    return std::weak_ptr<GameObject>(sharedPtr);
}

void State::Start() {
    if (!started) {
        LoadAssets();
        for (size_t i = 0; i < objectArray.size(); i++) {
            objectArray[i]->Start();
        }
        started = true;
    }
}

std::weak_ptr<GameObject> State::GetObjectPrt(GameObject* go) {
    for (const auto& obj : objectArray) {
        if (obj.get() == go) {
            return std::weak_ptr<GameObject>(obj);
        }
    }
    std::cout << "GameObject not found in State" << std::endl;
    return std::weak_ptr<GameObject>();
}



void State::EspecialZombie(int x, int y) {

    GameObject* zombieObject = new GameObject();
    zombieObject->box = Rect(x, y, 300, 300);
    Zombie* zombieSprite = new Zombie(*zombieObject, 300);
    zombieObject->AddComponent(zombieSprite);
    AddObject(zombieObject);
}



bool State::IsColliding(Rect& boxA,Rect& boxB) {
    return boxA.x < boxB.x + boxB.w &&
           boxA.x + boxA.w > boxB.x &&
           boxA.y < boxB.y + boxB.h &&
           boxA.y + boxA.h > boxB.y;
}

int State::GetTileAt(int x, int y, int z){
    return tilemap->At(x, y, z);
}


void State::Pause(){
}

void State::Resume(){
}
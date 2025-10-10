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
#include "StageState.h"
#include "NextLevel.h"
#include "Text.h"
#include "Resources.h"
#include <iostream>

StageState::StageState(): music("Resources/audio/BGM.wav") {
    TileSet* tileSet = new TileSet(64, 64, "Resources/img/DTileset.png");

    //BackGround
    GameObject* bgObject = new GameObject();
    bgObject->box = Rect(0, 0, 1200, 900);
    SpriteRenderer* bgSprite = new SpriteRenderer(*bgObject, "Resources/img/Background.png");
    bgSprite->SetCameraFollower(true);
    bgObject->AddComponent(bgSprite);
    AddObject(bgObject);

    // Cria o GameObject do mapa
    GameObject* mapObject = new GameObject();
    mapObject->box = Rect(0, 0, 0, 0);

    // Adiciona o TileMap como componente
    TileMap* tileMap = new TileMap(*mapObject, "Resources/map/dungeon.txt", tileSet);
    mapObject->AddComponent(tileMap);
    tilemap = tileMap;

    // Adiciona o GameObject do mapa ao array de objetos
    AddObject(mapObject);
    music.Play(-1);

    GameObject* characterObject = new GameObject();
    characterObject->box = Rect(400, 400, 100, 100);
    Character* characterSprite = new Character(*characterObject, "Resources/img/Player.png", 100, 400);
    characterObject->AddComponent(characterSprite);
    PlayerController* playerControllerObj = new PlayerController(*characterObject);
    characterObject->AddComponent(playerControllerObj);
    AddObject(characterObject);
    Camera::Follow(characterObject);


    GameObject* waveObject = new GameObject();
    WaveSpawner* waveSpawner = new WaveSpawner(*waveObject);
    waveObject->AddComponent(waveSpawner);
    AddObject(waveObject);

    GameObject* textObject = new GameObject();
    textObject->box = Rect(10, 10, 150, 50);

    Text* textSprite = new Text(*textObject, "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,50,50),
        "Vida: " + std::to_string(Character::player->GetLife()));
    textObject->AddComponent(textSprite);

    AddObject(textObject);
}

bool StageState::LoadAssets(){

}

void StageState::Update(float dt){
    Camera::Update(dt);
    InputManager& input = InputManager::GetInstance();

    
    for (size_t i = 0; i < objectArray.size(); i++) {
        if(objectArray[i]->GetComponent("WaveSpawner")){
            WaveSpawner* waveSpawner = dynamic_cast<WaveSpawner*>(objectArray[i]->GetComponent("WaveSpawner"));
                //std::cout << waveSpawner->AllWavesCompleted() << Zombie::GetQuantity() << AIController::npcCounter<< '\n';
            if (waveSpawner->AllWavesCompleted() && Zombie::GetQuantity() == 0 && AIController::npcCounter==0){
                tilemap->ChangeMap("Resources/map/dungeon_aberta.txt");

            }      
        }
        if(objectArray[i]->GetComponent("Text")){
            Text* text = dynamic_cast<Text*>(objectArray[i]->GetComponent("Text"));
            text->SetText("Vida: " + std::to_string(Character::player->GetLife()));
        }
    }

    if (Character::player->GetNextMap()){
        std::cout << "Olá, próxima fase";
        for (size_t i = 0; i < objectArray.size(); i++) {
            if(objectArray[i]->GetComponent("WaveSpawner")){
                objectArray[i]->RequestDelete();
            }
        }
        tilemap->ChangeMap("Resources/map/dungeon.txt");
        Game::GetInstance().Push(new NextLevel());
        GameObject* waveObject = new GameObject();
        WaveSpawner* waveSpawner = new WaveSpawner(*waveObject);
        waveObject->AddComponent(waveSpawner);
        AddObject(waveObject);
        Character::player->SetNextMap();
    }
    
    if (input.KeyPress(SDLK_ESCAPE)) {
        popRequested = true;
    }
    if (input.QuitRequested()) {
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

void StageState::Render(){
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

StageState::~StageState(){
    // for(size_t i = 0; i < objectArray.size();i++){
    //     delete &objectArray[i];
    // }
    objectArray.clear();
}

std::weak_ptr<GameObject> StageState::AddObject(GameObject* go){
    std::shared_ptr<GameObject> sharedPtr(go);
    objectArray.push_back(sharedPtr);
    if (started) {
        go->Start(); // Inicia o GameObject se o estado já tiver iniciado
    }
    return std::weak_ptr<GameObject>(sharedPtr);
}

void StageState::Start() {

    if (!started) {
        LoadAssets();

        for (size_t i = 0; i < objectArray.size(); i++) {

            objectArray[i]->Start();
            
        }

        started = true;
    }
}

std::weak_ptr<GameObject> StageState::GetObjectPrt(GameObject* go) {
    for (const auto& obj : objectArray) {
        if (obj.get() == go) {
            return std::weak_ptr<GameObject>(obj);
        }
    }
    std::cout << "GameObject not found in State" << std::endl;
    return std::weak_ptr<GameObject>();
}



void StageState::EspecialZombie(int x, int y) {

    GameObject* zombieObject = new GameObject();
    zombieObject->box = Rect(x, y, 300, 300);
    Zombie* zombieSprite = new Zombie(*zombieObject, 300);
    zombieObject->AddComponent(zombieSprite);
    AddObject(zombieObject);
}



bool StageState::IsColliding(Rect& boxA,Rect& boxB) {
    return boxA.x < boxB.x + boxB.w &&
           boxA.x + boxA.w > boxB.x &&
           boxA.y < boxB.y + boxB.h &&
           boxA.y + boxA.h > boxB.y;
}

int StageState::GetTileAt(int x, int y, int z){
    return tilemap->At(x, y, z);
}


void StageState::Pause(){
}

void StageState::Resume(){
}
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
#include "Skeleton.h"
#include "Chest.h"
#include <iostream>

StageState::StageState(const char* character): music("Resources/audio/BGM.wav") {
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
    characterObject->box = Rect(600, 600, 100, 100);
    Character* characterSprite = new Character(*characterObject, character, 100, 400, 25);
    characterObject->AddComponent(characterSprite);
    PlayerController* playerControllerObj = new PlayerController(*characterObject);
    characterObject->AddComponent(playerControllerObj);
    AddObject(characterObject);
    Camera::Follow(characterObject);


    GameObject* waveObject = new GameObject();
    WaveSpawner* waveSpawner = new WaveSpawner(*waveObject);
    waveObject->AddComponent(waveSpawner);
    AddObject(waveObject);

    GameObject* textLifeObject = new GameObject();
    textLifeObject->box = Rect(10, 10, 150, 50);

    Text* textLifeSprite = new Text(*textLifeObject, "vida", "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,50,50),
        "Vida: " + std::to_string(Character::player->GetLife()));
    textLifeObject->AddComponent(textLifeSprite);
    AddObject(textLifeObject);

    GameObject* textDamageObject = new GameObject();
    textDamageObject->box = Rect(10, 50, 150, 50);

    Text* textDamageSprite = new Text(*textDamageObject, "dano", "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,255,255),
        "Dano: " + std::to_string(Character::player->GetUserDamage()));
    textDamageObject->AddComponent(textDamageSprite);
    AddObject(textDamageObject);

    GameObject* textSpeedObject = new GameObject();
    textSpeedObject->box = Rect(10, 90, 170, 50);

    Text* textSpeedSprite = new Text(*textSpeedObject, "Speed", "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,255,255),
        "Speed: " + std::to_string(Character::player->GetUserSpeed()));
    textSpeedObject->AddComponent(textSpeedSprite);
    AddObject(textSpeedObject);

    GameObject* textResistenceObject = new GameObject();
    textResistenceObject->box = Rect(10, 130, 250, 50);

    Text* textResistenceSprite = new Text(*textResistenceObject, "resistence", "Resources/font/neodgm.ttf", 32, Text::TextStyle::BLENDED, Resources::GetColor(255,255,255),
        "Resistence: " + std::to_string(Character::player->GetUserResistence()));
    textResistenceObject->AddComponent(textResistenceSprite);
    AddObject(textResistenceObject);

}

bool StageState::LoadAssets(){
    SpawnTombstones(1);
}

void StageState::Update(float dt){
    Camera::Update(dt);
    InputManager& input = InputManager::GetInstance();

    
    for (size_t i = 0; i < objectArray.size(); i++) {
        if(objectArray[i]->GetComponent("WaveSpawner")){
            WaveSpawner* waveSpawner = dynamic_cast<WaveSpawner*>(objectArray[i]->GetComponent("WaveSpawner"));
                //std::cout << waveSpawner->AllWavesCompleted() << Zombie::GetQuantity() << AIController::npcCounter<< '\n';
            if (waveSpawner->AllWavesCompleted() && Zombie::GetQuantity() == 0 && AIController::npcCounter==0 && Skeleton::GetQuantity()==0){
                if (!Chest::Spawned())
                {
                    Chest::SetSpawned();
                    SpawnChests(NextLevel::level);
                }
                
                if (Chest::GetQuantity() == 0)
                {
                    tilemap->ChangeMap("Resources/map/dungeon_aberta.txt");
                }
                
            }      
        }
        if(objectArray[i]->GetComponent("Text")){
            Text* text = dynamic_cast<Text*>(objectArray[i]->GetComponent("Text"));
            if(strcmp(text->id, "vida") == 0)
                text->SetText("Vida: " + std::to_string(Character::player->GetLife()));
            else if(strcmp(text->id, "dano") == 0)
                text->SetText("dano: " + std::to_string(Character::player->GetUserDamage()));
            else if(strcmp(text->id, "speed") == 0)
                text->SetText("Speed: " + std::to_string(Character::player->GetUserSpeed()));
            else if(strcmp(text->id, "resistence") == 0)
                text->SetText("Resistence: " + std::to_string(Character::player->GetUserResistence()));
        }
    }

    if (Character::player->GetNextMap()){
        Chest::Reset();
        SpawnTombstones(NextLevel::level);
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
    Skeleton* zombieSprite = new Skeleton(*zombieObject, 300, 40, 10, 3, false);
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


void StageState::Tombstones(int x, int y) {
    GameObject* tombstonesObject = new GameObject();
    tombstonesObject->box = Rect(x, y, 70, 70);
    Tombstone* tombstonesSprite = new Tombstone(*tombstonesObject, 10, 10);
    tombstonesObject->AddComponent(tombstonesSprite);
    AddObject(tombstonesObject);
}

Vec2 StageState::SpawnPosition(){
    float angle = ((float)rand() / RAND_MAX) * 2 * M_PI;
    float distance = ((float)(rand()%100)+400.0);

    Vec2 direction(std::cos(angle) * distance, std::sin(angle) * distance);
    Vec2 spawnPosition = Character::GetPlayer() + direction;
    TileMap* tileMap = Game::GetInstance().GetState().tilemap;
    int tileX = (int)(spawnPosition.x / (tileMap->GetTileSetWidth()*2)); //+ associated.box.w/2
    int tileY = (int)(spawnPosition.y / (tileMap->GetTileSetHeight()*2)); //+ associated.box.h
    while (tileMap->At(tileX, tileY) != 29)
    {
        angle = ((float)rand() / RAND_MAX) * 2 * M_PI;
        distance = ((float)(rand()%400));
        Vec2 direction(std::cos(angle) * distance, std::sin(angle) * distance);
        spawnPosition = Character::GetPlayer() + direction;
        tileX = (int)(spawnPosition.x / (tileMap->GetTileSetWidth()*4));
        tileY = (int)(spawnPosition.y / (tileMap->GetTileSetHeight()*4));
    }
    

    if (spawnPosition.x > 1200)
        spawnPosition.x -= 1200;
    else if (spawnPosition.x < 50)
        spawnPosition.x+=1000;
    if (spawnPosition.y > 1200)
        spawnPosition.y -= 1200;
    else if (spawnPosition.y < 50)
        spawnPosition.y+=1000;
    return spawnPosition;
}


void StageState::SpawnTombstones(int quantity){
    for (size_t i = 0; i < quantity; i++)
    {
        Vec2 spawn = SpawnPosition();
        for (size_t j = 0; j < 4; j++)
        {
            Tombstones(spawn.x + 70*j, spawn.y);
            std::cerr << "Tombstone spawned at: " << spawn.x + 30*j << ", " << spawn.y << std::endl;
        }
   }
}

void StageState::SpawnChests(int quantity){

    for (size_t i = 0; i < quantity; i++)
    {
        int type = rand()%4+1;
        Vec2 spawn = SpawnPosition();
        GameObject* chestObjects = new GameObject();
        chestObjects->box = Rect(spawn.x, spawn.y, 150, 150);
        Chest* chestsSprite = new Chest(*chestObjects, type);
        chestObjects->AddComponent(chestsSprite);
        AddObject(chestObjects);
    }
}
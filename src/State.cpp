#include "State.h"
#include "TileMap.h"
#include "TileSet.h"
#include "InputManager.h"
#include "Camera.h"
#include <iostream>

State::State(): music("Resources/audio/BGM.wav"), quitRequested(false) {
    TileSet* tileSet = new TileSet(64, 64, "Resources/img/Tileset.png");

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
    TileMap* tileMap = new TileMap(*mapObject, "Resources/map/map.txt", tileSet);
    mapObject->AddComponent(tileMap);

    // Adiciona o GameObject do mapa ao array de objetos
    AddObject(mapObject);
    music.Play(-1);
}

void State::LoadAssets(){

    EspecialZombie();

}

void State::Update(float dt){
    Camera::Update(dt);
    InputManager& input = InputManager::GetInstance();

    // Checa ESC ou evento de quit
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
    // for(size_t i = 0; i < objectArray.size();i++){
    //     delete &objectArray[i];
    // }
    objectArray.clear();
}

void State::AddObject(GameObject* go){
    objectArray.emplace_back(std::unique_ptr<GameObject>(go)); // Adiciona o objeto ao vetor de objetos
}


void State::EspecialZombie() {

    int linhas = 12;
    int colunas = 16;

    int zombieMap[linhas][colunas] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},    
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0},    
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},    
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, 
    };

    int width = 1200/colunas;
    int height = 900/linhas;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (zombieMap[i][j] == 1) {
                int x = j * width;
                int y = i * height;
                GameObject* zombieObject = new GameObject();
                zombieObject->box = Rect(x, y, 100, 100);
                Zombie* zombieSprite = new Zombie(*zombieObject, 100);
                zombieObject->AddComponent(zombieSprite);
                AddObject(zombieObject);
            }
        }
    }
}
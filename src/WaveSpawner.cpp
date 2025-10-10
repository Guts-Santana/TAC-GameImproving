#include "WaveSpawner.h"
#include "Vec2.h"
#include "Character.h"
#include "Game.h"
#include "AIController.h"
#include "NextLevel.h"

Wave::Wave(int zombies, int specialZombie, int npc, float cooldown): zombies(zombies), specialZombie(specialZombie), npc(npc), cooldown(cooldown){}

WaveSpawner::WaveSpawner(GameObject& associated): Component(associated),
zombieCounter(0), specialZombieCounter(0), npcCounter(0), zombieCooldownTimer(Timer()), currentWave(0){

    CreateWave();

}


void WaveSpawner::Update(float dt){

    zombieCooldownTimer.Update(dt);

    if(specialZombieCounter<waves[currentWave].specialZombie && zombieCooldownTimer.Get()>= waves[currentWave].cooldown){
        Vec2 spawn = SpawnPosition();
        Game::GetInstance().GetState().EspecialZombie(spawn.x, spawn.y);
        specialZombieCounter++;
        zombieCooldownTimer.Restart();
    }

    else if (zombieCounter<waves[currentWave].zombies && zombieCooldownTimer.Get() >= waves[currentWave].cooldown){

        Vec2 spawn = SpawnPosition();
        GameObject* zombieObject = new GameObject();
        zombieObject->box = Rect(spawn.x,spawn.y , 100, 100);
        Zombie* zombieSprite = new Zombie(*zombieObject, 100);
        zombieObject->AddComponent(zombieSprite);
        Game::GetInstance().GetState().AddObject(zombieObject);

        zombieCounter++;
        zombieCooldownTimer.Restart();
    }

    else if (npcCounter<waves[currentWave].npc && zombieCooldownTimer.Get() >= waves[currentWave].cooldown){

        Vec2 spawn = SpawnPosition();
        GameObject* npcObject = new GameObject();
        npcObject->box = Rect(spawn.x,spawn.y , 100, 100);
        Character* npc = new Character(*npcObject, "Resources/img/NPC.png", 100, 100);
        npcObject->AddComponent(npc);
        npcObject->AddComponent(new AIController(*npcObject));
        Game::GetInstance().GetState().AddObject(npcObject);
        npcCounter++;
        zombieCooldownTimer.Restart();
    }

    if (zombieCounter==waves[currentWave].zombies && specialZombieCounter==waves[currentWave].specialZombie && npcCounter==waves[currentWave].npc && Zombie::GetQuantity()==0){
        if (currentWave==(int)waves.size()-1){
            
        }
        else{
            zombieCounter = 0;
            specialZombieCounter = 0;
            npcCounter = 0;
            currentWave++;
            zombieCooldownTimer.Restart();
        }
    }


}


void WaveSpawner::Render() {}


bool WaveSpawner::Is(const char* type) const{
    return (strcmp(type, "WaveSpawner") == 0);
}

WaveSpawner::~WaveSpawner(){
}

void WaveSpawner::CreateWave() {
    int quantidade = NextLevel::level; //rand()%3;
    std::cerr << quantidade << std::endl;
    for (size_t i = 1; i <= 1+quantidade; i++)
    {
        //std::cout << "ERRO Aqui";

      int special = rand()%2;

        //std::cerr << special << std::endl;
        


        waves.emplace_back(3*i-(int)0.6*i*special,(int)(0.6*i), special, i);

    }
    
}

Vec2 WaveSpawner::SpawnPosition(){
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
    else if (spawnPosition.x < 0)
        spawnPosition.x+=1200;
    if (spawnPosition.y > 900)
        spawnPosition.y -= 900;
    else if (spawnPosition.y < 0)
        spawnPosition.y+=900;
    
    return spawnPosition;
}

bool WaveSpawner::AllWavesCompleted() const {
    if (currentWave >= (int)waves.size()-1 && npcCounter == waves[currentWave].npc && zombieCounter == waves[currentWave].zombies && specialZombieCounter == waves[currentWave].specialZombie) {
        return true;
    }
    return false;
}

void WaveSpawner::Start(){
}
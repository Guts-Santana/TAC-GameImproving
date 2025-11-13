#ifndef WAVESPAWNER_H
#define WAVESPAWNER_H

#include "Component.h"
#include "Zombie.h"
#include "Timer.h"
#include "Vec2.h"
#include <vector>

class Wave{
    public:
        Wave(int, int, int, int, float);
        int zombies;
        int specialZombie;
        int npc;
        int skeletons;
        float cooldown;
};

class WaveSpawner: public Component{
    private:
        int zombieCounter;
        int specialZombieCounter;
        int npcCounter;
        int skeletonCounter;
        std::vector<Wave> waves;
        Timer zombieCooldownTimer;
        int currentWave;

    public:
        WaveSpawner(GameObject& associated);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char* type) const override;
        ~WaveSpawner();
        void CreateWave();
        void Start();
        Vec2 SpawnPosition();
        bool AllWavesCompleted() const;
};





#endif
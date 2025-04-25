#ifndef ANIMATOR_H
#define ANIMATOR_H

#include "Component.h"
#include "GameObject.h"
#include "Animation.h"
#include "SpriteRenderer.h"
#include <iostream>
#include <unordered_map>
#include <string>

class Animator : public Component {

    private:
        std::unordered_map<const char*, Animation> animations;
        int frameStart;
        int frameEnd;
        float frameTime;
        int currentFrame;
        float timeElapsed;

    public:
        Animator(GameObject&);
        void Update(float) override;
        void Render() override;
        bool Is(const char*) const override;
        void SetAnimation(const char*);
        void AddAnimation(const char*, Animation);
        
};

#endif
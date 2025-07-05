#ifndef SPRITE_RENDERER_H
#define SPRITE_RENDERER_H

#include "Sprite.h"
#include "Component.h"

class SpriteRenderer: public Component{
    private:
        Sprite sprite;
        float angle;

    public:
        SpriteRenderer(GameObject&);
        SpriteRenderer(GameObject&, const char*, int = 1, int = 1);
        void Open(const char*);
        void SetFrameCount(int, int);
        void Update(float) override;
        void Render() override;
        bool Is(const char*) const override;
        //void SetFrame(int);

        void SetCameraFollower(bool);

        void SetScale(float, float);
        void SetFrame(int, SDL_RendererFlip=SDL_FLIP_NONE);
        void SetAngle(float);
        void SetFlip(SDL_RendererFlip);
};

#endif
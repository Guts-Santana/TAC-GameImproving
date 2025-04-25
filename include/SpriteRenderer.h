#ifndef SPRITE_RENDERER_H
#define SPRITE_RENDERER_H

#include "Sprite.h"
#include "Component.h"

class SpriteRenderer: public Component{
    private:
        Sprite sprite;

    public:
        SpriteRenderer(GameObject&);
        SpriteRenderer(GameObject&, const char*, int = 1, int = 1);
        void Open(const char*);
        void SetFrameCount(int, int);
        void Update(float dt) override;
        void Render() override;
        bool Is(const char*) const override;
        void SetFrame(int);

};

#endif
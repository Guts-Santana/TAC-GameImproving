#ifndef BULLET_H
#define BULLET_H

#include "Component.h"
#include "GameObject.h"
#include "SpriteRenderer.h"


class Bullet: public Component{
private:
    Vec2 speed;
    float distanceLeft;
    int damage;

public:
    Bullet(GameObject& associated,float angle, float speed, int damage, float maxDistance);
    ~Bullet(){}
    void Update(float dt) override;
    void Render() override;
    bool Is(const char* type) const override;
    int GetDamage();

};









#endif
#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "Rect.h"
#include "Component.h"

#include <vector>
#include <algorithm>

class GameObject {
    private:
        std::vector<Component*> components;
        bool isDead;
        bool started;

    public:
        Rect box;
        double angleDeg;
        GameObject();
        ~GameObject();

        void Update(float);
        void Render();
        bool IsDead() const;
        void RequestDelete();
        void AddComponent(Component*);
        void RemoveComponent(Component*);
        Component* GetComponent(const char*);

        void Start();
        void NotifyCollision(GameObject& other);

        

};
#endif
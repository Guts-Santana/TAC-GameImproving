#include "../include/GameObject.h"

GameObject::GameObject() : isDead(false) , started(false), angleDeg(0) {
    box = Rect(0, 0, 0, 0);
}

GameObject::~GameObject() {
    for (size_t i = 0; i < components.size(); i++) {
        delete components[i];
    }
}

void GameObject::Update(float dt) {
    for (size_t i = 0; i < components.size(); i++) {
        components[i]->Update(dt);
    }
}

void GameObject::Render() {
    for (size_t i = 0; i < components.size(); i++) {
        components[i]->Render();
    }
}

bool GameObject::IsDead() const {
    return isDead;
}

void GameObject::RequestDelete() {
    isDead = true;
}

void GameObject::AddComponent(Component* component) {

    components.push_back(component);
    if (started) {
        component->Start();
    }
}

void GameObject::RemoveComponent(Component* component) {
    components.erase(
        std::remove(components.begin(), components.end(), component),
        components.end()
    );
}

Component* GameObject::GetComponent(const char* type) {
    for (size_t i = 0;i < components.size(); i++) {
        if (components[i]->Is(type)) {
            return components[i];
        }
    }
    return nullptr; 
}

void GameObject::Start() {
    if (!started) {
        for (size_t i = 0; i < components.size(); i++) {
            components[i]->Start();
        }
        started = true;
    }
}

void GameObject::NotifyCollision(GameObject& other) {
    for (const auto& component : components) {
        component->NotifyCollision(other);
    }
}
#include "../include/GameObject.h"

GameObject::GameObject() : isDead(false) {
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
}

void GameObject::RemoveComponent(Component* component) {
    components.erase(
        std::remove(components.begin(), components.end(), component),
        components.end()
    );
}

Component* GameObject::GetComponent(const char* type) {
    for (size_t i = 0;i < components.size(); i++) {
        if (components[i]->Is(type)) { // Compare the type
            return components[i]; // Return the matching component
        }
    }
    return nullptr; // Return nullptr if no matching component is found
}
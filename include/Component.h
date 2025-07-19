#ifndef COMPONENT_H
#define COMPONENT_H

class GameObject;

class Component {

    protected:
        GameObject& associated;
    public:
        // Construtores
        Component(GameObject &associated);
        virtual ~Component() {};

        // Métodos virtuais
        virtual void Update(float) = 0;
        virtual void Render() = 0;
        virtual bool Is(const char*) const = 0;
        virtual void Start() {};
        virtual void NotifyCollision(GameObject& other){};
    
};

#endif
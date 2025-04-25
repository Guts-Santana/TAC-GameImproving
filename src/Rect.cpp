#include "Rect.h"
#include "Vec2.h"
#include <cmath>


Rect::Rect() : x(0), y(0), w(0), h(0) {}

Rect::Rect(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}


// Soma de Rect com Vec2
Rect Rect::operator+(const Vec2& vec) const {
    return Rect(x + vec.x, y + vec.y, w, h);
}

// Subtração de Rect com Vec2
Rect Rect::operator-(const Vec2& vec) const {
    return Rect(x - vec.x, y - vec.y, w, h);
}

// Obter coordenadas do centro
Vec2 Rect::Center() const {
    return Vec2(x + w / 2, y + h / 2);
}

// Distância entre o centro de dois Rects
float Rect::DistanceTo(const Rect& other) const {
    return Center().Distance(other.Center());
}

// Saber se um ponto está dentro do Rect
bool Rect::Contains(const Vec2& point) const {
    return (point.x >= x && point.x <= x + w && point.y >= y && point.y <= y + h);
}
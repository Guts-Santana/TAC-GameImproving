#include "Vec2.h"
#include <cmath>


Vec2::Vec2() : x(0), y(0) {}
Vec2::Vec2(float x, float y) : x(x), y(y) {}


Vec2 Vec2::operator+(const Vec2 &other) const {
    return Vec2(x + other.x, y + other.y);
}

// Subtração de vetores
Vec2 Vec2::operator-(const Vec2 &other) const {
    return Vec2(x - other.x, y - other.y);
}

// Multiplicação por escalar
Vec2 Vec2::operator*(float escalar) const {
    return Vec2(x * escalar, y * escalar);
}

// Magnitude do vetor
float Vec2::Magnitude() const {
    return std::sqrt(x * x + y * y);
}

// Vetor normalizado
Vec2 Vec2::Normalize() const {
    float magnitude = Magnitude();
    return (magnitude > 0) ? Vec2(x / magnitude, y / magnitude) : Vec2(0, 0);
}

// Distância entre dois pontos
float Vec2::Distance(const Vec2 &other) const {
    return (*this - other).Magnitude();
}

// Inclinação em relação ao eixo x
float Vec2::Angle() const {
    return std::atan2(y, x);
}

// Rotação em um determinado ângulo (em radianos)
Vec2 Vec2::Rotate(float angle) const {
    float cosTheta = std::cos(angle);
    float sinTheta = std::sin(angle);
    return Vec2(x * cosTheta - y * sinTheta, y * cosTheta + x * sinTheta);
}
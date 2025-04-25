#ifndef VEC2_H
#define VEC2_H

#include <cmath>

class Vec2 {
public:
    float x, y;

    // Construtores
    Vec2();
    Vec2(float x, float y);

    Vec2 operator+(const Vec2&) const;
    Vec2 operator-(const Vec2&) const;
    Vec2 operator*(float) const;

    float Magnitude() const;
    Vec2 Normalize() const;
    float Distance(const Vec2&) const;
    float Angle() const;
    Vec2 Rotate(float angle) const;
};

#endif
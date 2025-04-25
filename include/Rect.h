#ifndef RECT_H
#define RECT_H

#include "Vec2.h"

class Rect {
public:
    float x, y, w, h;

    // Construtores
    Rect();
    Rect(float x, float y, float w, float h);

    Rect operator+(const Vec2& vec) const;
    Rect operator-(const Vec2& vec) const;
    Vec2 Center() const;
    float DistanceTo(const Rect& other) const;
    bool Contains(const Vec2& point) const;
};

#endif
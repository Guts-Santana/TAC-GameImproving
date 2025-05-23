#ifndef RECT_H
#define RECT_H

#include "Vec2.h"

class Rect {
public:
    float x, y, w, h;

    // Construtores
    Rect();
    Rect(float, float, float, float);

    Rect operator+(const Vec2&) const;
    Rect operator-(const Vec2&) const;
    Vec2 Center() const;
    float DistanceTo(const Rect&) const;
    bool Contains(const Vec2&) const;
};

#endif
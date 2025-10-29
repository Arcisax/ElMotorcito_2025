#pragma once
#include <cmath>

struct Vector
{
    float x, y;

    Vector(float x = 0.0f, float y = 0.0f) : x(x), y(y) {}

    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;

    Vector desplaçament(const Vector& v) const;

    float magnitud() const;
    float magnitud2() const;

    Vector perpendicular() const;

    Vector normalitzat() const;
    void normalitza();

    float dot(const Vector& v) const;
};

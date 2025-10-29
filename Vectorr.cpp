#include "Vectorr.h"

Vector Vector::operator+(const Vector& v) const {
    return { x + v.x, y + v.y };
}

Vector Vector::operator-(const Vector& v) const {
    return { x - v.x, y - v.y };
}

Vector Vector::desplaçament(const Vector& v) const
{
    return Vector{ v.x - x, v.y - y };
}

float Vector::magnitud() const {
    return std::sqrt(x * x + y * y);
}

float Vector::magnitud2() const {
    return x * x + y * y;
}

float Vector::dot(const Vector& v) const {
    return x * v.x + y * v.y;
}

Vector Vector::perpendicular() const {
    return { -y, x };
}

Vector Vector::normalitzat() const {
    float mag = magnitud();
    if (mag == 0) return { 0, 0 };
    return { x / mag, y / mag };
}

void Vector::normalitza() {
    float mag = magnitud();
    if (mag != 0) {
        x /= mag;
        y /= mag;
    }
}

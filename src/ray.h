#ifndef RAY_H
#define RAY_H

#include "vec3.h"

class Ray {
public:
    Point3 origin;
    Vec3 direction;

    Ray() : origin(), direction() {}
    Ray(const Point3& origin, const Vec3& direction) : origin(origin), direction(direction) {}

    // Point at parameter t along the ray
    Point3 at(float t) const {
        return origin + direction * t;
    }
};

#endif // RAY_H
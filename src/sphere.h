#ifndef SPHERE_H
#define SPHERE_H

#include "vec3.h"
#include "ray.h"
#include "hit_record.h"

class Material; // Forward declaration

class Sphere {
public:
    Point3 center;
    float radius;
    Material* material;

    Sphere() : center(), radius(0), material(nullptr) {}
    Sphere(const Point3& center, float radius, Material* material)
        : center(center), radius(radius), material(material) {}

    // Ray-sphere intersection
    // Ray: P = O + tD
    // Sphere: |P - C|^2 = r^2
    // |O + tD - C|^2 = r^2
    // t^2(D·D) + 2tD·(O-C) + (O-C)·(O-C) - r^2 = 0
    bool hit(const Ray& r, float tMin, float tMax, HitRecord& rec) const {
        Vec3 oc = r.origin - center;
        float a = dot(r.direction, r.direction);
        float halfB = dot(oc, r.direction);
        float c = dot(oc, oc) - radius * radius;
        float discriminant = halfB * halfB - a * c;

        if (discriminant < 0) return false;

        float sqrtD = std::sqrt(discriminant);
        float root = (-halfB - sqrtD) / a;

        if (root < tMin || root > tMax) {
            root = (-halfB + sqrtD) / a;
            if (root < tMin || root > tMax) return false;
        }

        rec.t = root;
        rec.point = r.at(root);
        Vec3 outwardNormal = (rec.point - center) / radius;
        rec.setFaceNormal(r, outwardNormal);
        rec.material = material;

        return true;
    }
};

#endif // SPHERE_H
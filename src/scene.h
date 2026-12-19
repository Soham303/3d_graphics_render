#ifndef SCENE_H
#define SCENE_H

#include "sphere.h"
#include "hit_record.h"
#include <vector>
#include <memory>

class Scene {
public:
    std::vector<std::unique_ptr<Sphere>> spheres;
    Vec3 backgroundColor = Vec3(0.7f, 0.6f, 1.0f); // Sky blue

    Scene() = default;

    void addSphere(std::unique_ptr<Sphere> sphere) {
        spheres.push_back(std::move(sphere));
    }

    // Check if ray hits any object in scene
    bool hit(const Ray& r, float tMin, float tMax, HitRecord& rec) const {
        HitRecord tempRec;
        bool hitAnything = false;
        float closestSoFar = tMax;

        for (const auto& sphere : spheres) {
            if (sphere->hit(r, tMin, closestSoFar, tempRec)) {
                hitAnything = true;
                closestSoFar = tempRec.t;
                rec = tempRec;
            }
        }
        return hitAnything;
    }

    void clear() { spheres.clear(); }
};

#endif // SCENE_H
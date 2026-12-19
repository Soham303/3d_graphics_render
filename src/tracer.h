#ifndef TRACER_H
#define TRACER_H

#include "scene.h"
#include "ray.h"
#include "vec3.h"
#include "material.h"
#include <cfloat>

class Tracer {
public:
    int maxDepth = 50;
    int samplesPerPixel = 100;
    Vec3 backgroundColor = Vec3(0.7f, 0.6f, 1.0f);

    Tracer() = default;

    // Trace a single ray through the scene
    Color rayColor(const Ray& r, const Scene& scene, int depth) const {
        if (depth <= 0) return Color(0, 0, 0);

        HitRecord rec;
        if (scene.hit(r, 0.001f, FLT_MAX, rec)) {
            Color attenuation;
            Ray scattered;
            Color emitted = rec.material->emitted();

            if (rec.material->scatter(r, rec, attenuation, scattered)) {
                return emitted + attenuation * rayColor(scattered, scene, depth - 1);
            } else {
                return emitted;
            }
        }
        return backgroundColor;
    }

    // Trace with multiple samples for anti-aliasing
    Color rayColorAA(const Ray& r, const Scene& scene, int depth) const {
        Color col(0, 0, 0);
        for (int s = 0; s < samplesPerPixel; ++s) {
            col += rayColor(r, scene, depth);
        }
        return col / static_cast<float>(samplesPerPixel);
    }
};

#endif // TRACER_H
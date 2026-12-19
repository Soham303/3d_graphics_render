#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "ray.h"

class Camera {
public:
    Point3 origin;
    Point3 lowerLeftCorner;
    Vec3 horizontal;
    Vec3 vertical;
    Vec3 u, v, w; // Camera coordinate system
    float lensRadius; // For depth of field
    float time0, time1; // For motion blur (shutter open/close)

    Camera() = default;

    // vfov: vertical field of view in degrees
    // aspect: width/height
    // lookfrom: camera position
    // lookat: point camera is looking at
    // vup: up direction
    // aperture: lens diameter (0 = pinhole)
    // focusDist: distance to focal plane
    Camera(const Point3& lookfrom, const Point3& lookat, const Vec3& vup,
           float vfov, float aspect, float aperture, float focusDist,
           float t0 = 0, float t1 = 0) {
        float theta = vfov * M_PI / 180.0f;
        float h = std::tan(theta / 2.0f);
        float viewportHeight = 2.0f * h;
        float viewportWidth = aspect * viewportHeight;

        w = (lookfrom - lookat).normalized();
        u = cross(vup, w).normalized();
        v = cross(w, u);

        origin = lookfrom;
        horizontal = focusDist * viewportWidth * u;
        vertical = focusDist * viewportHeight * v;
        lowerLeftCorner = origin - horizontal/2 - vertical/2 - focusDist * w;

        lensRadius = aperture / 2.0f;
        time0 = t0;
        time1 = t1;
    }

    // Get ray for normalized coordinates (u, v) in [0, 1]
    Ray getRay(float s, float t) const {
        Vec3 rd = lensRadius * randomInUnitDisk();
        Vec3 offset = u * rd.x + v * rd.y;
        return Ray(
            origin + offset,
            lowerLeftCorner + s * horizontal + t * vertical - origin - offset
        );
    }

private:
    static Vec3 randomInUnitDisk() {
        while (true) {
            Vec3 p = Vec3(randFloat(-1, 1), randFloat(-1, 1), 0);
            if (p.lengthSquared() < 1) return p;
        }
    }

    static float randFloat() { return static_cast<float>(rand()) / RAND_MAX; }
    static float randFloat(float min, float max) { return min + (max - min) * randFloat(); }
};

#endif // CAMERA_H
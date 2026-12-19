#ifndef MATERIAL_H
#define MATERIAL_H

#include "vec3.h"
#include "ray.h"
#include "hit_record.h"

class Material {
public:
    virtual ~Material() = default;

    // Scatter ray - returns true if scattered, false if absorbed
    // attenuation: color multiplier for the scattered ray
    // scattered: the scattered ray
    virtual bool scatter(const Ray& rIn, const HitRecord& rec, Color& attenuation, Ray& scattered) const = 0;

    // Emitted light (for light sources)
    virtual Color emitted() const { return Color(0, 0, 0); }

    // Refractive index (for glass materials)
    virtual float refractiveIndex() const { return 1.0f; }
};

// HitRecord needs to be defined before use in scatter
struct HitRecord; // Forward declaration

// Diffuse (Lambertian) material
class Lambertian : public Material {
public:
    Color albedo;

    Lambertian(const Color& albedo) : albedo(albedo) {}

    bool scatter(const Ray& rIn, const HitRecord& rec, Color& attenuation, Ray& scattered) const override {
        Vec3 scatterDirection = rec.normal + Vec3::random(-1, 1).normalized();
        // Catch degenerate scatter direction
        if (scatterDirection.lengthSquared() < 1e-8) {
            scatterDirection = rec.normal;
        }
        scattered = Ray(rec.point, scatterDirection);
        attenuation = albedo;
        return true;
    }
};

// Metal material (reflective)
class Metal : public Material {
public:
    Color albedo;
    float fuzz; // 0 = perfect mirror, 1 = very rough

    Metal(const Color& albedo, float fuzz) : albedo(albedo), fuzz(std::min(fuzz, 1.0f)) {}

    bool scatter(const Ray& rIn, const HitRecord& rec, Color& attenuation, Ray& scattered) const override {
        Vec3 reflected = reflect(rIn.direction.normalized(), rec.normal);
        scattered = Ray(rec.point, reflected + fuzz * Vec3::random(-1, 1).normalized());
        attenuation = albedo;
        return dot(scattered.direction, rec.normal) > 0;
    }
};

// Dielectric material (glass, water - transparent with refraction)
class Dielectric : public Material {
public:
    float ir; // Index of refraction
    Color albedo; // Tint color

    Dielectric(float indexOfRefraction, const Color& albedo = Color(1, 1, 1))
        : ir(indexOfRefraction), albedo(albedo) {}

    bool scatter(const Ray& rIn, const HitRecord& rec, Color& attenuation, Ray& scattered) const override {
        attenuation = albedo;
        float refractionRatio = rec.frontFace ? (1.0f / ir) : ir;

        Vec3 unitDirection = rIn.direction.normalized();
        float cosTheta = std::min(dot(-unitDirection, rec.normal), 1.0f);
        float sinTheta = std::sqrt(1.0f - cosTheta * cosTheta);

        bool cannotRefract = refractionRatio * sinTheta > 1.0f;
        Vec3 direction;

        if (cannotRefract || schlick(cosTheta, refractionRatio) > randFloat()) {
            direction = reflect(unitDirection, rec.normal);
        } else {
            direction = refract(unitDirection, rec.normal, refractionRatio);
        }

        scattered = Ray(rec.point, direction);
        return true;
    }

    float refractiveIndex() const override { return ir; }

private:
    static float randFloat() { return static_cast<float>(rand()) / RAND_MAX; }

    // Schlick's approximation for reflectance
    static float schlick(float cosine, float refIdx) {
        float r0 = (1.0f - refIdx) / (1.0f + refIdx);
        r0 = r0 * r0;
        return r0 + (1.0f - r0) * std::pow(1.0f - cosine, 5.0f);
    }

    static Vec3 refract(const Vec3& uv, const Vec3& n, float etaiOverEtat) {
        float cosTheta = std::min(dot(-uv, n), 1.0f);
        Vec3 rOutPerp = etaiOverEtat * (uv + cosTheta * n);
        Vec3 rOutParallel = -std::sqrt(std::abs(1.0f - rOutPerp.lengthSquared())) * n;
        return rOutPerp + rOutParallel;
    }
};

// Emissive material (light source)
class Emissive : public Material {
public:
    Color color;
    float intensity;

    Emissive(const Color& color, float intensity) : color(color), intensity(intensity) {}

    bool scatter(const Ray& rIn, const HitRecord& rec, Color& attenuation, Ray& scattered) const override {
        return false; // Light doesn't scatter
    }

    Color emitted() const override { return color * intensity; }
};

#endif // MATERIAL_H
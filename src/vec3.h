#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <iostream>

class Vec3 {
public:
    float x, y, z;

    // Constructors
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vec3(float v) : x(v), y(v), z(v) {}

    // Access operators
    float operator[](int i) const { return (&x)[i]; }
    float& operator[](int i) { return (&x)[i]; }

    // Unary operators
    Vec3 operator+() const { return *this; }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }

    // Compound assignment
    Vec3& operator+=(const Vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    Vec3& operator-=(const Vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    Vec3& operator*=(const Vec3& v) { x *= v.x; y *= v.y; z *= v.z; return *this; }
    Vec3& operator/=(const Vec3& v) { x /= v.x; y /= v.y; z /= v.z; return *this; }
    Vec3& operator*=(float t) { x *= t; y *= t; z *= t; return *this; }
    Vec3& operator/=(float t) { float inv = 1.0f / t; x *= inv; y *= inv; z *= inv; return *this; }

    // Length
    float length() const { return std::sqrt(x*x + y*y + z*z); }
    float lengthSquared() const { return x*x + y*y + z*z; }

    // Normalize
    Vec3 normalized() const { return *this / length(); }
    void normalize() { *this /= length(); }

    // Static factory
    static Vec3 random() { return Vec3(randFloat(), randFloat(), randFloat()); }
    static Vec3 random(float min, float max) { return Vec3(randFloat(min, max), randFloat(min, max), randFloat(min, max)); }

private:
    static float randFloat() { return static_cast<float>(rand()) / RAND_MAX; }
    static float randFloat(float min, float max) { return min + (max - min) * randFloat(); }
};

// Inline operators
inline Vec3 operator+(const Vec3& a, const Vec3& b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vec3 operator*(const Vec3& a, const Vec3& b) { return Vec3(a.x * b.x, a.y * b.y, a.z * b.z); }
inline Vec3 operator/(const Vec3& a, const Vec3& b) { return Vec3(a.x / b.x, a.y / b.y, a.z / b.z); }
inline Vec3 operator*(const Vec3& v, float t) { return Vec3(v.x * t, v.y * t, v.z * t); }
inline Vec3 operator*(float t, const Vec3& v) { return Vec3(v.x * t, v.y * t, v.z * t); }
inline Vec3 operator/(const Vec3& v, float t) { float inv = 1.0f / t; return Vec3(v.x * inv, v.y * inv, v.z * inv); }

// Dot product
inline float dot(const Vec3& a, const Vec3& b) { return a.x*b.x + a.y*b.y + a.z*b.z; }

// Cross product
inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    );
}

// Normalize
inline Vec3 normalize(const Vec3& v) { return v / v.length(); }

// Reflect vector v about normal n (n must be unit length)
inline Vec3 reflect(const Vec3& v, const Vec3& n) {
    return v - 2.0f * dot(v, n) * n;
}

// Refract vector v through surface with normal n, eta = n1/n2
inline bool refract(const Vec3& v, const Vec3& n, float eta, Vec3& out) {
    float cosi = dot(-v, n);
    float k = 1.0f - eta*eta * (1.0f - cosi*cosi);
    if (k < 0) return false; // Total internal reflection
    out = eta * v + (eta * cosi - std::sqrt(k)) * n;
    return true;
}

// Schlick's approximation for Fresnel
inline float schlick(float cosi, float etai, float etat) {
    float r0 = (etai - etat) / (etai + etat);
    r0 = r0 * r0;
    return r0 + (1.0f - r0) * std::pow(1.0f - cosi, 5.0f);
}

// Linear interpolation
inline Vec3 lerp(const Vec3& a, const Vec3& b, float t) {
    return a + (b - a) * t;
}

// Clamp vector components
inline Vec3 clamp(const Vec3& v, float min, float max) {
    return Vec3(
        std::max(min, std::max(v.x, max)),
        std::max(min, std::max(v.y, max)),
        std::max(min, std::max(v.z, max))
    );
}

// Stream output
inline std::ostream& operator<<(std::ostream& os, const Vec3& v) {
    return os << v.x << ' ' << v.y << ' ' << v.z;
}

// Type aliases
using Point3 = Vec3;
using Color = Vec3;

#endif // VEC3_H
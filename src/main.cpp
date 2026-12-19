#include "camera.h"
#include "scene.h"
#include "tracer.h"
#include "ppm.h"
#include "material.h"
#include "sphere.h"
#include <iostream>
#include <chrono>
#include <memory>
#include <cstdlib>
#include <algorithm>

int main() {
    // Image settings
    const int imageWidth = 512;
    const int imageHeight = 512;
    const int samplesPerPixel = 100;
    const int maxDepth = 50;

    std::cout << "Rendering " << imageWidth << "x" << imageHeight
              << " with " << samplesPerPixel << " samples/pixel..." << std::endl;

    // World/Scene
    Scene scene;

    // Materials
    auto materialGround = std::make_shared<Lambertian>(Color(0.5f, 0.5f, 0.5f));
    auto materialCenter = std::make_shared<Dielectric>(1.5f); // Glass
    auto materialLeft = std::make_shared<Lambertian>(Color(0.4f, 0.2f, 0.1f));
    auto materialRight = std::make_shared<Metal>(Color(0.7f, 0.6f, 0.5f), 0.0f);
    auto materialMirror = std::make_shared<Metal>(Color(0.8f, 0.8f, 0.9f), 0.0f);

    // Note: We need raw pointers for the Sphere constructor, but we want to keep ownership
    // So we'll use a workaround: store shared_ptrs in a vector and pass raw pointers

    // We'll create the spheres and store their materials in a vector
    std::vector<std::shared_ptr<Material>> materials;
    materials.push_back(materialGround);
    materials.push_back(materialCenter);
    materials.push_back(materialLeft);
    materials.push_back(materialRight);
    materials.push_back(materialMirror);

    // Spheres (center, radius, material)
    scene.addSphere(std::make_unique<Sphere>(Point3(0, -100.5f, -1), 100.0f, materials[0].get())); // Ground
    scene.addSphere(std::make_unique<Sphere>(Point3(0, 0, -1), 0.5f, materials[1].get()));          // Glass sphere
    scene.addSphere(std::make_unique<Sphere>(Point3(-1, 0, -1), 0.5f, materials[2].get()));         // Left diffuse
    scene.addSphere(std::make_unique<Sphere>(Point3(1, 0, -1), 0.5f, materials[3].get()));          // Right metal
    scene.addSphere(std::make_unique<Sphere>(Point3(0, 1, -2), 0.5f, materials[4].get()));          // Top mirror

    // Camera
    Point3 lookfrom(3, 2, 2);
    Point3 lookat(0, 0, -1);
    Vec3 vup(0, 1, 0);
    float vfov = 20.0f;
    float aspect = static_cast<float>(imageWidth) / imageHeight;
    float aperture = 0.0f; // 0 = pinhole, >0 = depth of field
    float focusDist = 3.4f;

    Camera cam(lookfrom, lookat, vup, vfov, aspect, aperture, focusDist);

    // Tracer
    Tracer tracer;
    tracer.maxDepth = maxDepth;
    tracer.samplesPerPixel = samplesPerPixel;
    tracer.backgroundColor = Color(0.7f, 0.6f, 1.0f);

    // Image buffer
    PPMWriter image(imageWidth, imageHeight);

    // Render
    auto start = std::chrono::high_resolution_clock::now();

    // Random float helpers
    auto randFloat = []() -> float { return static_cast<float>(rand()) / RAND_MAX; };

    for (int j = imageHeight - 1; j >= 0; --j) {
        std::cerr << "\rScanlines remaining: " << j + 1 << ' ' << std::flush;
        for (int i = 0; i < imageWidth; ++i) {
            Color pixelColor(0, 0, 0);
            for (int s = 0; s < samplesPerPixel; ++s) {
                float u = (i + randFloat()) / (imageWidth - 1);
                float v = (j + randFloat()) / (imageHeight - 1);
                Ray r = cam.getRay(u, v);
                pixelColor += tracer.rayColor(r, scene, maxDepth);
            }
            pixelColor /= static_cast<float>(samplesPerPixel);
            image.setPixel(i, j, pixelColor);
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cerr << "\nDone in " << duration.count() << " ms\n";

    // Save image
    if (image.write("output.ppm")) {
        std::cout << "Image saved to output.ppm\n";
    } else {
        std::cerr << "Failed to save image\n";
        return 1;
    }

    return 0;
}
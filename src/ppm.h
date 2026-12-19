#ifndef PPM_H
#define PPM_H

#include "vec3.h"
#include <vector>
#include <fstream>
#include <iostream>

class PPMWriter {
public:
    int width, height;
    std::vector<Color> pixels;

    PPMWriter(int width, int height) : width(width), height(height), pixels(width * height) {}

    void setPixel(int x, int y, const Color& color) {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            pixels[y * width + x] = color;
        }
    }

    Color getPixel(int x, int y) const {
        if (x >= 0 && x < width && y >= 0 && y < height) {
            return pixels[y * width + x];
        }
        return Color(0, 0, 0);
    }

    // Gamma correction (gamma 2.0)
    static Color gammaCorrect(const Color& color) {
        return Color(
            std::sqrt(std::max(0.0f, color.x)),
            std::sqrt(std::max(0.0f, color.y)),
            std::sqrt(std::max(0.0f, color.z))
        );
    }

    // Write PPM file (P6 binary format)
    bool write(const std::string& filename) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file) {
            std::cerr << "Failed to open " << filename << " for writing\n";
            return false;
        }

        // P6 header
        file << "P6\n" << width << " " << height << "\n255\n";

        // Write pixel data
        for (int y = height - 1; y >= 0; --y) {
            for (int x = 0; x < width; ++x) {
                Color pixel = gammaCorrect(pixels[y * width + x]);
                // Clamp to [0, 1] and convert to [0, 255]
                unsigned char r = static_cast<unsigned char>(255.99f * clamp(pixel.x, 0.0f, 0.999f));
                unsigned char g = static_cast<unsigned char>(255.99f * clamp(pixel.y, 0.0f, 0.999f));
                unsigned char b = static_cast<unsigned char>(255.99f * clamp(pixel.z, 0.0f, 0.999f));
                file.write(reinterpret_cast<const char*>(&r), 1);
                file.write(reinterpret_cast<const char*>(&g), 1);
                file.write(reinterpret_cast<const char*>(&b), 1);
            }
        }

        file.close();
        return true;
    }

    // Write PPM file (P3 ASCII format - for debugging)
    bool writeASCII(const std::string& filename) const {
        std::ofstream file(filename);
        if (!file) {
            std::cerr << "Failed to open " << filename << " for writing\n";
            return false;
        }

        file << "P3\n" << width << " " << height << "\n255\n";

        for (int y = height - 1; y >= 0; --y) {
            for (int x = 0; x < width; ++x) {
                Color pixel = gammaCorrect(pixels[y * width + x]);
                int r = static_cast<int>(255.99f * clamp(pixel.x, 0.0f, 0.999f));
                int g = static_cast<int>(255.99f * clamp(pixel.y, 0.0f, 0.999f));
                int b = static_cast<int>(255.99f * clamp(pixel.z, 0.0f, 0.999f));
                file << r << ' ' << g << ' ' << b << '\n';
            }
        }

        file.close();
        return true;
    }
};

#endif // PPM_H
# Ray Tracer Project Summary

## Project Overview
This project is a custom, from-scratch **3D Ray Tracer** built in **C++17**, inspired by the educational series on [Scratchapixel](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-ray-tracing/how-does-it-work.html).

The ray tracer simulates the physics of light to create photorealistic 3D images by tracing light paths (in reverse, from the camera through each pixel to the scene objects).

## Tech Stack
- **C++17**: Used for modern, efficient features like `std::unique_ptr` and `std::shared_ptr` for memory management.
- **PPM Image Output**: Generates images in the simple `PPM` format, which is a plain-text/binary image format easily readable by many image viewers.
- **Custom Math Library**: Built a custom `Vec3` class to handle vector math (addition, multiplication, dot/cross products, normalization), crucial for ray tracing.
- **CMake**: Used for cross-platform build automation.

## Project Structure
- `src/`: Core source code.
  - `main.cpp`: The entry point that sets up the scene, camera, and triggers the render loop.
  - `vec3.h/cpp`: Essential 3D vector math (the foundation).
  - `ray.h/cpp`: Represents rays in the scene (Origin + Direction).
  - `sphere.h/cpp`: Represents geometric spheres and intersection logic.
  - `material.h/cpp`: Defines how light behaves when hitting objects (diffuse, metal, glass, emissive).
  - `scene.h/cpp`: Manages the collection of 3D objects.
  - `camera.h/cpp`: Handles perspective projection (converting 3D space to 2D pixels).
  - `tracer.h/cpp`: Implements the core ray-tracing logic (tracing, recursion, shadows).
  - `ppm.h/cpp`: Handles outputting the final pixel buffer to a `.ppm` file.
- `docs/`: Planning and design documentation.

## How to Run
1. Ensure you have a C++ compiler (`g++` or `clang++`) installed.
2. Compile the project:
   ```bash
   g++ -std=c++17 -O3 -I./src -o raytracer src/*.cpp
   ```
3. Run the compiled executable:
   ```bash
   ./raytracer
   ```
4. An `output.ppm` file will be generated. You can open this file in any standard image editor (like Photoshop, GIMP, or online PPM viewers).

## Learning Resources
To deepen your understanding, I highly recommend:
- [Scratchapixel Ray Tracing Lessons](https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-ray-tracing/how-does-it-work.html)
- [Ray Tracing in One Weekend (The classic book/repo)](https://raytracing.github.io/books/RayTracingInOneWeekend.html) - This is the standard follow-up for this project.
- Search YouTube for "Ray Tracing in One Weekend C++" to find many great visual walkthroughs of these exact concepts.

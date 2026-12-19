# Project Overview: 3D Ray Tracer

## Source Material
Based on the Scratchapixel lesson: **Introduction to Ray Tracing**
- https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-ray-tracing/how-does-it-work.html

## Project Goal
Build a complete ray tracer from scratch in C++ that:
1. Renders a 3D scene with spheres
2. Implements perspective projection (camera)
3. Calculates ray-sphere intersections
4. Handles shadows with shadow rays
5. Supports reflection and refraction (Fresnel effect)
6. Outputs PPM image format

## Tech Stack
- **Language**: C++17
- **Build System**: CMake
- **Output Format**: PPM (Portable Pixmap) - simple, no external dependencies
- **Math**: Custom Vec3 class (no external math libraries)
- **Compiler**: g++ or clang++

## Project Structure
```
3d_graphics/
├── docs/           # Documentation
├── src/            # Source code
│   ├── main.cpp    # Entry point
│   ├── vec3.h      # 3D vector math
│   ├── ray.h       # Ray class
│   ├── sphere.h    # Sphere geometry
│   ├── scene.h     # Scene management
│   ├── camera.h    # Camera & perspective projection
│   ├── material.h  # Materials (diffuse, glass)
│   ├── light.h     # Light sources
│   ├── tracer.h    # Ray tracing logic
│   └── ppm.h       # PPM image output
├── CMakeLists.txt  # Build configuration
├── build/          # Build output (gitignored)
└── output/         # Rendered images (gitignored)
```

## Implementation Phases

### Phase 1: Foundation (Math & Core Types)
- Vec3 class with operators (+, -, *, /, dot, cross, normalize)
- Ray class (origin + direction)
- Basic PPM output

### Phase 2: Geometry & Intersection
- Sphere class with ray-sphere intersection test
- Scene object management

### Phase 3: Camera & Rendering Loop
- Camera with perspective projection
- Primary ray generation per pixel
- Basic render loop

### Phase 4: Lighting & Shadows
- Light source class
- Shadow rays
- Diffuse shading

### Phase 5: Advanced Materials
- Reflection rays
- Refraction rays (Snell's law)
- Fresnel effect (Schlick's approximation)
- Recursive ray tracing with depth limit

### Phase 6: Polish & Testing
- Anti-aliasing (supersampling)
- Multiple spheres scene
- Performance optimization
- Documentation

## Key Concepts from Tutorial

### 1. Perspective Projection
- Virtual camera at origin looking down -Z
- Image plane at focal distance
- For each pixel, compute ray direction through pixel center

### 2. Ray-Sphere Intersection
- Ray: P = O + tD
- Sphere: |P - C|² = r²
- Solve quadratic: t²(D·D) + 2tD·(O-C) + (O-C)·(O-C) - r² = 0

### 3. Shadow Rays
- From hit point toward light
- If any object blocks → in shadow

### 4. Reflection
- R = D - 2(D·N)N
- Recursive trace with depth limit

### 5. Refraction (Snell's Law)
- n₁sinθ₁ = n₂sinθ₂
- Handle total internal reflection

### 6. Fresnel Effect
- Schlick's approximation: R(θ) = R₀ + (1-R₀)(1-cosθ)⁵
- R₀ = ((n₁-n₂)/(n₁+n₂))²

## Commit Strategy
Each micro-step gets its own commit with descriptive message:
- "feat: add Vec3 class with basic operations"
- "feat: implement ray-sphere intersection"
- "feat: add camera with perspective projection"
- "feat: implement shadow rays for lighting"
- "feat: add reflection and refraction with Fresnel"
- "feat: add anti-aliasing with supersampling"
- "docs: add implementation notes for X"
- etc.
// ============================================================================
// MODULE: CTForwardProjection.h
// DOMAIN: Medical Imaging (CT)
// USE CASE:
//   - Compute a simple forward projection (line integral) through a 2D slice.
// INDUSTRY EXAMPLES:
//   - CT reconstruction (FBP, iterative methods)
//   - Dose simulation
// PURPOSE:
//   - Demonstrates:
//       * Ray marching
//       * Deterministic floating-point math
//       * Safe bounds checking
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests (rays outside image)
//   - Floating-point stability
// PITFALLS:
//   - Incorrect interpolation
//   - Out-of-bounds indexing
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class CTForwardProjection {
public:
    static float project(const std::vector<std::vector<float>>& img,
                         float x0, float y0,
                         float dx, float dy,
                         int steps) {
        float sum = 0.0f;
        float x = x0;
        float y = y0;

        int H = img.size();
        int W = img[0].size();

        for (int i = 0; i < steps; ++i) {
            int ix = static_cast<int>(x);
            int iy = static_cast<int>(y);

            if (ix >= 0 && ix < W && iy >= 0 && iy < H)
                sum += img[iy][ix];

            x += dx;
            y += dy;
        }
        return sum;
    }
};

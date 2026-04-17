// ============================================================================
// MODULE: KSpaceFilter.h
// DOMAIN: Medical Imaging (MRI)
// USE CASE:
//   - Apply a low-pass filter in k-space.
// INDUSTRY EXAMPLES:
//   - MRI reconstruction pipelines
//   - Noise reduction
// PURPOSE:
//   - Demonstrates:
//       * Frequency-domain filtering
//       * Deterministic loops
//       * Safe bounds handling
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests
// PITFALLS:
//   - Incorrect cutoff radius
//   - Indexing errors
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class KSpaceFilter {
public:
    static void lowPass(std::vector<std::vector<float>>& k,
                        float cutoff) {
        int H = k.size();
        int W = k[0].size();
        float cx = W / 2.0f;
        float cy = H / 2.0f;

        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float dx = x - cx;
                float dy = y - cy;
                float r = std::sqrt(dx*dx + dy*dy);
                if (r > cutoff)
                    k[y][x] = 0.0f;
            }
        }
    }
};

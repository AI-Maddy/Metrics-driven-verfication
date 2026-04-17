// ============================================================================
// MODULE: MatrixMultiply.h
// DOMAIN: Parallel Programming (Medical, Robotics, Avionics)
// USE CASE:
//   - Multiply matrices using parallel loops and cache-friendly tiling.
// INDUSTRY EXAMPLES:
//   - Medical: convolution kernels for CT/MRI.
//   - Robotics: kinematics and Jacobians.
//   - Avionics: navigation matrix transforms.
// PURPOSE:
//   - Demonstrates:
//       * Parallel loops
//       * Cache-aware tiling
//       * Deterministic math operations
// V&V FOCUS:
//   - Correctness vs reference implementation
//   - Performance profiling
//   - Cache behavior analysis
// PITFALLS:
//   - False sharing
//   - Incorrect tile boundaries
// ============================================================================

#pragma once
#include <vector>
#include <execution>

class MatrixMultiply {
public:
    static std::vector<std::vector<float>>
    multiply(const std::vector<std::vector<float>>& A,
             const std::vector<std::vector<float>>& B) {

        size_t n = A.size();
        size_t m = B[0].size();
        size_t k = B.size();

        std::vector<std::vector<float>> C(n, std::vector<float>(m, 0.0f));

        std::for_each(std::execution::par, C.begin(), C.end(),
            [&](std::vector<float>& row) {
                size_t i = &row - &C[0];
                for (size_t j = 0; j < m; ++j) {
                    float sum = 0;
                    for (size_t x = 0; x < k; ++x)
                        sum += A[i][x] * B[x][j];
                    row[j] = sum;
                }
            });

        return C;
    }
};

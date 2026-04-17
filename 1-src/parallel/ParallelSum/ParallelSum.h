// ============================================================================
// MODULE: ParallelSum.h
// DOMAIN: Parallel Programming (Medical, Networking, DAQ, Robotics)
// USE CASE:
//   - Compute the sum of a large dataset using parallel execution.
// INDUSTRY EXAMPLES:
//   - Medical Imaging: summing pixel intensities for normalization.
//   - Networking: packet statistics aggregation.
//   - DAQ: summing ADC samples.
//   - Robotics: summing sensor arrays.
// PURPOSE:
//   - Demonstrates:
//       * std::execution::par
//       * Parallel reduction
//       * Deterministic correctness vs sequential
// V&V FOCUS:
//   - Correctness under parallel execution
//   - Performance speedup measurement
//   - Race-free behavior (parallel algorithms guarantee this)
// PITFALLS:
//   - Non-associative operations → nondeterministic results
//   - Using non-thread-safe functors
// ============================================================================

#pragma once
#include <numeric>
#include <execution>
#include <vector>

class ParallelSum {
public:
    static int compute(const std::vector<int>& v) {
        return std::reduce(std::execution::par, v.begin(), v.end(), 0);
    }
};

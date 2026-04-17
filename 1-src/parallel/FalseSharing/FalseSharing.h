// ============================================================================
// MODULE: FalseSharing.h
// DOMAIN: Parallel Programming (Performance Pitfalls)
// USE CASE:
//   - Demonstrate how false sharing destroys performance.
// INDUSTRY EXAMPLES:
//   - Networking: per-thread packet counters
//   - DAQ: per-channel buffers
//   - Robotics: per-core sensor accumulators
// PURPOSE:
//   - Demonstrates:
//       * Cache line contention
//       * Performance cliffs
// V&V FOCUS:
//   - Performance profiling
//   - Cache miss analysis
//   - Demonstrating the pitfall (not correctness)
// PITFALLS:
//   - Adjacent variables on same cache line → massive slowdown
// ============================================================================

#pragma once
#include <atomic>
#include <thread>
#include <vector>

struct FalseSharingBad {
    std::atomic<int> a;
    std::atomic<int> b; // shares cache line with a → BAD
};

struct alignas(64) PaddedInt {
    std::atomic<int> v;
};

struct FalseSharingGood {
    PaddedInt a;
    PaddedInt b; // separate cache lines → GOOD
};

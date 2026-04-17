// ============================================================================
// MODULE: ZeroCopyFrame.h
// DOMAIN: DAQ, High-Performance Computing
// USE CASE:
//   - Represent multi-channel sample frames without copying.
// INDUSTRY EXAMPLES:
//   - Multi-axis accelerometers
//   - Multi-channel ADCs
//   - High-speed telemetry
// PURPOSE:
//   - Demonstrates:
//       * Struct-of-arrays layout
//       * Zero-copy access
//       * Deterministic indexing
// V&V FOCUS:
//   - Boundary tests
//   - Channel indexing correctness
// PITFALLS:
//   - Incorrect stride calculation
//   - Misaligned access
// ============================================================================

#pragma once
#include <vector>
#include <stdexcept>

class ZeroCopyFrame {
    float* base_;
    size_t channels_;
    size_t samples_;

public:
    ZeroCopyFrame(float* base, size_t channels, size_t samples)
        : base_(base), channels_(channels), samples_(samples) {}

    float& at(size_t ch, size_t s) {
        if (ch >= channels_ || s >= samples_)
            throw std::runtime_error("Out of bounds");
        return base_[ch * samples_ + s];
    }
};

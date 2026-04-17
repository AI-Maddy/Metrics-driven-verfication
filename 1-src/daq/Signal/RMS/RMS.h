// ============================================================================
// MODULE: RMS.h
// DOMAIN: DAQ, Vibration Analysis, Industrial Sensors
// USE CASE:
//   - Compute RMS over a sliding window for vibration/acceleration signals.
// INDUSTRY EXAMPLES:
//   - Condition monitoring
//   - Predictive maintenance
//   - Rotating machinery diagnostics
// PURPOSE:
//   - Demonstrates:
//       * Sliding window math
//       * Deterministic DSP
// V&V FOCUS:
//   - Known-answer tests
//   - Window boundary tests
// PITFALLS:
//   - Incorrect window sum update
//   - Floating-point drift
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class RMS {
    std::vector<float> win_;
    size_t idx_ = 0;
    float sumSq_ = 0.0f;

public:
    explicit RMS(size_t N) : win_(N, 0.0f) {}

    float update(float x) {
        float old = win_[idx_];
        sumSq_ -= old * old;

        win_[idx_] = x;
        sumSq_ += x * x;

        idx_ = (idx_ + 1) % win_.size();

        return std::sqrt(sumSq_ / win_.size());
    }
};

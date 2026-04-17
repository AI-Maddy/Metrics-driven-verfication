// ============================================================================
// MODULE: EnvelopeDetector.h
// DOMAIN: Medical Imaging (Ultrasound)
// USE CASE:
//   - Compute amplitude envelope of RF ultrasound signal.
// INDUSTRY EXAMPLES:
//   - B-mode imaging
//   - Doppler processing
// PURPOSE:
//   - Demonstrates:
//       * Hilbert transform approximation
//       * Deterministic DSP pipeline
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests
// PITFALLS:
//   - Incorrect quadrature approximation
//   - Overflow if using int16
// ============================================================================

#pragma once
#include <vector>
#include <cmath>

class EnvelopeDetector {
public:
    static std::vector<float> envelope(const std::vector<float>& rf) {
        std::vector<float> env(rf.size());

        for (size_t i = 0; i < rf.size(); ++i) {
            float q = (i > 0 ? rf[i-1] : 0.0f); // crude quadrature
            env[i] = std::sqrt(rf[i]*rf[i] + q*q);
        }
        return env;
    }
};

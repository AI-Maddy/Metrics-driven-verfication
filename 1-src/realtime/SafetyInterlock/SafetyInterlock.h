// ============================================================================
// MODULE: SafetyInterlock.h
// DOMAIN: Safety-Critical Systems (Automotive, Robotics, Industrial)
// USE CASE:
//   - Validate two redundant sensor channels before enabling actuation.
// INDUSTRY EXAMPLES:
//   - Brake pedal sensors (dual potentiometer)
//   - Throttle position sensors (TPS1/TPS2)
//   - Industrial E‑stop dual-channel circuits
// PURPOSE:
//   - Demonstrates:
//       * Redundant channel validation
//       * Cross-checking
//       * Safe-state fallback
// V&V FOCUS:
//   - Fault injection (one channel faulty)
//   - Boundary tests
//   - Mismatch detection
// PITFALLS:
//   - Incorrect tolerance
//   - Failing open instead of failing safe
// ============================================================================

#pragma once
#include <cmath>

enum class InterlockState { SAFE, ENABLED };

class SafetyInterlock {
    float tolerance_;

public:
    explicit SafetyInterlock(float tolerance)
        : tolerance_(tolerance) {}

    InterlockState update(float ch1, float ch2) {
        if (std::fabs(ch1 - ch2) > tolerance_)
            return InterlockState::SAFE; // fail-safe

        return InterlockState::ENABLED;
    }
};

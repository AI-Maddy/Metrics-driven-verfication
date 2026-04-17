// ============================================================================
// MODULE: PressureValidator.h
// DOMAIN: Oil & Gas (Wellhead, Pipeline, Refinery)
// USE CASE:
//   - Validate pressure readings before feeding them into control loops.
// INDUSTRY EXAMPLES:
//   - BOP (Blowout Preventer) pressure monitoring
//   - Pipeline pressure regulation
//   - Refinery vessel pressure control
// PURPOSE:
//   - Demonstrates:
//       * Range validation
//       * Rate-of-change validation
//       * Safety clamping
// V&V FOCUS:
//   - Boundary tests
//   - Spike rejection
//   - Fault injection
// PITFALLS:
//   - Allowing spikes → false shutdowns
//   - Overly strict limits → missed real faults
// ============================================================================

#pragma once
#include <cmath>

class PressureValidator {
    float last_ = 0.0f;
    bool first_ = true;

public:
    bool validate(float p, float dt) {
        if (p < 0 || p > 20000) // psi range
            return false;

        if (first_) {
            first_ = false;
            last_ = p;
            return true;
        }

        float dp = std::fabs(p - last_);
        if (dp / dt > 5000.0f) // psi/sec limit
            return false;

        last_ = p;
        return true;
    }
};

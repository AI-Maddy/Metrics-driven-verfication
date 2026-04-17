// ============================================================================
// MODULE: AltitudeFromPressure.h
// DOMAIN: Avionics (Air Data Computer)
// USE CASE:
//   - Convert static pressure (P) to altitude using ISA model.
// INDUSTRY EXAMPLES:
//   - ADC modules in commercial aircraft
//   - UAV altitude estimation
// PURPOSE:
//   - Demonstrates:
//       * Deterministic floating-point math
//       * Safety checks for invalid pressure
// V&V FOCUS:
//   - Known-answer tests
//   - Boundary tests (very low/high pressure)
//   - Fault injection (invalid sensor values)
// PITFALLS:
//   - Division by zero
//   - Incorrect ISA constants
// ============================================================================

#pragma once
#include <stdexcept>
#include <cmath>

class AltitudeFromPressure {
public:
    static float compute(float pressure_hPa) {
        if (pressure_hPa <= 0.0f)
            throw std::runtime_error("Invalid pressure");

        // ISA barometric formula (simplified)
        // h = 44330 * (1 - (P / P0)^(1/5.255))
        constexpr float P0 = 1013.25f;
        float ratio = pressure_hPa / P0;
        return 44330.0f * (1.0f - std::pow(ratio, 0.190294957f));
    }
};

// ============================================================================
// MODULE: ADCDriver.h
// DOMAIN: Embedded Drivers (Automotive, Medical, Industrial)
// USE CASE:
//   - Simulate an ADC driver that triggers an ISR periodically.
// INDUSTRY EXAMPLES:
//   - Automotive sensor sampling
//   - Medical infusion pump ADC
//   - Industrial PLC analog inputs
// PURPOSE:
//   - Demonstrates:
//       * Driver abstraction
//       * ISR callback model
//       * Deterministic sampling
// V&V FOCUS:
//   - ISR invocation correctness
//   - Timing simulation
// PITFALLS:
//   - ISR doing heavy work
//   - Missing callback registration
// ============================================================================

#pragma once
#include <functional>

class ADCDriver {
    std::function<void(int)> isr_;

public:
    void registerISR(std::function<void(int)> cb) {
        isr_ = std::move(cb);
    }

    // Simulate periodic ADC sampling
    void simulateSample(int value) {
        if (isr_) isr_(value);
    }
};

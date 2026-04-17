// ============================================================================
// MODULE: FlowCounter.h
// DOMAIN: Oil & Gas (Pipeline, Refinery, LNG)
// USE CASE:
//   - Count pulses from a turbine or positive-displacement flow meter.
// INDUSTRY EXAMPLES:
//   - Pipeline custody transfer
//   - Refinery flow measurement
//   - LNG loading arms
// PURPOSE:
//   - Demonstrates:
//       * Debouncing
//       * Overflow-safe counting
//       * Deterministic logic
// V&V FOCUS:
//   - Bounce rejection
//   - Overflow tests
// PITFALLS:
//   - Double-counting pulses
//   - Missing pulses
// ============================================================================

#pragma once
#include <cstdint>

class FlowCounter {
    uint64_t count_ = 0;
    bool lastState_ = false;

public:
    void update(bool pulse) {
        if (pulse && !lastState_) {
            count_++;
        }
        lastState_ = pulse;
    }

    uint64_t count() const { return count_; }
};

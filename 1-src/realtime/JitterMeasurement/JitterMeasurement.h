// ============================================================================
// MODULE: JitterMeasurement.h
// DOMAIN: Hard Real-Time (Avionics, DAQ, Robotics, Automotive)
// USE CASE:
//   - Measure timing jitter of periodic tasks.
// INDUSTRY EXAMPLES:
//   - Avionics: flight control loop jitter
//   - DAQ: sampling jitter
//   - Robotics: control loop jitter
//   - Automotive: display frame jitter
// PURPOSE:
//   - Demonstrates:
//       * Jitter calculation
//       * Timing analysis
//       * Deterministic measurement logic
// V&V FOCUS:
//   - Boundary tests
//   - Stress tests
//   - Timing correctness
// PITFALLS:
//   - Overflow of timestamp differences
//   - Incorrect min/max tracking
// ============================================================================

#pragma once
#include <limits>
#include <cstdint>

class JitterMeasurement {
    uint32_t lastTs_ = 0;
    bool first_ = true;

    uint32_t minJitter_ = std::numeric_limits<uint32_t>::max();
    uint32_t maxJitter_ = 0;

public:
    void recordTimestamp(uint32_t ts) {
        if (!first_) {
            uint32_t jitter = ts - lastTs_;
            if (jitter < minJitter_) minJitter_ = jitter;
            if (jitter > maxJitter_) maxJitter_ = jitter;
        } else {
            first_ = false;
        }
        lastTs_ = ts;
    }

    uint32_t minJitter() const { return minJitter_; }
    uint32_t maxJitter() const { return maxJitter_; }
};

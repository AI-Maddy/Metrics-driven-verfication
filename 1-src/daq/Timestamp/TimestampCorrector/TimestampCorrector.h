// ============================================================================
// MODULE: TimestampCorrector.h
// DOMAIN: DAQ, Telemetry, High-Speed Logging
// USE CASE:
//   - Ensure timestamps are strictly monotonic even if hardware glitches.
// INDUSTRY EXAMPLES:
//   - High-speed loggers
//   - Aerospace telemetry
//   - Industrial vibration sensors
// PURPOSE:
//   - Demonstrates:
//       * Monotonic timestamp enforcement
//       * Glitch rejection
// V&V FOCUS:
//   - Boundary tests
//   - Fault injection (backwards timestamps)
// PITFALLS:
//   - Allowing backward jumps → corrupts analysis
// ============================================================================

#pragma once
#include <cstdint>
#include <algorithm>

class TimestampCorrector {
    uint64_t last_ = 0;

public:
    uint64_t correct(uint64_t ts) {
        if (ts < last_)
            return last_; // clamp
        last_ = ts;
        return ts;
    }
};

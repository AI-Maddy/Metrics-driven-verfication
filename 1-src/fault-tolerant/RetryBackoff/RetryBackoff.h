// ============================================================================
// MODULE: RetryBackoff.h
// DOMAIN: Fault-Tolerant Networking / DAQ / Telemetry
// USE CASE:
//   - Retry an operation multiple times with exponential backoff.
// INDUSTRY EXAMPLES:
//   - Networking: retry TCP connection
//   - DAQ: retry sensor read
//   - Oil & Gas: retry satellite telemetry
// PURPOSE:
//   - Demonstrates:
//       * Retry logic
//       * Backoff timing
//       * Fault tolerance
// V&V FOCUS:
//   - Fault injection (force failures)
//   - Timing validation (mock clock)
//   - Retry count coverage
// PITFALLS:
//   - Infinite retry loops
//   - Incorrect backoff growth
// ============================================================================

#pragma once
#include <chrono>
#include <thread>
#include <functional>

class RetryBackoff {
public:
    template<typename Func>
    bool run(Func f, int retries, std::chrono::milliseconds baseDelay) {
        for (int i = 0; i < retries; ++i) {
            if (f()) return true;
            std::this_thread::sleep_for(baseDelay * (i + 1));
        }
        return false;
    }
};

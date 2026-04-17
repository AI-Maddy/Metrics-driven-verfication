// ============================================================================
// MODULE: RateLimiter.h
// DOMAIN: Networking (Robotics, Automotive, DAQ, Medical)
// USE CASE:
//   - Limit packet send rate using token bucket algorithm.
// INDUSTRY EXAMPLES:
//   - Robotics: throttle command packets
//   - Automotive: limit diagnostic traffic
//   - DAQ: prevent flooding downstream systems
// V&V FOCUS:
//   - Timing tests
//   - Boundary tests (bucket full/empty)
//   - Stress tests
// PITFALLS:
//   - Incorrect refill logic
//   - Time drift
// ============================================================================

#pragma once
#include <chrono>

class RateLimiter {
    double tokens_;
    double rate_;
    double burst_;
    std::chrono::steady_clock::time_point last_;

public:
    RateLimiter(double rate, double burst)
        : tokens_(burst), rate_(rate), burst_(burst),
          last_(std::chrono::steady_clock::now()) {}

    bool allow() {
        auto now = std::chrono::steady_clock::now();
        double elapsed = std::chrono::duration<double>(now - last_).count();
        last_ = now;

        tokens_ = std::min(burst_, tokens_ + elapsed * rate_);

        if (tokens_ >= 1.0) {
            tokens_ -= 1.0;
            return true;
        }
        return false;
    }
};

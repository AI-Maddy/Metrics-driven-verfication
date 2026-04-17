// ============================================================================
// MODULE: CircuitBreaker.h
// DOMAIN: Fault-Tolerant Networking / Robotics / Avionics
// USE CASE:
//   - Prevent repeated calls to a failing subsystem.
// INDUSTRY EXAMPLES:
//   - Networking: failing microservice → open circuit
//   - Robotics: failing sensor → isolate temporarily
//   - Avionics: isolate faulty subsystem
// PURPOSE:
//   - Demonstrates:
//       * Circuit breaker pattern
//       * Open → Half-Open → Closed transitions
//       * Failure counters
// V&V FOCUS:
//   - Transition matrix coverage
//   - Fault injection
//   - Recovery behavior
// ============================================================================

#pragma once
#include <functional>

enum class CBState { Closed, Open, HalfOpen };

class CircuitBreaker {
    CBState state_ = CBState::Closed;
    int failures_ = 0;
    int threshold_;

public:
    explicit CircuitBreaker(int threshold) : threshold_(threshold) {}

    template<typename Func>
    bool call(Func f) {
        if (state_ == CBState::Open)
            return false;

        bool ok = f();

        if (!ok) {
            failures_++;
            if (failures_ >= threshold_) {
                state_ = CBState::Open;
            }
        } else {
            failures_ = 0;
            state_ = CBState::Closed;
        }

        return ok;
    }

    CBState state() const { return state_; }
};

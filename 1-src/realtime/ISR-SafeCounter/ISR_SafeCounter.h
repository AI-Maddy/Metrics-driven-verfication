// ============================================================================
// MODULE: ISR_SafeCounter.h
// DOMAIN: Hard Real-Time (Automotive, Avionics, DAQ, Robotics)
// USE CASE:
//   - Count events inside an Interrupt Service Routine (ISR) without blocking.
// INDUSTRY EXAMPLES:
//   - Automotive: wheel speed ISR
//   - Avionics: sensor interrupt handler
//   - DAQ: high-frequency ADC sampling
//   - Robotics: encoder tick ISR
// PURPOSE:
//   - Demonstrates:
//       * ISR-safe design (no locks, no dynamic allocation)
//       * Volatile + atomic correctness
//       * Deterministic timing
// V&V FOCUS:
//   - WCET (Worst-Case Execution Time)
//   - Jitter measurement
//   - Stress testing (1M+ interrupts)
// PITFALLS:
//   - Using mutexes inside ISR → catastrophic
//   - Using non-atomic counters → race conditions
// ============================================================================

#pragma once
#include <atomic>

class ISR_SafeCounter {
    std::atomic<uint32_t> count_{0};

public:
    // ISR context: must be noexcept, lock-free, deterministic
    void isr() noexcept {
        count_.fetch_add(1, std::memory_order_relaxed);
    }

    uint32_t value() const noexcept {
        return count_.load(std::memory_order_relaxed);
    }
};

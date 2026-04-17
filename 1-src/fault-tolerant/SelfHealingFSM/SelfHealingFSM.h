// ============================================================================
// MODULE: SelfHealingFSM.h
// DOMAIN: Fault-Tolerant Control (Automotive, Medical, Robotics)
// USE CASE:
//   - Attempt recovery before entering a fault state.
// INDUSTRY EXAMPLES:
//   - Automotive: reinitialize display pipeline
//   - Medical: restart image acquisition
//   - Robotics: recalibrate sensors
// PURPOSE:
//   - Demonstrates:
//       * Recovery attempts
//       * Fault escalation
//       * Deterministic transitions
// V&V FOCUS:
//   - Transition matrix coverage
//   - Fault injection
//   - Recovery path validation
// ============================================================================

#pragma once

enum class SHState { Normal, Recovering, Fault };

class SelfHealingFSM {
    SHState state_ = SHState::Normal;
    int recoveryAttempts_ = 0;
    int maxAttempts_;

public:
    explicit SelfHealingFSM(int maxAttempts)
        : maxAttempts_(maxAttempts) {}

    void faultDetected() {
        if (state_ == SHState::Normal) {
            state_ = SHState::Recovering;
            recoveryAttempts_ = 0;
        }
    }

    void tick() {
        if (state_ == SHState::Recovering) {
            recoveryAttempts_++;
            if (recoveryAttempts_ >= maxAttempts_) {
                state_ = SHState::Fault;
            }
        }
    }

    SHState state() const { return state_; }
};

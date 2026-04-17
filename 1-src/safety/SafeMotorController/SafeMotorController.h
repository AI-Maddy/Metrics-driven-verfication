// ============================================================================
// MODULE: SafeMotorController.h
// DOMAIN: Safety-Critical Control (Automotive, Robotics, Avionics, Oil & Gas)
// USE CASE:
//   - Motor must always enter a safe state when a fault is detected.
//   - Examples:
//       * Automotive: cooling fan / pump motor
//       * Robotics: wheel / joint motor
//       * Avionics: actuator motor
//       * Oil & Gas: pump motor
// PURPOSE:
//   - Demonstrates a simple safety-critical state machine with:
//       * Explicit states
//       * Safe-state override
//       * Deterministic transitions
//       * MC/DC-friendly logic
// V&V FOCUS:
//   - State transition coverage
//   - Fault-injection coverage
//   - MC/DC on safety logic
//   - No undefined behavior
// ============================================================================

#pragma once

enum class MotorState {
    Off,
    On,
    Fault
};

class SafeMotorController {
    MotorState state_ = MotorState::Off;

public:
    void start() {
        if (state_ == MotorState::Off) {
            state_ = MotorState::On;
        }
        // If Fault: ignore start, remain safe
    }

    void stop() {
        if (state_ == MotorState::On) {
            state_ = MotorState::Off;
        }
        // If Fault: ignore, remain safe
    }

    // Fault always overrides any other state
    void fault() {
        state_ = MotorState::Fault;
    }

    MotorState state() const noexcept {
        return state_;
    }
};

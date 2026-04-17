// ============================================================================
// MODULE: FlightModeAnnunciator.h
// DOMAIN: Avionics (Flight Control, Autopilot)
// USE CASE:
//   - Manage flight mode transitions (OFF → STBY → CMD → FAIL).
// INDUSTRY EXAMPLES:
//   - Autopilot mode annunciation
//   - Flight director logic
// PURPOSE:
//   - Demonstrates:
//       * Certification-friendly FSM
//       * Deterministic transitions
//       * Fail-safe behavior
// V&V FOCUS:
//   - Transition matrix coverage
//   - Illegal transition detection
//   - Fault injection
// PITFALLS:
//   - Missing fail-safe transitions
//   - Incorrect state mapping
// ============================================================================

#pragma once
#include <stdexcept>

enum class FlightMode { OFF, STBY, CMD, FAIL };

class FlightModeAnnunciator {
    FlightMode mode_ = FlightMode::OFF;

public:
    FlightMode mode() const { return mode_; }

    void toStandby() {
        if (mode_ != FlightMode::OFF)
            throw std::runtime_error("Invalid transition");
        mode_ = FlightMode::STBY;
    }

    void toCommand() {
        if (mode_ != FlightMode::STBY)
            throw std::runtime_error("Invalid transition");
        mode_ = FlightMode::CMD;
    }

    void fail() {
        mode_ = FlightMode::FAIL;
    }

    void reset() {
        mode_ = FlightMode::OFF;
    }
};

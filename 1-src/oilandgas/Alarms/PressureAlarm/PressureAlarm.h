// ============================================================================
// MODULE: PressureAlarm.h
// DOMAIN: Oil & Gas (Safety Systems, ESD, BOP)
// USE CASE:
//   - Trigger high-pressure alarms with hysteresis and latching.
// INDUSTRY EXAMPLES:
//   - Wellhead pressure alarms
//   - Separator overpressure protection
//   - Pipeline surge detection
// PURPOSE:
//   - Demonstrates:
//       * Hysteresis
//       * Latching behavior
//       * Deterministic safety logic
// V&V FOCUS:
//   - Boundary tests
//   - Latch/unlatch behavior
//   - Fault injection
// PITFALLS:
//   - No hysteresis → alarm chatter
//   - Incorrect latch reset
// ============================================================================

#pragma once

enum class AlarmState { NORMAL, ALARM };

class PressureAlarm {
    AlarmState state_ = AlarmState::NORMAL;

public:
    AlarmState update(float p) {
        // Trip at > 5000 psi, reset at < 4500 psi
        if (state_ == AlarmState::NORMAL && p > 5000)
            state_ = AlarmState::ALARM;
        else if (state_ == AlarmState::ALARM && p < 4500)
            state_ = AlarmState::NORMAL;

        return state_;
    }
};

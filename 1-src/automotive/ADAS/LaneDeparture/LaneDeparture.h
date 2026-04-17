// ============================================================================
// MODULE: LaneDeparture.h
// DOMAIN: Automotive ADAS
// USE CASE:
//   - Detect lane departure based on lateral offset.
// INDUSTRY EXAMPLES:
//   - LDW (Lane Departure Warning)
//   - LKA (Lane Keep Assist)
// PURPOSE:
//   - Demonstrates:
//       * Threshold-based ADAS logic
//       * Hysteresis to avoid chattering
// V&V FOCUS:
//   - Boundary tests
//   - Hysteresis correctness
//   - Fault injection (sensor spikes)
// PITFALLS:
//   - No hysteresis → oscillation
//   - Incorrect thresholds
// ============================================================================

#pragma once

enum class LaneState { CENTERED, WARNING };

class LaneDeparture {
    LaneState state_ = LaneState::CENTERED;

public:
    LaneState update(float lateralOffset) {
        // Thresholds: >0.4 m triggers warning, <0.3 m clears it
        if (state_ == LaneState::CENTERED && lateralOffset > 0.4f)
            state_ = LaneState::WARNING;
        else if (state_ == LaneState::WARNING && lateralOffset < 0.3f)
            state_ = LaneState::CENTERED;

        return state_;
    }
};

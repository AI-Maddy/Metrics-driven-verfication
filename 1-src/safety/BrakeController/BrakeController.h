// ============================================================================
// MODULE: BrakeController.h
// DOMAIN: Safety-Critical (Automotive, Robotics)
// USE CASE:
//   - If sensor data is invalid or missing, system must default to a safe
//     braking behavior (fail-safe).
//   - Automotive: ABS / brake-by-wire fallback.
//   - Robotics: emergency braking when localization fails.
// PURPOSE:
//   - Demonstrates:
//       * Safety-critical decision logic
//       * Sensor validity checks
//       * Fail-safe default behavior
// V&V FOCUS:
//   - MC/DC on decision logic
//   - Fault-injection on sensor validity
//   - Boundary conditions on sensor values
// ============================================================================

#pragma once

enum class BrakeCommand {
    NoBrake,
    NormalBrake,
    EmergencyBrake
};

struct BrakeSensorData {
    bool valid;      // sensor validity flag
    float pressure;  // requested brake pressure [0..1]
};

class BrakeController {
    float emergencyThreshold_;

public:
    explicit BrakeController(float emergencyThreshold)
        : emergencyThreshold_(emergencyThreshold) {}

    BrakeCommand decide(const BrakeSensorData& data) const {
        // If sensor invalid → fail-safe: emergency brake
        if (!data.valid) {
            return BrakeCommand::EmergencyBrake;
        }

        // Valid sensor: decide based on pressure
        if (data.pressure >= emergencyThreshold_) {
            return BrakeCommand::EmergencyBrake;
        }
        if (data.pressure > 0.0f) {
            return BrakeCommand::NormalBrake;
        }
        return BrakeCommand::NoBrake;
    }
};

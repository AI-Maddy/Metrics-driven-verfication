// ============================================================================
// SYSTEM: Automotive Mini-ECU
// MODULES USED:
//   - CANCodec (CAN frame parsing)
//   - SpeedFilter (sensor filtering)
//   - DTCStore (fault storage)
//   - SafetyInterlock (redundant pedal sensors)
// PURPOSE:
//   - Demonstrates a simplified automotive ECU pipeline:
//       * Parse CAN frames
//       * Filter wheel speed
//       * Validate redundant sensors
//       * Store diagnostic trouble codes
// V&V FOCUS:
//   - End-to-end CAN → control → diagnostics
//   - Fault injection (bad DLC, implausible speed)
//   - Safety validation
// ============================================================================

#pragma once
#include "CANFrame.h"
#include "SpeedFilter.h"
#include "DTCStore.h"
#include "SafetyInterlock.h"

class MiniECU {
    SpeedFilter speedFilter_;
    DTCStore dtc_;
    SafetyInterlock pedalCheck_{0.05f};

    float speed_ = 0.0f;

public:
    void processCAN(const std::array<uint8_t,13>& raw, float dt) {
        try {
            CANFrame f = CANCodec::decode(raw);

            if (f.id == 0x100 && f.dlc >= 2) {
                float wheelSpeed = f.data[0] + f.data[1] * 0.1f;
                speed_ = speedFilter_.update(wheelSpeed, dt);
            }
        } catch (...) {
            dtc_.add(0x0001); // CAN decode error
        }
    }

    void validatePedal(float p1, float p2) {
        if (pedalCheck_.update(p1, p2) == InterlockState::SAFE)
            dtc_.add(0x0002); // pedal mismatch
    }

    float speed() const { return speed_; }
    const auto& dtcs() const { return dtc_.list(); }
};

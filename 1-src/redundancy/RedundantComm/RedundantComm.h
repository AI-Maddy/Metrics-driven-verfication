// ============================================================================
// MODULE: RedundantComm.h
// DOMAIN: Networking, Automotive, Avionics, DAQ
// USE CASE:
//   - Use primary communication channel; if it fails, switch to backup.
// INDUSTRY EXAMPLES:
//   - Automotive: CAN → LIN fallback.
//   - Avionics: ARINC 429 → AFDX fallback.
//   - DAQ: Ethernet → serial fallback.
// PURPOSE:
//   - Demonstrates:
//       * Fault-tolerant communication
//       * Channel switching
//       * Error propagation
// V&V FOCUS:
//   - Fault injection (primary failure)
//   - Channel switching coverage
//   - Recovery behavior
// PITFALLS:
//   - Silent failure if both channels fail
//   - Incorrect fallback logic
// ============================================================================

#pragma once
#include <functional>

class RedundantComm {
    std::function<bool(const std::string&)> primary_;
    std::function<bool(const std::string&)> backup_;

public:
    RedundantComm(
        std::function<bool(const std::string&)> primary,
        std::function<bool(const std::string&)> backup)
        : primary_(primary), backup_(backup) {}

    bool send(const std::string& msg) {
        if (primary_(msg)) return true;
        return backup_(msg);
    }
};

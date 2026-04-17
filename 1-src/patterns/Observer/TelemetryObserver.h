// ============================================================================
// MODULE: TelemetryObserver.h
// PATTERN: Observer
// DOMAIN: Automotive, Oil & Gas, DAQ, Networking, Robotics
// USE CASE:
//   - Multiple components subscribe to telemetry updates.
// EXAMPLES:
//   - Automotive: multiple ECUs listen to vehicle speed.
//   - Oil & Gas: multiple apps listen to pressure/flow.
//   - DAQ: multiple consumers of sampled data.
// PURPOSE:
//   - Demonstrates:
//       * Observer pattern
//       * Decoupled publishers/subscribers
// ============================================================================

#pragma once
#include <vector>
#include <functional>

class TelemetrySubject {
    std::vector<std::function<void(int)>> observers_;

public:
    void subscribe(std::function<void(int)> cb) {
        observers_.push_back(std::move(cb));
    }

    void publish(int value) {
        for (auto& o : observers_) o(value);
    }
};

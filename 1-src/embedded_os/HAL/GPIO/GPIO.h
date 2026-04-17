// ============================================================================
// MODULE: GPIO.h
// DOMAIN: Embedded HAL (Automotive, Robotics, Industrial)
// USE CASE:
//   - Abstract GPIO read/write for portability and testability.
// INDUSTRY EXAMPLES:
//   - AUTOSAR MCAL GPIO
//   - Robotics motor controllers
//   - Industrial PLC I/O
// PURPOSE:
//   - Demonstrates:
//       * HAL abstraction
//       * Mockable hardware interface
// V&V FOCUS:
//   - Mock testing
//   - Boundary tests
// PITFALLS:
//   - Direct register access in application code
// ============================================================================

#pragma once
#include <unordered_map>

class GPIO {
    std::unordered_map<int, bool> pins_;

public:
    void write(int pin, bool value) {
        pins_[pin] = value;
    }

    bool read(int pin) const {
        auto it = pins_.find(pin);
        return it != pins_.end() ? it->second : false;
    }
};

// ============================================================================
// MODULE: GPIO.h
// DOMAIN: Embedded Systems (Automotive, Medical, Avionics, Robotics, DAQ)
// USE CASE:
//   - Provide a hardware abstraction layer for GPIO pins.
//   - Allows unit testing without real hardware.
// INDUSTRY EXAMPLES:
//   - Automotive: control backlight, indicators, relays.
//   - Medical: control X-ray tube enable lines.
//   - Robotics: motor enable, sensor triggers.
//   - Avionics: discrete I/O for flight computers.
// PURPOSE:
//   - Demonstrates:
//       * HAL design
//       * Mockable hardware interfaces
//       * Separation of hardware and logic
// V&V FOCUS:
//   - Mock-based testing
//   - Register access correctness
//   - Safety checks (no invalid pin writes)
// PITFALLS:
//   - Direct register access in logic layer → untestable
//   - Missing volatile semantics
// ============================================================================

#pragma once
#include <stdexcept>

class IGPIO {
public:
    virtual ~IGPIO() = default;
    virtual void write(bool value) = 0;
    virtual bool read() const = 0;
};

class MockGPIO : public IGPIO {
    bool state_ = false;
public:
    void write(bool value) override { state_ = value; }
    bool read() const override { return state_; }
};

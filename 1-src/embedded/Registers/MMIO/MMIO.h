// ============================================================================
// MODULE: MMIO.h
// DOMAIN: Embedded Hardware Access (Automotive, Avionics, Medical, Robotics)
// USE CASE:
//   - Provide safe access to memory-mapped hardware registers.
// INDUSTRY EXAMPLES:
//   - Automotive: CAN controller registers
//   - Avionics: ARINC 429 interface registers
//   - Medical: detector control registers
//   - Robotics: motor driver registers
// PURPOSE:
//   - Demonstrates:
//       * Volatile semantics
//       * Register abstraction
//       * Testability via mock memory
// V&V FOCUS:
//   - Correct volatile usage
//   - Boundary tests on register offsets
//   - Static analysis for UB
// PITFALLS:
//   - Missing volatile → compiler reorders reads/writes
//   - Incorrect pointer arithmetic
// ============================================================================

#pragma once
#include <cstdint>

class MMIO {
    volatile uint32_t* base_;

public:
    explicit MMIO(uint32_t* base) : base_(base) {}

    void write(size_t offset, uint32_t value) {
        base_[offset] = value;
    }

    uint32_t read(size_t offset) const {
        return base_[offset];
    }
};

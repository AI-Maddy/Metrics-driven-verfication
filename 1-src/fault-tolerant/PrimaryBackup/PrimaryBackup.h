// ============================================================================
// MODULE: PrimaryBackup.h
// DOMAIN: Fault-Tolerant Systems
// USE CASE:
//   - If the primary computation path fails (exception, timeout, invalid data),
//     the system must automatically switch to a backup computation path.
// INDUSTRY EXAMPLES:
//   - Automotive: GPU renderer → CPU fallback
//   - Medical: GPU reconstruction → CPU reconstruction
//   - Networking: Primary route → backup route
//   - Avionics: Primary flight computer → backup computer
// PURPOSE:
//   - Demonstrates:
//       * Fault tolerance
//       * Redundant computation
//       * Exception handling
//       * Deterministic fallback behavior
// V&V FOCUS:
//   - Error-path coverage
//   - Exception safety
//   - Redundancy coverage
//   - Mutation testing (remove try/catch → tests must fail)
// ============================================================================

#pragma once
#include <stdexcept>

class Primary {
public:
    int compute(int x) {
        if (x < 0)
            throw std::runtime_error("Primary failure: negative input");
        return x * 2;
    }
};

class Backup {
public:
    int compute(int x) {
        return x + 10; // simpler fallback logic
    }
};

class PrimaryBackup {
    Primary primary_;
    Backup backup_;

public:
    int compute(int x) {
        try {
            return primary_.compute(x);
        } catch (...) {
            return backup_.compute(x);
        }
    }
};

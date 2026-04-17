// ============================================================================
// MODULE: ConstantTimeCompare.h
// SECURITY RISK: Timing Attacks
// DOMAIN IMPACT:
//   - Automotive: secure key exchange
//   - Medical: authentication tokens
//   - Networking: API keys, passwords
//   - Avionics: secure boot keys
// DESCRIPTION:
//   - Compares two strings in constant time to prevent timing attacks.
// V&V FOCUS:
//   - Fuzzing
//   - Boundary tests
//   - Timing analysis
// PITFALLS:
//   - Early exit → leaks timing info
// ============================================================================

#pragma once
#include <string>

class ConstantTimeCompare {
public:
    static bool equal(const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return false;

        unsigned char diff = 0;
        for (size_t i = 0; i < a.size(); ++i)
            diff |= (a[i] ^ b[i]);

        return diff == 0;
    }
};

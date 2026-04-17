// ============================================================================
// MODULE: InputSanitizer.h
// SECURITY RISK: Command Injection
// DOMAIN IMPACT:
//   - Automotive: infotainment command parsing
//   - Medical: DICOM metadata sanitization
//   - Robotics: remote command interfaces
//   - Oil & Gas: SCADA command channels
// DESCRIPTION:
//   - Sanitizes user input by removing dangerous characters.
//   - Prevents injection attacks when passing strings to subsystems.
// V&V FOCUS:
//   - Fuzz testing
//   - Boundary tests
//   - Injection attempts
// PITFALLS:
//   - Missing characters in blacklist
//   - Overly strict sanitization breaking valid input
// ============================================================================

#pragma once
#include <string>
#include <algorithm>

class InputSanitizer {
public:
    static std::string sanitize(const std::string& in) {
        std::string out;
        out.reserve(in.size());

        for (char c : in) {
            if (c == ';' || c == '|' || c == '&' || c == '`')
                continue; // remove dangerous characters
            out.push_back(c);
        }
        return out;
    }
};

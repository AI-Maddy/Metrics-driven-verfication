// ============================================================================
// MODULE: SecureConfig.h
// SECURITY RISK: Invalid or malicious configuration values
// DOMAIN IMPACT:
//   - Automotive: display brightness, ADAS thresholds
//   - Medical: imaging parameters
//   - Robotics: motion limits
//   - Oil & Gas: pressure thresholds
// DESCRIPTION:
//   - Validates config values using whitelists and ranges.
//   - Prevents unsafe or malicious configuration injection.
// V&V FOCUS:
//   - Boundary tests
//   - Invalid config injection
//   - Fuzzing
// PITFALLS:
//   - Missing validation paths
//   - Incorrect range checks
// ============================================================================

#pragma once
#include <string>
#include <stdexcept>

struct SecureConfig {
    int brightness;
    std::string mode;
};

class SecureConfigLoader {
public:
    static SecureConfig load(int brightness, const std::string& mode) {
        if (brightness < 0 || brightness > 100)
            throw std::runtime_error("Invalid brightness");

        if (mode != "AUTO" && mode != "MANUAL")
            throw std::runtime_error("Invalid mode");

        return {brightness, mode};
    }
};

// ============================================================================
// MODULE: OptionalConfig.h
// DOMAIN: Modern C++ (Oil & Gas, Networking, Automotive)
// USE CASE:
//   - Load configuration values that may or may not be present.
// INDUSTRY EXAMPLES:
//   - Oil & Gas: optional telemetry fields
//   - Networking: optional protocol parameters
//   - Automotive: optional display settings
// PURPOSE:
//   - Demonstrates:
//       * std::optional
//       * Safe handling of missing values
//       * No sentinel values
// V&V FOCUS:
//   - Missing value tests
//   - Boundary tests
//   - Mutation testing (remove optional check → tests must fail)
// PITFALLS:
//   - Using value() without checking has_value()
//   - Using magic numbers instead of optional
// ============================================================================

#pragma once
#include <optional>
#include <string>

struct Config {
    std::optional<int> brightness;
    std::optional<std::string> mode;
};

class ConfigLoader {
public:
    static Config load(bool includeBrightness, bool includeMode) {
        Config c;
        if (includeBrightness) c.brightness = 75;
        if (includeMode) c.mode = "AUTO";
        return c;
    }
};

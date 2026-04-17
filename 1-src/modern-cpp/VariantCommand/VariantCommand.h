// ============================================================================
// MODULE: VariantCommand.h
// DOMAIN: Modern C++ (Robotics, Automotive, Networking)
// USE CASE:
//   - Process commands of different types using std::variant.
// INDUSTRY EXAMPLES:
//   - Robotics: Move, Stop, Rotate commands
//   - Automotive: UI commands (NextScreen, Back, Select)
//   - Networking: Connect, Disconnect, Send
// PURPOSE:
//   - Demonstrates:
//       * std::variant
//       * std::visit
//       * Type-safe command dispatch
// V&V FOCUS:
//   - Exhaustive visitor coverage
//   - Type safety
//   - Mutation testing (remove a case → test must fail)
// PITFALLS:
//   - Missing visitor cases
//   - Using std::get incorrectly
// ============================================================================

#pragma once
#include <variant>
#include <string>

struct Move { int distance; };
struct Rotate { int angle; };
struct Stop {};

using Command = std::variant<Move, Rotate, Stop>;

class CommandProcessor {
public:
    std::string process(const Command& cmd) {
        return std::visit([&](auto&& c) {
            using T = std::decay_t<decltype(c)>;

            if constexpr (std::is_same_v<T, Move>)
                return "Move " + std::to_string(c.distance);
            else if constexpr (std::is_same_v<T, Rotate>)
                return "Rotate " + std::to_string(c.angle);
            else if constexpr (std::is_same_v<T, Stop>)
                return "Stop";
            else
                return "Unknown";
        }, cmd);
    }
};

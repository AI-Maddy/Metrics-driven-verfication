// ============================================================================
// MODULE: TableDrivenFSM.h
// DOMAIN: Embedded Control (Automotive, Medical, Robotics, Avionics)
// USE CASE:
//   - Deterministic state machine with table-driven transitions.
// INDUSTRY EXAMPLES:
//   - Automotive: display mode transitions
//   - Medical: imaging pipeline states
//   - Robotics: behavior transitions
//   - Avionics: flight mode transitions
// PURPOSE:
//   - Demonstrates:
//       * Table-driven FSM
//       * Deterministic transitions
//       * MC/DC-friendly structure
// V&V FOCUS:
//   - Transition matrix coverage
//   - Fault injection
//   - Illegal transition detection
// PITFALLS:
//   - Missing transitions → undefined behavior
//   - Incorrect table indexing
// ============================================================================

#pragma once
#include <array>

enum class FSMState { Idle, Running, Error };
enum class FSMEvent { Start, Stop, Fault };

class TableDrivenFSM {
    FSMState state_ = FSMState::Idle;

    static constexpr FSMState table_[3][3] = {
        // Start       Stop         Fault
        {FSMState::Running, FSMState::Idle,   FSMState::Error},  // Idle
        {FSMState::Running, FSMState::Idle,   FSMState::Error},  // Running
        {FSMState::Error,   FSMState::Error,  FSMState::Error}   // Error
    };

public:
    void handle(FSMEvent e) {
        state_ = table_[static_cast<int>(state_)][static_cast<int>(e)];
    }

    FSMState state() const { return state_; }
};

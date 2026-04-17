// ============================================================================
// MODULE: TCPStateMachine.h
// DOMAIN: Networking (Automotive, Robotics, Avionics)
// USE CASE:
//   - Demonstrate a simplified TCP-like connection FSM.
// STATES:
//   - CLOSED → SYN_SENT → ESTABLISHED → FIN_WAIT → CLOSED
// V&V FOCUS:
//   - Transition matrix coverage
//   - Illegal transition detection
//   - Fault injection
// PITFALLS:
//   - Missing transitions
//   - Incorrect state mapping
// ============================================================================

#pragma once
#include <stdexcept>

enum class TCPState { CLOSED, SYN_SENT, ESTABLISHED, FIN_WAIT };

class TCPStateMachine {
    TCPState state_ = TCPState::CLOSED;

public:
    TCPState state() const { return state_; }

    void sendSyn() {
        if (state_ != TCPState::CLOSED)
            throw std::runtime_error("Invalid transition");
        state_ = TCPState::SYN_SENT;
    }

    void recvSynAck() {
        if (state_ != TCPState::SYN_SENT)
            throw std::runtime_error("Invalid transition");
        state_ = TCPState::ESTABLISHED;
    }

    void sendFin() {
        if (state_ != TCPState::ESTABLISHED)
            throw std::runtime_error("Invalid transition");
        state_ = TCPState::FIN_WAIT;
    }

    void close() {
        state_ = TCPState::CLOSED;
    }
};

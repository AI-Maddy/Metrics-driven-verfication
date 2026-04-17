#pragma once
// V&V Example: safety-critical state machine
// Teaches: state transition coverage, MC/DC, safe-state guarantee

enum class State { Off, On, Fault };

class MotorController {
    State state_ = State::Off;
public:
    void start() {
        if (state_ == State::Off) state_ = State::On;
    }
    void stop() { state_ = State::Off; }
    void fault() { state_ = State::Fault; } // overrides everything
    State state() const { return state_; }
};

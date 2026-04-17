#pragma once

enum class MotorState { Stopped, Running, Fault };

class MotorController {
    MotorState state_ = MotorState::Stopped;
public:
    void start() {
        if (state_ == MotorState::Stopped)
            state_ = MotorState::Running;
    }
    void stop() {
        if (state_ == MotorState::Running)
            state_ = MotorState::Stopped;
    }
    void fault() {
        state_ = MotorState::Fault;
    }
    MotorState state() const { return state_; }
};

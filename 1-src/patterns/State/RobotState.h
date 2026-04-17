// ============================================================================
// MODULE: RobotState.h
// PATTERN: State
// DOMAIN: Robotics, Automotive, Avionics
// USE CASE:
//   - Robot switches between Idle, Explore, Track, Dock behaviors.
// ============================================================================

#pragma once
#include <memory>
#include <string>

class RobotContext;

class IRobotState {
public:
    virtual ~IRobotState() = default;
    virtual void handle(RobotContext& ctx) = 0;
    virtual std::string name() const = 0;
};

class RobotContext {
    std::unique_ptr<IRobotState> state_;

public:
    explicit RobotContext(std::unique_ptr<IRobotState> s)
        : state_(std::move(s)) {}

    void setState(std::unique_ptr<IRobotState> s) {
        state_ = std::move(s);
    }

    void step() { state_->handle(*this); }
    std::string stateName() const { return state_->name(); }
};

class IdleState : public IRobotState {
public:
    void handle(RobotContext& ctx) override;
    std::string name() const override { return "Idle"; }
};

class ExploreState : public IRobotState {
public:
    void handle(RobotContext& ctx) override;
    std::string name() const override { return "Explore"; }
};

// ============================================================================
// MODULE: Command.h
// PATTERN: Command
// DOMAIN: Automotive UI, Robotics, Avionics, Medical Consoles
// USE CASE:
//   - Encapsulate actions (and undo) as objects.
// EXAMPLES:
//   - Automotive: UI actions with undo.
//   - Robotics: move commands with rollback.
// ============================================================================

#pragma once
#include <vector>
#include <memory>

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class Position {
    int x_ = 0;
public:
    void move(int dx) { x_ += dx; }
    int x() const { return x_; }
};

class MoveCommand : public ICommand {
    Position& pos_;
    int dx_;
public:
    MoveCommand(Position& p, int dx) : pos_(p), dx_(dx) {}
    void execute() override { pos_.move(dx_); }
    void undo() override { pos_.move(-dx_); }
};

class CommandHistory {
    std::vector<std::unique_ptr<ICommand>> history_;
public:
    void run(std::unique_ptr<ICommand> cmd) {
        cmd->execute();
        history_.push_back(std::move(cmd));
    }

    void undoLast() {
        if (history_.empty()) return;
        history_.back()->undo();
        history_.pop_back();
    }
};

#pragma once
#include "NonCopyable.h"

class MotorDriver : private NonCopyable {
    int id_;
public:
    explicit MotorDriver(int id) : id_(id) {}
    int id() const { return id_; }
};

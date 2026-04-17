// ============================================================================
// SYSTEM: Robotics Control Loop
// MODULES USED:
//   - DifferentialDrive (kinematics)
//   - ComplementaryFilter (sensor fusion)
//   - MotionQueue (command queue)
//   - SafetyInterlock (redundant sensor validation)
// PURPOSE:
//   - Demonstrates a full robotics control pipeline:
//       * Validate redundant sensors
//       * Fuse IMU + encoder heading
//       * Pop motion commands
//       * Update robot pose
// V&V FOCUS:
//   - End-to-end correctness
//   - Fault injection (sensor mismatch)
//   - Deterministic loop timing
// ============================================================================

#pragma once
#include "DifferentialDrive.h"
#include "ComplementaryFilter.h"
#include "MotionQueue.h"
#include "SafetyInterlock.h"

class ControlLoop {
    DifferentialDrive drive_;
    ComplementaryFilter filter_;
    MotionQueue queue_;
    SafetyInterlock interlock_;

    Pose2D pose_{0,0,0};

public:
    ControlLoop()
        : drive_(0.5f),
          queue_(1.0f, 2.0f),
          interlock_(0.1f) {}

    void pushCommand(MotionCmd c) {
        queue_.push(c);
    }

    Pose2D update(float imuYawRate, float encHeading1, float encHeading2, float dt) {
        // Safety: redundant heading sensors must agree
        if (interlock_.update(encHeading1, encHeading2) == InterlockState::SAFE)
            return pose_; // freeze motion

        float fusedHeading = filter_.update(imuYawRate, encHeading1, dt);

        MotionCmd cmd;
        if (!queue_.pop(cmd))
            cmd = {0,0}; // no command → stop

        pose_ = drive_.update(pose_, cmd.v, cmd.w, dt);
        pose_.theta = fusedHeading;
        return pose_;
    }
};

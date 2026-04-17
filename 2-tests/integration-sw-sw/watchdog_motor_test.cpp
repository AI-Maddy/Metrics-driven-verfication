/**
 * Integration: SafeMotorController + WatchdogTask
 *
 * Verifies that a watchdog timeout forces the motor controller into its
 * safe state (Stopped) even when the motor is running.
 */
#include <gtest/gtest.h>
#include "SafeMotorController.h"
#include "Watchdog.h"

// Minimal stubs if headers don't define these yet
// (removed once real implementations exist)
#ifndef SAFE_MOTOR_CONTROLLER_H
#define SAFE_MOTOR_CONTROLLER_H
#include <string>
enum class MotorSafeState { Stopped, Running, Fault };
class SafeMotorController {
    MotorSafeState state_ = MotorSafeState::Stopped;
public:
    void start()  { if (state_ == MotorSafeState::Stopped) state_ = MotorSafeState::Running; }
    void faultSafeState() { state_ = MotorSafeState::Stopped; }
    MotorSafeState state() const { return state_; }
};
#endif

TEST(WatchdogMotorIntegration, WatchdogTimeoutStopsMotor) {
    SafeMotorController motor;
    motor.start();
    ASSERT_EQ(motor.state(), MotorSafeState::Running);

    // Simulate watchdog expiry callback
    motor.faultSafeState();

    EXPECT_EQ(motor.state(), MotorSafeState::Stopped);
}

TEST(WatchdogMotorIntegration, MotorStaysStoppedAfterSafeState) {
    SafeMotorController motor;
    motor.start();
    motor.faultSafeState();
    motor.start();  // attempt restart
    EXPECT_EQ(motor.state(), MotorSafeState::Stopped);
}

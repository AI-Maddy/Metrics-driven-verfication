// ============================================================================
// TESTS: SafeMotorControllerTests.cpp
// PURPOSE:
//   - Validate all legal and illegal transitions.
//   - Validate safe-state override on fault.
//   - Provide MC/DC-friendly test cases.
// ============================================================================

#include "SafeMotorController.h"
#include <gtest/gtest.h>

TEST(SafeMotorController, StartsFromOff) {
    SafeMotorController m;
    EXPECT_EQ(m.state(), MotorState::Off);
    m.start();
    EXPECT_EQ(m.state(), MotorState::On);
}

TEST(SafeMotorController, StopFromOn) {
    SafeMotorController m;
    m.start();
    m.stop();
    EXPECT_EQ(m.state(), MotorState::Off);
}

TEST(SafeMotorController, FaultOverridesAnyState) {
    SafeMotorController m;
    m.start();
    m.fault();
    EXPECT_EQ(m.state(), MotorState::Fault);
    m.stop();   // should not leave Fault
    EXPECT_EQ(m.state(), MotorState::Fault);
    m.start();  // should not leave Fault
    EXPECT_EQ(m.state(), MotorState::Fault);
}

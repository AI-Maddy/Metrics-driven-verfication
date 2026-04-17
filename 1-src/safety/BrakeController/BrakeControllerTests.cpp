#include "BrakeController.h"
#include <gtest/gtest.h>

TEST(BrakeController, InvalidSensorTriggersEmergency) {
    BrakeController bc(0.8f);
    BrakeSensorData d{false, 0.0f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::EmergencyBrake);
}

TEST(BrakeController, HighPressureTriggersEmergency) {
    BrakeController bc(0.8f);
    BrakeSensorData d{true, 0.9f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::EmergencyBrake);
}

TEST(BrakeController, LowPressureNormalBrake) {
    BrakeController bc(0.8f);
    BrakeSensorData d{true, 0.5f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::NormalBrake);
}

TEST(BrakeController, ZeroPressureNoBrake) {
    BrakeController bc(0.8f);
    BrakeSensorData d{true, 0.0f};
    EXPECT_EQ(bc.decide(d), BrakeCommand::NoBrake);
}

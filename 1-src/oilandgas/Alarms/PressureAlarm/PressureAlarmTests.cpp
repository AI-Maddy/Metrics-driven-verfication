#include "PressureAlarm.h"
#include <gtest/gtest.h>

TEST(PressureAlarm, HysteresisWorks) {
    PressureAlarm a;
    EXPECT_EQ(a.update(4000), AlarmState::NORMAL);
    EXPECT_EQ(a.update(6000), AlarmState::ALARM);
    EXPECT_EQ(a.update(4800), AlarmState::ALARM);
    EXPECT_EQ(a.update(4400), AlarmState::NORMAL);
}

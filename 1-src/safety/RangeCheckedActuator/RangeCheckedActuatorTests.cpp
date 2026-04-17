#include "RangeCheckedActuator.h"
#include <gtest/gtest.h>

TEST(RangeCheckedActuator, WithinRange) {
    RangeCheckedActuator a(-1.0f, 1.0f);
    a.command(0.5f);
    EXPECT_FLOAT_EQ(a.current(), 0.5f);
}

TEST(RangeCheckedActuator, BelowRangeClamped) {
    RangeCheckedActuator a(-1.0f, 1.0f);
    a.command(-2.0f);
    EXPECT_FLOAT_EQ(a.current(), -1.0f);
}

TEST(RangeCheckedActuator, AboveRangeClamped) {
    RangeCheckedActuator a(-1.0f, 1.0f);
    a.command(2.0f);
    EXPECT_FLOAT_EQ(a.current(), 1.0f);
}

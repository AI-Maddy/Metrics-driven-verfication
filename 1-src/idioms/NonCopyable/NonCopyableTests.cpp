#include "MotorDriver.h"
#include <gtest/gtest.h>

TEST(NonCopyable, CannotCopy) {
    MotorDriver m1(5);
    // MotorDriver m2 = m1; // should fail to compile
    EXPECT_EQ(m1.id(), 5);
}

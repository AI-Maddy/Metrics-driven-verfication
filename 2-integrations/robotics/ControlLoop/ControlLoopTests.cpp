#include "ControlLoop.h"
#include <gtest/gtest.h>

TEST(ControlLoop, FreezesOnSensorMismatch) {
    ControlLoop c;
    c.pushCommand({1,0});
    Pose2D p = c.update(0, 1.0f, 2.0f, 0.1f);
    EXPECT_NEAR(p.x, 0.0f, 1e-3);
}

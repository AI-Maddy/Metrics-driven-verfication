#include "DifferentialDrive.h"
#include <gtest/gtest.h>

TEST(DifferentialDrive, StraightMotion) {
    DifferentialDrive d(0.5f);
    Pose2D p{0,0,0};
    auto out = d.update(p, 1, 1, 1.0f);
    EXPECT_NEAR(out.x, 1.0f, 1e-3);
    EXPECT_NEAR(out.y, 0.0f, 1e-3);
}

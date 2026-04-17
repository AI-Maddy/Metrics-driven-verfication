#include "MotionQueue.h"
#include <gtest/gtest.h>

TEST(MotionQueue, EnforcesLimits) {
    MotionQueue q(1.0f, 2.0f);
    q.push({5.0f, 10.0f});
    MotionCmd c;
    q.pop(c);
    EXPECT_NEAR(c.v, 1.0f, 1e-3);
    EXPECT_NEAR(c.w, 2.0f, 1e-3);
}

#include "PID.h"
#include <gtest/gtest.h>

TEST(PID, ProducesOutput) {
    PID pid(1.0f, 0.1f, 0.01f, -10, 10);
    float out = pid.update(100, 90, 1.0f);
    EXPECT_NEAR(out, 10.0f, 1e-3); // clamped
}

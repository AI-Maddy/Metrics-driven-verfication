#include "SpeedFilter.h"
#include <gtest/gtest.h>

TEST(SpeedFilter, RejectsImplausibleJump) {
    SpeedFilter f;
    f.update(10, 0.1f);
    float out = f.update(200, 0.1f);
    EXPECT_NEAR(out, 10, 0.01);
}

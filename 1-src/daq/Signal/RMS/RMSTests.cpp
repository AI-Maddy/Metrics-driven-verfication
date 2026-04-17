#include "RMS.h"
#include <gtest/gtest.h>

TEST(RMS, ConstantSignal) {
    RMS r(4);
    r.update(2);
    r.update(2);
    r.update(2);
    float out = r.update(2);
    EXPECT_NEAR(out, 2.0f, 1e-3);
}

#include "PressureValidator.h"
#include <gtest/gtest.h>

TEST(PressureValidator, RejectsSpike) {
    PressureValidator v;
    v.validate(1000, 1.0f);
    EXPECT_FALSE(v.validate(9000, 0.1f));
}

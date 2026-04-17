#include "SensorFusion.h"
#include <gtest/gtest.h>

TEST(SensorFusion, NormalFusion) {
    SensorFusion f(0.5f);
    EXPECT_FLOAT_EQ(f.fuse(10.0f, 10.2f), 10.1f);
}

TEST(SensorFusion, DetectsDivergence) {
    SensorFusion f(0.5f);
    EXPECT_THROW(f.fuse(10.0f, 12.0f), std::runtime_error);
}

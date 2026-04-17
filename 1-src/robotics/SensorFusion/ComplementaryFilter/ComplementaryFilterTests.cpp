#include "ComplementaryFilter.h"
#include <gtest/gtest.h>

TEST(ComplementaryFilter, BlendsIMUAndEncoder) {
    ComplementaryFilter f;
    float h = f.update(1.0f, 0.0f, 1.0f);
    EXPECT_NEAR(h, 0.98f, 1e-3);
}

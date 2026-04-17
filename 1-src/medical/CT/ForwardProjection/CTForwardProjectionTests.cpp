#include "CTForwardProjection.h"
#include <gtest/gtest.h>

TEST(CTForwardProjection, SimpleRay) {
    std::vector<std::vector<float>> img = {
        {1,1,1},
        {1,1,1},
        {1,1,1}
    };
    float s = CTForwardProjection::project(img, 0,0,1,0,3);
    EXPECT_FLOAT_EQ(s, 3.0f);
}

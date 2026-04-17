#include "KSpaceFilter.h"
#include <gtest/gtest.h>

TEST(KSpaceFilter, ZeroesOutsideCutoff) {
    std::vector<std::vector<float>> k = {
        {1,1,1},
        {1,1,1},
        {1,1,1}
    };
    KSpaceFilter::lowPass(k, 0.1f);
    EXPECT_FLOAT_EQ(k[1][1], 1.0f);
    EXPECT_FLOAT_EQ(k[0][0], 0.0f);
}

#include "FilterStrategy.h"
#include <gtest/gtest.h>

TEST(Strategy, LowPassFilterChangesData) {
    std::vector<float> d{1, 3};
    FilterContext ctx(std::make_unique<LowPassFilter>());
    ctx.run(d);
    EXPECT_FLOAT_EQ(d[1], 2.0f);
}

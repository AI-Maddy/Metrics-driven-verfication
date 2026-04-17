#include "ZeroCost.h"
#include <gtest/gtest.h>

TEST(ZeroCost, CompileTimeEvaluation) {
    constexpr int x = add(3, 4);
    EXPECT_EQ(x, 7);
}

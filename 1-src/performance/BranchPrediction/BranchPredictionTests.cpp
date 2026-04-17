#include "BranchPrediction.h"
#include <gtest/gtest.h>

TEST(BranchPrediction, CountsPositives) {
    std::vector<int> v = {1, -1, 2, -3, 4};
    EXPECT_EQ(BranchPrediction::countPositives(v), 3);
}

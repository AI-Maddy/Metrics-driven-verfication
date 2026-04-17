#include "ParallelSum.h"
#include <gtest/gtest.h>

TEST(ParallelSum, MatchesSequential) {
    std::vector<int> v(1000, 1);
    int seq = std::accumulate(v.begin(), v.end(), 0);
    int par = ParallelSum::compute(v);
    EXPECT_EQ(seq, par);
}

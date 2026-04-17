#include "TMRVoter.h"
#include <gtest/gtest.h>

TEST(TMRVoter, MajorityA) {
    TMRVoter v;
    EXPECT_EQ(v.vote(10, 10, 5), 10);
}

TEST(TMRVoter, MajorityB) {
    TMRVoter v;
    EXPECT_EQ(v.vote(3, 7, 7), 7);
}

TEST(TMRVoter, DetectsTotalDivergence) {
    TMRVoter v;
    EXPECT_THROW(v.vote(1, 2, 3), std::runtime_error);
}

#include "TMRVoter.h"
#include <gtest/gtest.h>

TEST(TMRVoter, MasksSingleFault) {
    EXPECT_FLOAT_EQ(TMRVoter::vote(10, 10, 999), 10);
}

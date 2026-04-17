#include "TimestampCorrector.h"
#include <gtest/gtest.h>

TEST(TimestampCorrector, ClampsBackwards) {
    TimestampCorrector c;
    EXPECT_EQ(c.correct(100), 100);
    EXPECT_EQ(c.correct(90), 100);
}

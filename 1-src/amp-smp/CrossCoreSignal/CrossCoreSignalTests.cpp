#include "CrossCoreSignal.h"
#include <gtest/gtest.h>

TEST(CrossCoreSignal, SignalAndClear) {
    CrossCoreSignal s;
    s.signal();
    EXPECT_TRUE(s.checkAndClear());
    EXPECT_FALSE(s.checkAndClear());
}

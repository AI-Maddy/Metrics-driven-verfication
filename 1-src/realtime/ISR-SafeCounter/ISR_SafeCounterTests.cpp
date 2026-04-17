#include "ISR_SafeCounter.h"
#include <gtest/gtest.h>

TEST(ISRSafeCounter, BasicIncrement) {
    ISR_SafeCounter c;
    c.isr();
    c.isr();
    EXPECT_EQ(c.value(), 2);
}

#include "TimingFaultInjector.h"
#include <gtest/gtest.h>

TEST(TimingFaultInjector, FreezeWorks) {
    TimingFaultInjector f;
    f.setFault(TimingFaultType::FREEZE);
    EXPECT_EQ(f.apply(0.1f), 0.0f);
}

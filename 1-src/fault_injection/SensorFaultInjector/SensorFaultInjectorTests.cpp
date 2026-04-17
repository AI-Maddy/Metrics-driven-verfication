#include "SensorFaultInjector.h"
#include <gtest/gtest.h>

TEST(SensorFaultInjector, StuckAtWorks) {
    SensorFaultInjector f;
    f.setFault(SensorFaultType::STUCK_AT, 5.0f);
    EXPECT_EQ(f.apply(100, 0.1f), 5.0f);
}

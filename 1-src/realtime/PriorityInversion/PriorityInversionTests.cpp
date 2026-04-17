#include "PriorityInversionDetector.h"
#include <gtest/gtest.h>
#include <thread>

TEST(PriorityInversion, DetectsLongHold) {
    PriorityInversionDetector d(std::chrono::milliseconds(10));
    d.onLock();
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    EXPECT_TRUE(d.onUnlock());
}

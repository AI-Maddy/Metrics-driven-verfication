#include "DeadlineMonitor.h"
#include <gtest/gtest.h>
#include <thread>

TEST(DeadlineMonitor, DetectsMiss) {
    DeadlineMonitor m(std::chrono::milliseconds(10));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    EXPECT_FALSE(m.check());
}

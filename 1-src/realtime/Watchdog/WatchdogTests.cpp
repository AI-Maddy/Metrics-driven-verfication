#include "Watchdog.h"
#include <gtest/gtest.h>
#include <thread>

TEST(Watchdog, ExpiresIfNotKicked) {
    Watchdog w(std::chrono::milliseconds(10));
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    EXPECT_TRUE(w.expired());
}

#include "ThreadSafeCounter.h"
#include <gtest/gtest.h>
#include <thread>
#include <vector>

TEST(ThreadSafeCounter, MultiThreadedIncrement) {
    ThreadSafeCounter c;
    std::vector<std::thread> threads;

    for (int i = 0; i < 100; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 1000; ++j)
                c.increment();
        });
    }

    for (auto& t : threads) t.join();

    EXPECT_EQ(c.get(), 100 * 1000);
}

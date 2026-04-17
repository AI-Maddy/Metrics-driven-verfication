#include <gtest/gtest.h>
#include <thread>
#include "Singleton.h"

TEST(Singleton, SameInstanceReturned) {
    Singleton& a = Singleton::instance();
    Singleton& b = Singleton::instance();
    EXPECT_EQ(&a, &b);
}

TEST(Singleton, ValuePersistsAcrossCalls) {
    Singleton::instance().setValue(42);
    EXPECT_EQ(Singleton::instance().getValue(), 42);
}

TEST(Singleton, CopyConstructorDeleted) {
    static_assert(!std::is_copy_constructible_v<Singleton>,
                  "Singleton must not be copy-constructible");
}

TEST(Singleton, ThreadSafeInit) {
    // Multiple threads calling instance() concurrently must all get same address.
    const Singleton* ptrs[8] = {};
    std::thread threads[8];
    for (int i = 0; i < 8; ++i)
        threads[i] = std::thread([&ptrs, i]{ ptrs[i] = &Singleton::instance(); });
    for (auto& t : threads) t.join();
    for (int i = 1; i < 8; ++i)
        EXPECT_EQ(ptrs[0], ptrs[i]);
}

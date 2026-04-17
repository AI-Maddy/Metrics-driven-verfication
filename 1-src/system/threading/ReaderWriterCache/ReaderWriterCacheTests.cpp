#include "ReaderWriterCache.h"
#include <gtest/gtest.h>
#include <thread>

TEST(ReaderWriterCache, ConcurrentReadsAndWrites) {
    ReaderWriterCache c;

    std::thread writer([&] {
        for (int i = 0; i < 1000; ++i)
            c.write(i, i * 2);
    });

    std::thread reader([&] {
        for (int i = 0; i < 1000; ++i)
            c.read(i);
    });

    writer.join();
    reader.join();

    EXPECT_EQ(c.read(10), 20);
}

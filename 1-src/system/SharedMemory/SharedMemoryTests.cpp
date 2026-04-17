#include "SharedMemory.h"
#include <gtest/gtest.h>

TEST(SharedMemory, WritesAndReads) {
    SharedMemory shm("/test_shm", 64);
    char* p = static_cast<char*>(shm.data());
    p[0] = 'A';
    EXPECT_EQ(p[0], 'A');
}

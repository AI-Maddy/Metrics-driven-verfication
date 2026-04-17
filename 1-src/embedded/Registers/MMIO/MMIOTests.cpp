#include "MMIO.h"
#include <gtest/gtest.h>

TEST(MMIO, ReadWriteWorks) {
    uint32_t mem[4] = {0};
    MMIO r(mem);

    r.write(2, 123);
    EXPECT_EQ(r.read(2), 123);
}

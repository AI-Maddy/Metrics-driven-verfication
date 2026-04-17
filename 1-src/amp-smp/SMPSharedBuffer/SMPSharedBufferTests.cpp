#include "SMPSharedBuffer.h"
#include <gtest/gtest.h>

TEST(SMPSharedBuffer, BasicReadWrite) {
    SMPSharedBuffer b;
    b.write(42);
    EXPECT_EQ(b.read(), 42);
}

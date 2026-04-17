#include "GPIO.h"
#include <gtest/gtest.h>

TEST(GPIO, WritesAndReads) {
    GPIO g;
    g.write(5, true);
    EXPECT_TRUE(g.read(5));
}

#include "FlowCounter.h"
#include <gtest/gtest.h>

TEST(FlowCounter, DebouncesCorrectly) {
    FlowCounter c;
    c.update(true);
    c.update(true);  // bounce
    c.update(false);
    EXPECT_EQ(c.count(), 1);
}

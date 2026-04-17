#include "CancellationToken.h"
#include <gtest/gtest.h>

TEST(CancellationToken, Cancels) {
    CancellationToken t;
    EXPECT_FALSE(t.isCancelled());
    t.requestCancel();
    EXPECT_TRUE(t.isCancelled());
}

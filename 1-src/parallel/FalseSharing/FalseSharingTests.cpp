// NOTE: This test does NOT measure performance in CI.
// It simply verifies the code compiles and structures exist.

#include "FalseSharing.h"
#include <gtest/gtest.h>

TEST(FalseSharing, StructuresExist) {
    FalseSharingBad bad{0, 0};
    FalseSharingGood good{{0}, {0}};
    SUCCEED();
}

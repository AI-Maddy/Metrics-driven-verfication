#include "IntegerOverflow.h"
#include <gtest/gtest.h>

TEST(IntegerOverflow, StaticAnalysisShouldWarn) {
    IntegerOverflow io;
    EXPECT_EQ(io.dangerous(1, 2), 2); // safe case
}

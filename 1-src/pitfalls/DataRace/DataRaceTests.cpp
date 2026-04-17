// NOTE: We DO NOT assert correctness because the result is nondeterministic.
// The purpose is to demonstrate that TSAN should flag a race.

#include "DataRace.h"
#include <gtest/gtest.h>

TEST(DataRace, ThreadSanitizerShouldWarn) {
    DataRace d;
    d.run();
    SUCCEED(); // correctness cannot be asserted
}

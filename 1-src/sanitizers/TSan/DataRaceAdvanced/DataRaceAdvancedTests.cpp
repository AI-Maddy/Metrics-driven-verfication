#include "DataRaceAdvanced.h"
#include <gtest/gtest.h>

TEST(DataRaceAdvanced, TSanShouldWarn) {
    DataRaceAdvanced d;
    d.run();
    SUCCEED(); // correctness cannot be asserted
}

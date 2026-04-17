#include "HeapOverflow.h"
#include <gtest/gtest.h>

TEST(HeapOverflow, StaticAnalysisShouldWarn) {
    HeapOverflow h;
    SUCCEED(); // never call h.dangerous()
}

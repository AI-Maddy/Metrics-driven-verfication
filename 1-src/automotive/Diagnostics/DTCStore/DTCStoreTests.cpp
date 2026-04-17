#include "DTCStore.h"
#include <gtest/gtest.h>

TEST(DTCStore, StoresUniqueCodes) {
    DTCStore s;
    s.add(0x1234);
    s.add(0x1234);
    EXPECT_EQ(s.list().size(), 1);
}

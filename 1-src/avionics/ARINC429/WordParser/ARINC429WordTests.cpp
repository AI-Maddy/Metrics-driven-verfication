#include "ARINC429Word.h"
#include <gtest/gtest.h>

TEST(ARINC429, ParsesLabel) {
    uint32_t w = 0x000000AA; // label = 0xAA
    auto out = ARINC429Parser::parse(w);
    EXPECT_EQ(out.label, 0xAA);
}

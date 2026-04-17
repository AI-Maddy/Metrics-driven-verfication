#include "VariantCommand.h"
#include <gtest/gtest.h>

TEST(VariantCommand, ProcessesMove) {
    CommandProcessor p;
    EXPECT_EQ(p.process(Move{10}), "Move 10");
}

TEST(VariantCommand, ProcessesRotate) {
    CommandProcessor p;
    EXPECT_EQ(p.process(Rotate{90}), "Rotate 90");
}

TEST(VariantCommand, ProcessesStop) {
    CommandProcessor p;
    EXPECT_EQ(p.process(Stop{}), "Stop");
}

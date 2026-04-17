#include "LaneDeparture.h"
#include <gtest/gtest.h>

TEST(LaneDeparture, HysteresisWorks) {
    LaneDeparture ld;
    EXPECT_EQ(ld.update(0.2f), LaneState::CENTERED);
    EXPECT_EQ(ld.update(0.5f), LaneState::WARNING);
    EXPECT_EQ(ld.update(0.35f), LaneState::WARNING); // hysteresis
    EXPECT_EQ(ld.update(0.1f), LaneState::CENTERED);
}

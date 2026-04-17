#include "FlightModeAnnunciator.h"
#include <gtest/gtest.h>

TEST(FlightModeAnnunciator, NormalFlow) {
    FlightModeAnnunciator f;
    f.toStandby();
    f.toCommand();
    EXPECT_EQ(f.mode(), FlightMode::CMD);
}

TEST(FlightModeAnnunciator, FailOverrides) {
    FlightModeAnnunciator f;
    f.fail();
    EXPECT_EQ(f.mode(), FlightMode::FAIL);
}

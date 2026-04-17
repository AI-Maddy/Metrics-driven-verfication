#include "RobotState.h"
#include <gtest/gtest.h>

TEST(StatePattern, TransitionsFromIdleToExplore) {
    RobotContext ctx(std::make_unique<IdleState>());
    EXPECT_EQ(ctx.stateName(), "Idle");
    ctx.step();
    EXPECT_EQ(ctx.stateName(), "Explore");
}

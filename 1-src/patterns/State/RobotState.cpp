#include "RobotState.h"

void IdleState::handle(RobotContext& ctx) {
    ctx.setState(std::make_unique<ExploreState>());
}

void ExploreState::handle(RobotContext& ctx) {
    // For demo, stay in Explore
    (void)ctx;
}

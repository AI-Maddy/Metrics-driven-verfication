#include "SelfHealingFSM.h"
#include <gtest/gtest.h>

TEST(SelfHealingFSM, EscalatesToFault) {
    SelfHealingFSM fsm(3);
    fsm.faultDetected();
    fsm.tick();
    fsm.tick();
    fsm.tick();
    EXPECT_EQ(fsm.state(), SHState::Fault);
}

TEST(SelfHealingFSM, StartsRecovery) {
    SelfHealingFSM fsm(3);
    fsm.faultDetected();
    EXPECT_EQ(fsm.state(), SHState::Recovering);
}

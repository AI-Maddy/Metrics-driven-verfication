#include "TableDrivenFSM.h"
#include <gtest/gtest.h>

TEST(TableDrivenFSM, NormalTransitions) {
    TableDrivenFSM f;
    f.handle(FSMEvent::Start);
    EXPECT_EQ(f.state(), FSMState::Running);
    f.handle(FSMEvent::Stop);
    EXPECT_EQ(f.state(), FSMState::Idle);
}

TEST(TableDrivenFSM, FaultOverrides) {
    TableDrivenFSM f;
    f.handle(FSMEvent::Fault);
    EXPECT_EQ(f.state(), FSMState::Error);
    f.handle(FSMEvent::Start);
    EXPECT_EQ(f.state(), FSMState::Error);
}

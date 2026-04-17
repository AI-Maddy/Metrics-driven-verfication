#include "TCPStateMachine.h"
#include <gtest/gtest.h>

TEST(TCPStateMachine, NormalHandshake) {
    TCPStateMachine m;
    m.sendSyn();
    m.recvSynAck();
    EXPECT_EQ(m.state(), TCPState::ESTABLISHED);
}

TEST(TCPStateMachine, InvalidTransitionThrows) {
    TCPStateMachine m;
    EXPECT_THROW(m.recvSynAck(), std::runtime_error);
}

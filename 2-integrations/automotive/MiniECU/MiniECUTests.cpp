#include "MiniECU.h"
#include <gtest/gtest.h>

TEST(MiniECU, StoresDTCOnPedalMismatch) {
    MiniECU ecu;
    ecu.validatePedal(0.1f, 0.5f);
    EXPECT_EQ(ecu.dtcs().size(), 1);
}

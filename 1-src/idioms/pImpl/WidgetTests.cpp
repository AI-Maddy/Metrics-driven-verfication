#include "Widget.h"
#include <gtest/gtest.h>

TEST(pImpl, StoresName) {
    Widget w;
    w.setName("EngineControl");
    EXPECT_EQ(w.name(), "EngineControl");
}

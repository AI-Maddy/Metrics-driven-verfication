#include "Command.h"
#include <gtest/gtest.h>

TEST(CommandPattern, ExecuteAndUndo) {
    Position p;
    CommandHistory h;

    h.run(std::make_unique<MoveCommand>(p, 5));
    EXPECT_EQ(p.x(), 5);

    h.undoLast();
    EXPECT_EQ(p.x(), 0);
}

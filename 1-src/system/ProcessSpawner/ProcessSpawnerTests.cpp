#include "ProcessSpawner.h"
#include <gtest/gtest.h>

TEST(ProcessSpawner, RunsEcho) {
    int status = ProcessSpawner::run("true");
    EXPECT_EQ(status, 0);
}

#include "PrimaryBackup.h"
#include <gtest/gtest.h>

TEST(PrimaryBackup, PrimarySuccess) {
    PrimaryBackup pb;
    EXPECT_EQ(pb.compute(5), 10);
}

TEST(PrimaryBackup, PrimaryFailsBackupUsed) {
    PrimaryBackup pb;
    EXPECT_EQ(pb.compute(-1), 9); // backup: -1 + 10
}

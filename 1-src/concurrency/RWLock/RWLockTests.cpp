#include "RWLock.h"
#include <gtest/gtest.h>

TEST(RWLock, BasicReadWrite) {
    RWLock rw;
    rw.lockRead();
    rw.unlockRead();
    rw.lockWrite();
    rw.unlockWrite();
    SUCCEED();
}

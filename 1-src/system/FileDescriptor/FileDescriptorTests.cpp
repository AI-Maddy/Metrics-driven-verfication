#include "FileDescriptor.h"
#include <gtest/gtest.h>
#include <fcntl.h>

TEST(FileDescriptor, OpensAndCloses) {
    int fd = ::open("test_fd.txt", O_CREAT | O_WRONLY, 0644);
    FileDescriptor f(fd);
    EXPECT_GE(f.get(), 0);
}

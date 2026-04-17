#include "MatrixMultiply.h"
#include <gtest/gtest.h>

TEST(MatrixMultiply, SmallMatrixCorrectness) {
    std::vector<std::vector<float>> A = {{1, 2}, {3, 4}};
    std::vector<std::vector<float>> B = {{5, 6}, {7, 8}};

    auto C = MatrixMultiply::multiply(A, B);

    EXPECT_FLOAT_EQ(C[0][0], 19);
    EXPECT_FLOAT_EQ(C[0][1], 22);
    EXPECT_FLOAT_EQ(C[1][0], 43);
    EXPECT_FLOAT_EQ(C[1][1], 50);
}

#include <gtest/gtest.h>

#include "linalg/matrix.h"

template <typename T>
struct MatrixTest : public ::testing::Test {};

using MatrixTypes = ::testing::Types<int, float>;

TYPED_TEST_SUITE(MatrixTest, MatrixTypes);

TYPED_TEST(MatrixTest, ctor)
{
    Matrix<TypeParam, 2, 3> m
    {
        {1, 2, 3},
        {4, 5, 6}
    };

    EXPECT_EQ(m(0, 0), 1);
    EXPECT_EQ(m(0, 1), 2);
    EXPECT_EQ(m(0, 2), 3);
    EXPECT_EQ(m(1, 0), 4);
    EXPECT_EQ(m(1, 1), 5);
    EXPECT_EQ(m(1, 2), 6);
}
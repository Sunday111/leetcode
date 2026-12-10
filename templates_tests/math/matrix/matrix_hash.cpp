#include "math/matrix/matrix_hash.hpp"

#include <gtest/gtest.h>

#include <unordered_set>

TEST(Matrix, HashRectangularKeys)
{
    using Key = Mat<u32, 2, 3>;
    const Key a{{{1, 2, 3}, {4, 5, 6}}};
    auto b = a;
    b.rows[1][2] = 7;
    std::unordered_set<Key, MatrixHash> keys{a, b};
    EXPECT_TRUE(keys.contains(a));
    EXPECT_TRUE(keys.contains(b));
    EXPECT_EQ(keys.size(), 2u);
    EXPECT_EQ(MatrixHash{}(a), MatrixHash{}(Key{a}));
}

TEST(Matrix, HashEqualVectors)
{
    const Mat<double, 2, 1> a{0.0, 2.0}, b{-0.0, 2.0};
    EXPECT_EQ(MatrixHash{}(a), MatrixHash{}(b));
    const Mat<u32, 1, 2> row{1, 2};
    EXPECT_EQ(MatrixHash{}(row), MatrixHash{}(Mat{1u, 2u}));
}

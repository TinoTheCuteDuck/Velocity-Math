#include "math/matrices/mat2.hpp"
#include "math/vectors/vector2.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

TEST(Mat2Constructors, Constructors) {
    EXPECT_EQ(Mat2(), Mat2(1, 0, 0, 1));
    EXPECT_EQ(Mat2(2), Mat2(2, 0, 0, 2));
    EXPECT_EQ(Mat2(Vector2(1, 0), Vector2(0, 1)), Mat2(1, 0, 0, 1));
    EXPECT_EQ(Mat2(1, 0, 0, 1), Mat2(1, 0, 0, 1));

    float array[4] = {1, 0, 0, 1};
    EXPECT_EQ(Mat2(array), Mat2(1, 0, 0, 1));
}

TEST(Mat2StaticConstants, Constants) {
    EXPECT_EQ(Mat2::zero, Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2::identity, Mat2(1, 0, 0, 1));
}

TEST(Mat2Operators, Addition) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) + Mat2(5, 6, 7, 8), Mat2(6, 8, 10, 12));
    EXPECT_EQ(Mat2(0, 0, 0, 0) + Mat2(0, 0, 0, 0), Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) + Mat2(-5, -6, 7, 8), Mat2(-6, -8, 4, 4));

    Mat2 a(1, 2, 3, 4);
    a += Mat2(5, 6, 7, 8);
    EXPECT_EQ(a, Mat2(6, 8, 10, 12));

    Mat2 b(0, 0, 0, 0);
    b += Mat2(0, 0, 0, 0);
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(-1, -2, -3, -4);
    c += Mat2(-5, -6, 7, 8);
    EXPECT_EQ(c, Mat2(-6, -8, 4, 4));
}

TEST(Mat2Operators, Subtraction) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) - Mat2(5, 6, 7, 8), Mat2(-4, -4, -4, -4));
    EXPECT_EQ(Mat2(0, 0, 0, 0) - Mat2(0, 0, 0, 0), Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) - Mat2(-5, -6, 7, 8), Mat2(4, 4, -10, -12));

    Mat2 a(1, 2, 3, 4);
    a -= Mat2(5, 6, 7, 8);
    EXPECT_EQ(a, Mat2(-4, -4, -4, -4));

    Mat2 b(0, 0, 0, 0);
    b -= Mat2(0, 0, 0, 0);
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(-1, -2, -3, -4);
    c -= Mat2(-5, -6, 7, 8);
    EXPECT_EQ(c, Mat2(4, 4, -10, -12));
}

TEST(Mat2Operators, Multiplication) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) * Mat2(5, 6, 7, 8), Mat2(23, 34, 31, 46));
    EXPECT_NE(Mat2(5, 6, 7, 8) * Mat2(1, 2, 3, 4), Mat2(23, 34, 31, 46));
    EXPECT_EQ(Mat2(0, 0, 0, 0) * Mat2(0, 0, 0, 0), Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) * Mat2(-5, -6, 7, 8), Mat2(23, 34, -31, -46));

    Mat2 a(1, 2, 3, 4);
    a *= Mat2(5, 6, 7, 8);
    EXPECT_EQ(a, Mat2(23, 34, 31, 46));

    Mat2 b(0, 0, 0, 0);
    b *= Mat2(0, 0, 0, 0);
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(-1, -2, -3, -4);
    c *= Mat2(-5, -6, 7, 8);
    EXPECT_EQ(c, Mat2(23, 34, -31, -46));
}

TEST(Mat2ScalarOperators, Addition) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) + 2.0f, Mat2(3, 4, 5, 6));
    EXPECT_EQ(Mat2(0, 0, 0, 0) + 0.0f, Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) + -2.0f, Mat2(-3, -4, -5, -6));

    Mat2 a(1, 2, 3, 4);
    a += 2.0f;
    EXPECT_EQ(a, Mat2(3, 4, 5, 6));

    Mat2 b(0, 0, 0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(-1, -2, -3, -4);
    c += -2.0f;
    EXPECT_EQ(c, Mat2(-3, -4, -5, -6));
}

TEST(Mat2ScalarOperators, Subtraction) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) - 2.0f, Mat2(-1, 0, 1, 2));
    EXPECT_EQ(Mat2(0, 0, 0, 0) - 0.0f, Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) - -2.0f, Mat2(1, 0, -1, -2));

    Mat2 a(1, 2, 3, 4);
    a -= 2.0f;
    EXPECT_EQ(a, Mat2(-1, 0, 1, 2));

    Mat2 b(0, 0, 0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(-1, -2, -3, -4);
    c -= -2.0f;
    EXPECT_EQ(c, Mat2(1, 0, -1, -2));
}

TEST(Mat2ScalarOperators, Multiplication) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) * 2.0f, Mat2(2, 4, 6, 8));
    EXPECT_EQ(Mat2(0, 0, 0, 0) * 0.0f, Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) * -2.0f, Mat2(2, 4, 6, 8));

    Mat2 a(1, 2, 3, 4);
    a *= 2.0f;
    EXPECT_EQ(a, Mat2(2, 4, 6, 8));

    Mat2 b(0, 0, 0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(-1, -2, -3, -4);
    c *= -2.0f;
    EXPECT_EQ(c, Mat2(2, 4, 6, 8));
}

TEST(Mat2ScalarOperators, Division) {
    EXPECT_EQ(Mat2(1, 2, 3, 4) / 2.0f, Mat2(0.5f, 1, 1.5f, 2.0f));
    EXPECT_EQ(Mat2(-1, -2, -3, -4) / -2.0f, Mat2(0.5f, 1, 1.5f, 2.0f));

    Mat2 a(1, 2, 3, 4);
    a /= 2.0f;
    EXPECT_EQ(a, Mat2(0.5f, 1, 1.5f, 2.0f));

    Mat2 b(-1, -2, -3, -4);
    b /= -2.0f;
    EXPECT_EQ(b, Mat2(0.5f, 1, 1.5f, 2.0f));

    Mat2 c(1, 2, 3, 4);
    EXPECT_THROW(c / 0.0f, std::runtime_error);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
}

TEST(Mat2VectorOperator, Multiplication) {
    EXPECT_EQ(Mat2(0, 1, -1, 0) * Vector2(1, 0), Vector2(0, 1));
    EXPECT_EQ(Mat2(1, 1, -1, 1) * Vector2(1, 0), Vector2(1, 1));
    EXPECT_EQ(Mat2(0, 1, -1, 0) * Vector2(0, 0), Vector2(0, 0));
    EXPECT_EQ(Mat2(1, 0, 0, 1) * Vector2(1, 0), Vector2(1, 0));
}

TEST(Mat2TernaryOperator, Ternary) {
    EXPECT_EQ(-Mat2(1, 2, 3, 4), Mat2(-1, -2, -3, -4));
    EXPECT_EQ(-Mat2(0, 0, 0, 0), Mat2(0, 0, 0, 0));
    EXPECT_EQ(-Mat2(-1, -2, 3, 4), Mat2(1, 2, -3, -4));
}

TEST(Mat2SubscriptOperators, Subscript) {
    Mat2 a(1, 2, 3, 4);
    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(a[1][0], 3);
    a[0][1] += 2;
    a[1][1] += 4;
    EXPECT_EQ(a[0][1], 4);
    EXPECT_EQ(a[1][1], 8);

    Mat2 b(0, 0, 0, 0);
    EXPECT_EQ(b[0][1], 0);

    Mat2 c(-1, -2, -3, -4);
    EXPECT_EQ(c[0][0], -1);
    EXPECT_EQ(c[1][1], -4);

    EXPECT_THROW(float d = a[-1][0], std::runtime_error);
    EXPECT_THROW(float d = a[2][0], std::runtime_error);
}

TEST(Mat2SubscriptOperators, ConstSubscript) {
    const Mat2 a(1, 2, 3, 4);
    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(a[1][0], 3);

    const Mat2 b(0, 0, 0, 0);
    EXPECT_EQ(b[0][1], 0);

    const Mat2 c(-1, -2, -3, -4);
    EXPECT_EQ(c[0][0], -1);
    EXPECT_EQ(c[1][1], -4);

    EXPECT_THROW(float d = a[-1][0], std::runtime_error);
    EXPECT_THROW(float d = a[2][0], std::runtime_error);
}

TEST(Mat2OstreamOperator, Ostream) {
    Mat2 a(1, 2, 3, 4);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "[1, 3]\n[2, 4]\n");

    Mat2 b(0, 0, 0, 0);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "[0, 0]\n[0, 0]\n");

    Mat2 c(-1, -2, -1e-7, -4);
    std::ostringstream cOS{};
    cOS << c;
    EXPECT_EQ(cOS.str(), "[-1, 0]\n[-2, -4]\n");
}

TEST(Mat2MemberMethods, Column) {
    EXPECT_EQ(Mat2(1, 2, 3, 4).column(0), Vector2(1, 2));
    EXPECT_EQ(Mat2(0, 0, 0, 0).column(0), Vector2(0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, 4).column(1), Vector2(-3, 4));

    EXPECT_THROW(Vector2 d = Mat2(1, 2, 3, 4).column(-1), std::runtime_error);
    EXPECT_THROW(Vector2 d = Mat2(1, 2, 3, 4).column(2), std::runtime_error);
}

TEST(Mat2MemberMethods, Row) {
    EXPECT_EQ(Mat2(1, 2, 3, 4).row(0), Vector2(1, 3));
    EXPECT_EQ(Mat2(0, 0, 0, 0).row(0), Vector2(0, 0));
    EXPECT_EQ(Mat2(-1, -2, -3, 4).row(1), Vector2(-2, 4));

    EXPECT_THROW(Vector2 d = Mat2(1, 2, 3, 4).row(-1), std::runtime_error);
    EXPECT_THROW(Vector2 d = Mat2(1, 2, 3, 4).row(2), std::runtime_error);
}

TEST(Mat2MemberMethods, Determinant) {
    EXPECT_EQ(Mat2(1, 2, 3, 4).determinant(), -2);
    EXPECT_EQ(Mat2(0, 0, 0, 0).determinant(), 0);
    EXPECT_EQ(Mat2(-1, -2, 3, 4).determinant(), 2);
}

TEST(Mat2MemberMethods, Transpose) {
    EXPECT_EQ(Mat2(1, 2, 3, 4).transpose(), Mat2(1, 3, 2, 4));
    EXPECT_EQ(Mat2(0, 0, 0, 0).transpose(), Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2(1, -2, 3, -4).transpose(), Mat2(1, 3, -2, -4));
}

TEST(Mat2MemberMethods, Transposed) {
    Mat2 a(1, 2, 3, 4);
    EXPECT_EQ(a.transposed(), Mat2(1, 3, 2, 4));
    EXPECT_EQ(a, Mat2(1, 2, 3, 4));

    Mat2 b(0, 0, 0, 0);
    EXPECT_EQ(b.transposed(), Mat2(0, 0, 0, 0));
    EXPECT_EQ(b, Mat2(0, 0, 0, 0));

    Mat2 c(1, -2, 3, -4);
    EXPECT_EQ(c.transposed(), Mat2(1, 3, -2, -4));
    EXPECT_EQ(c, Mat2(1, -2, 3, -4));
}

TEST(Mat2MemberMethods, Invert) {
    Mat2 a(1, 2, 3, 4);
    Mat2 aInv = a;
    aInv.invert();
    EXPECT_EQ(a * aInv, Mat2(1, 0, 0, 1));
    EXPECT_EQ(aInv * a, Mat2(1, 0, 0, 1));

    Mat2 b(1, -2, 3, -4);
    Mat2 bInv = b;
    bInv.invert();
    EXPECT_EQ(b * bInv, Mat2(1, 0, 0, 1));
    EXPECT_EQ(bInv * b, Mat2(1, 0, 0, 1));

    Mat2 c(0, 0, 0, 0);
    EXPECT_THROW(c.invert(), std::runtime_error);

    Mat2 singular(1, 2, 2, 4);
    EXPECT_THROW(Mat2 d = singular.inverse(), std::runtime_error);
}

TEST(Mat2MemberMethods, Inverse) {
    Mat2 a(1, 2, 3, 4);
    EXPECT_EQ(a * a.inverse(), Mat2(1, 0, 0, 1));
    EXPECT_EQ(a.inverse() * a, Mat2(1, 0, 0, 1));
    EXPECT_EQ(a, Mat2(1, 2, 3, 4));

    Mat2 b(1, -2, 3, -4);
    EXPECT_EQ(b * b.inverse(), Mat2(1, 0, 0, 1));
    EXPECT_EQ(b.inverse() * b, Mat2(1, 0, 0, 1));
    EXPECT_EQ(b, Mat2(1, -2, 3, -4));

    Mat2 c(0, 0, 0, 0);
    EXPECT_THROW(Mat2 d = c.inverse(), std::runtime_error);

    Mat2 singular(1, 2, 2, 4);
    EXPECT_THROW(Mat2 d = singular.inverse(), std::runtime_error);
}

TEST(Mat2StaticMethods, Abs) {
    EXPECT_EQ(Mat2::abs(Mat2(1, 2, 3, 4)), Mat2(1, 2, 3, 4));
    EXPECT_EQ(Mat2::abs(Mat2(0, 0, 0, 0)), Mat2(0, 0, 0, 0));
    EXPECT_EQ(Mat2::abs(Mat2(-1, -2, -3, -4)), Mat2(1, 2, 3, 4));
}

TEST(Mat2StaticMethods, Clamp) {
    EXPECT_EQ(Mat2::clamp(Mat2(1, 2, -3, -4), Mat2(-2, -2, -3, -3), Mat2(1, 1, 3, 4)), Mat2(1, 1, -3, -3));
    EXPECT_EQ(Mat2::clamp(Mat2(0, 0, 0, 0), Mat2(0, 0, 0, 0), Mat2(0, 0, 0, 0)), Mat2(0, 0, 0, 0));
}

TEST(Mat2StaticMethods, Min) {
    EXPECT_EQ(Mat2::min(Mat2(1, -2, 3, -4), Mat2(0, 1, 2, 6)), Mat2(0, -2, 2, -4));
}

TEST(Mat2StaticMethods, Max) {
    EXPECT_EQ(Mat2::max(Mat2(1, -2, 3, -4), Mat2(0, 1, 2, 6)), Mat2(1, 1, 3, 6));
}
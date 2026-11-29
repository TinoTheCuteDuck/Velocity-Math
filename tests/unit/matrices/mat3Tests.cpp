#include "math/matrices/mat3.hpp"
#include "math/vectors/vector3.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

TEST(Mat3Constructors, Constructors) {
    EXPECT_EQ(Mat3(), Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(Mat3(2), Mat3(2, 0, 0, 0, 2, 0, 0, 0, 2));
    EXPECT_EQ(Mat3(Vector3(1, 0, 0), Vector3(0, 1, 0), Vector3(0, 0, 1)), Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1), Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));

    float array[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    EXPECT_EQ(Mat3(array), Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
}

TEST(Mat3StaticConstants, Constants) {
    EXPECT_EQ(Mat3::zero, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3::identity, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
}

TEST(Mat3Operators, Addition) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 10) + Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13), Mat3(6, 8, 10, 12, 14, 16, 18, 20, 23));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) + Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -10) + Mat3(-5, -6, 7, 8, 9, 10, 11, 12, 13), Mat3(-6, -8, 4, 4, 4, 4, 4, 4, 3));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 10);
    a += Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13);
    EXPECT_EQ(a, Mat3(6, 8, 10, 12, 14, 16, 18, 20, 23));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    b += Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -10);
    c += Mat3(-5, -6, 7, 8, 9, 10, 11, 12, 13);
    EXPECT_EQ(c, Mat3(-6, -8, 4, 4, 4, 4, 4, 4, 3));
}

TEST(Mat3Operators, Subtraction) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 10) - Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13), Mat3(-4, -4, -4, -4, -4, -4, -4, -4, -3));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) - Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -10) - Mat3(-5, -6, 7, 8, 9, 10, 11, 12, 13), Mat3(4, 4, -10, -12, -14, -16, -18, -20, -23));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 10);
    a -= Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13);
    EXPECT_EQ(a, Mat3(-4, -4, -4, -4, -4, -4, -4, -4, -3));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    b -= Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -10);
    c -= Mat3(-5, -6, 7, 8, 9, 10, 11, 12, 13);
    EXPECT_EQ(c, Mat3(4, 4, -10, -12, -14, -16, -18, -20, -23));
}

TEST(Mat3Operators, Multiplication) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 10) * Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13), Mat3(78, 96, 121, 114, 141, 178, 150, 186, 235));
    EXPECT_NE(Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13) * Mat3(1, 2, 3, 4, 5, 6, 7, 8, 10), Mat3(78, 96, 121, 114, 141, 178, 150, 186, 235));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) * Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -10) * Mat3(-5, -6, 7, 8, 9, 10, 11, 12, 13), Mat3(-20, -16, -19, -114, -141, -178, -150, -186, -235));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 10);
    a *= Mat3(5, 6, 7, 8, 9, 10, 11, 12, 13);
    EXPECT_EQ(a, Mat3(78, 96, 121, 114, 141, 178, 150, 186, 235));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    b *= Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -10);
    c *= Mat3(-5, -6, 7, 8, 9, 10, 11, 12, 13);
    EXPECT_EQ(c, Mat3(-20, -16, -19, -114, -141, -178, -150, -186, -235));
}

TEST(Mat3ScalarOperators, Addition) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9) + 2.0f, Mat3(3, 4, 5, 6, 7, 8, 9, 10, 11));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) + 0.0f, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -9) + -2.0f, Mat3(-3, -4, -5, -6, -7, -8, -9, -10, -11));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    a += 2.0f;
    EXPECT_EQ(a, Mat3(3, 4, 5, 6, 7, 8, 9, 10, 11));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    c += -2.0f;
    EXPECT_EQ(c, Mat3(-3, -4, -5, -6, -7, -8, -9, -10, -11));
}

TEST(Mat3ScalarOperators, Subtraction) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9) - 2.0f, Mat3(-1, 0, 1, 2, 3, 4, 5, 6, 7));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) - 0.0f, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -9) - -2.0f, Mat3(1, 0, -1, -2, -3, -4, -5, -6, -7));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    a -= 2.0f;
    EXPECT_EQ(a, Mat3(-1, 0, 1, 2, 3, 4, 5, 6, 7));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    c -= -2.0f;
    EXPECT_EQ(c, Mat3(1, 0, -1, -2, -3, -4, -5, -6, -7));
}

TEST(Mat3ScalarOperators, Multiplication) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9) * 2.0f, Mat3(2, 4, 6, 8, 10, 12, 14, 16, 18));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) * 0.0f, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -9) * -2.0f, Mat3(2, 4, 6, 8, 10, 12, 14, 16, 18));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    a *= 2.0f;
    EXPECT_EQ(a, Mat3(2, 4, 6, 8, 10, 12, 14, 16, 18));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    c *= -2.0f;
    EXPECT_EQ(c, Mat3(2, 4, 6, 8, 10, 12, 14, 16, 18));
}

TEST(Mat3ScalarOperators, Division) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9) / 2.0f, Mat3(0.5f, 1, 1.5f, 2.0f, 2.5f, 3, 3.5f, 4, 4.5f));
    EXPECT_EQ(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -9) / -2.0f, Mat3(0.5f, 1, 1.5f, 2.0f, 2.5f, 3, 3.5f, 4, 4.5f));

    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    a /= 2.0f;
    EXPECT_EQ(a, Mat3(0.5f, 1, 1.5f, 2.0f, 2.5f, 3, 3.5f, 4, 4.5f));

    Mat3 b(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    b /= -2.0f;
    EXPECT_EQ(b, Mat3(0.5f, 1, 1.5f, 2.0f, 2.5f, 3, 3.5f, 4, 4.5f));

    Mat3 c(1, 2, 3, 4, 5, 6, 7, 8, 9);
    EXPECT_THROW(c / 0.0f, std::runtime_error);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
}

TEST(Mat3VectorOperator, Multiplication) {
    EXPECT_EQ(Mat3(0, 1, 0, -1, 0, 0, 0, 0, 1) * Vector3(1, 0, 0), Vector3(0, 1, 0));
    EXPECT_EQ(Mat3(1, 1, 0, -1, 1, 0, 0, 0, 1) * Vector3(1, 0, 0), Vector3(1, 1, 0));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0) * Vector3(0, 0, 0), Vector3(0, 0, 0));
    EXPECT_EQ(Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1) * Vector3(1, 0, 0), Vector3(1, 0, 0));
}

TEST(Mat3TernaryOperator, Ternary) {
    EXPECT_EQ(-Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9), Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -9));
    EXPECT_EQ(-Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(-Mat3(-1, -2, 3, 4, 5, -6, -7, 8, 9), Mat3(1, 2, -3, -4, -5, 6, 7, -8, -9));
}

TEST(Mat3SubscriptOperators, Subscript) {
    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(a[1][0], 4);
    a[0][1] += 2;
    a[1][1] += 4;
    EXPECT_EQ(a[0][1], 4);
    EXPECT_EQ(a[1][1], 9);

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b[0][1], 0);

    Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    EXPECT_EQ(c[0][0], -1);
    EXPECT_EQ(c[1][1], -5);

    EXPECT_THROW(float d = a[-1][0], std::runtime_error);
    EXPECT_THROW(float d = a[3][0], std::runtime_error);
}

TEST(Mat3SubscriptOperators, ConstSubscript) {
    const Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(a[1][0], 4);

    const Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b[0][1], 0);

    const Mat3 c(-1, -2, -3, -4, -5, -6, -7, -8, -9);
    EXPECT_EQ(c[0][0], -1);
    EXPECT_EQ(c[1][1], -5);

    EXPECT_THROW(float d = a[-1][0], std::runtime_error);
    EXPECT_THROW(float d = a[3][0], std::runtime_error);
}

TEST(Mat3OstreamOperator, Ostream) {
    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "[1, 4, 7]\n[2, 5, 8]\n[3, 6, 9]\n");

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "[0, 0, 0]\n[0, 0, 0]\n[0, 0, 0]\n");

    Mat3 c(-1, -2, -3, -1e-7, -4, -5, -6, -7, -8);
    std::ostringstream cOS{};
    cOS << c;
    EXPECT_EQ(cOS.str(), "[-1, 0, -6]\n[-2, -4, -7]\n[-3, -5, -8]\n");
}

TEST(Mat3MemberMethods, Column) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).column(0), Vector3(1, 2, 3));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0).column(0), Vector3(0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, 4, 5, 6, 7, 8, 9).column(2), Vector3(7, 8, 9));

    EXPECT_THROW(Vector3 d = Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).column(-1), std::runtime_error);
    EXPECT_THROW(Vector3 d = Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).column(3), std::runtime_error);
}

TEST(Mat3MemberMethods, Row) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).row(0), Vector3(1, 4, 7));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0).row(0), Vector3(0, 0, 0));
    EXPECT_EQ(Mat3(-1, -2, -3, 4, 5, 6, 7, 8, 9).row(1), Vector3(-2, 5, 8));

    EXPECT_THROW(Vector3 d = Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).row(-1), std::runtime_error);
    EXPECT_THROW(Vector3 d = Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).row(3), std::runtime_error);
}

TEST(Mat3MemberMethods, Determinant) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 10).determinant(), -3);
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0).determinant(), 0);
    EXPECT_EQ(Mat3(-1, 0, 0, 0, 2, 0, 0, 0, 3).determinant(), -6);
}

TEST(Mat3MemberMethods, Transpose) {
    EXPECT_EQ(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9).transpose(), Mat3(1, 4, 7, 2, 5, 8, 3, 6, 9));
    EXPECT_EQ(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0).transpose(), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3(1, -2, 3, -4, 5, -6, 7, -8, 9).transpose(), Mat3(1, -4, 7, -2, 5, -8, 3, -6, 9));
}

TEST(Mat3MemberMethods, Transposed) {
    Mat3 a(1, 2, 3, 4, 5, 6, 7, 8, 9);
    EXPECT_EQ(a.transposed(), Mat3(1, 4, 7, 2, 5, 8, 3, 6, 9));
    EXPECT_EQ(a, Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9));

    Mat3 b(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b.transposed(), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(b, Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat3 c(1, -2, 3, -4, 5, -6, 7, -8, 9);
    EXPECT_EQ(c.transposed(), Mat3(1, -4, 7, -2, 5, -8, 3, -6, 9));
    EXPECT_EQ(c, Mat3(1, -2, 3, -4, 5, -6, 7, -8, 9));
}

TEST(Mat3MemberMethods, Invert) {
    Mat3 a(1, 0, 5, 2, 1, 6, 3, 4, 0);
    Mat3 aInv = a;
    aInv.invert();
    EXPECT_EQ(a * aInv, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(aInv * a, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));

    Mat3 b(1, 0, 0, -2, 1, 0, 3, -4, 1);
    Mat3 bInv = b;
    bInv.invert();
    EXPECT_EQ(b * bInv, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(bInv * b, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));

    Mat3 c(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_THROW(c.invert(), std::runtime_error);

    Mat3 singular(1, 2, 3, 2, 4, 6, 3, 6, 9);
    EXPECT_THROW(Mat3 d = singular.inverse(), std::runtime_error);
}

TEST(Mat3MemberMethods, Inverse) {
    Mat3 a(1, 0, 5, 2, 1, 6, 3, 4, 0);
    EXPECT_EQ(a * a.inverse(), Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(a.inverse() * a, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(a, Mat3(1, 0, 5, 2, 1, 6, 3, 4, 0));

    Mat3 b(1, 0, 0, -2, 1, 0, 3, -4, 1);
    EXPECT_EQ(b * b.inverse(), Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(b.inverse() * b, Mat3(1, 0, 0, 0, 1, 0, 0, 0, 1));
    EXPECT_EQ(b, Mat3(1, 0, 0, -2, 1, 0, 3, -4, 1));

    Mat3 c(0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_THROW(Mat3 d = c.inverse(), std::runtime_error);

    Mat3 singular(1, 2, 3, 2, 4, 6, 3, 6, 9);
    EXPECT_THROW(Mat3 d = singular.inverse(), std::runtime_error);
}

TEST(Mat3StaticMethods, Abs) {
    EXPECT_EQ(Mat3::abs(Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9)), Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9));
    EXPECT_EQ(Mat3::abs(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0)), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat3::abs(Mat3(-1, -2, -3, -4, -5, -6, -7, -8, -9)), Mat3(1, 2, 3, 4, 5, 6, 7, 8, 9));
}

TEST(Mat3StaticMethods, Clamp) {
    EXPECT_EQ(Mat3::clamp(Mat3(1, 2, -3, -4, 5, -6, 7, -8, 9), Mat3(-2, -2, -3, -3, -5, -6, -7, -8, -9), Mat3(1, 1, 3, 4, 5, 6, 7, 8, 9)), Mat3(1, 1, -3, -3, 5, -6, 7, -8, 9));
    EXPECT_EQ(Mat3::clamp(Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0)), Mat3(0, 0, 0, 0, 0, 0, 0, 0, 0));
}

TEST(Mat3StaticMethods, Min) {
    EXPECT_EQ(Mat3::min(Mat3(1, -2, 3, -4, 5, -6, 7, -8, 9), Mat3(0, 1, 2, 6, -5, 8, 9, -10, 0)), Mat3(0, -2, 2, -4, -5, -6, 7, -10, 0));
}

TEST(Mat3StaticMethods, Max) {
    EXPECT_EQ(Mat3::max(Mat3(1, -2, 3, -4, 5, -6, 7, -8, 9), Mat3(0, 1, 2, 6, -5, 8, 9, -10, 0)), Mat3(1, 1, 3, 6, 5, 8, 9, -8, 9));
}

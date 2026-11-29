#include "math/angles.hpp"
#include "math/matrices/mat4.hpp"
#include "math/vectors/vector3.hpp"
#include "math/vectors/vector4.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

static void expectNear(const Vector4& actual, const Vector4& expected, const float tolerance = 1e-4) {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
    EXPECT_NEAR(actual.w, expected.w, tolerance);
}

TEST(Mat4Constructors, Constructors) {
    EXPECT_EQ(Mat4(), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(Mat4(2), Mat4(2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 0, 2));
    EXPECT_EQ(Mat4(Vector4(1, 0, 0, 0), Vector4(0, 1, 0, 0), Vector4(0, 0, 1, 0), Vector4(0, 0, 0, 1)), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));

    float array[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    EXPECT_EQ(Mat4(array), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
}

TEST(Mat4StaticConstants, Constants) {
    EXPECT_EQ(Mat4::zero, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4::identity, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
}

TEST(Mat4Operators, Addition) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17) + Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2), Mat4(3, 3, 3, 5, 5, 9, 8, 8, 10, 10, 14, 13, 13, 15, 15, 19));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) + Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -12, -12, -13, -14, -15, -17) + Mat4(-2, -1, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20), Mat4(-3, -3, 4, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4, 3));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17);
    a += Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2);
    EXPECT_EQ(a, Mat4(3, 3, 3, 5, 5, 9, 8, 8, 10, 10, 14, 13, 13, 15, 15, 19));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    b += Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -12, -12, -13, -14, -15, -17);
    c += Mat4(-2, -1, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20);
    EXPECT_EQ(c, Mat4(-3, -3, 4, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 4, 4, 3));
}

TEST(Mat4Operators, Subtraction) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17) - Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2), Mat4(-1, 1, 3, 3, 5, 3, 6, 8, 8, 10, 10, 11, 13, 13, 15, 15));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) - Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -12, -12, -13, -14, -15, -17) - Mat4(-2, -1, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20), Mat4(1, -1, -10, -12, -14, -16, -18, -20, -22, -24, -27, -28, -30, -32, -34, -37));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17);
    a -= Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2);
    EXPECT_EQ(a, Mat4(-1, 1, 3, 3, 5, 3, 6, 8, 8, 10, 10, 11, 13, 13, 15, 15));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    b -= Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -12, -12, -13, -14, -15, -17);
    c -= Mat4(-2, -1, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20);
    EXPECT_EQ(c, Mat4(1, -1, -10, -12, -14, -16, -18, -20, -22, -24, -27, -28, -30, -32, -34, -37));
}

TEST(Mat4Operators, Multiplication) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17) * Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2), Mat4(20, 24, 28, 33, 24, 28, 33, 36, 32, 36, 42, 45, 31, 34, 37, 42));
    EXPECT_NE(Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2) * Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17), Mat4(20, 24, 28, 33, 24, 28, 33, 36, 32, 36, 42, 45, 31, 34, 37, 42));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) * Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -12, -12, -13, -14, -15, -17) * Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2), Mat4(-20, -24, -28, -33, -24, -28, -33, -36, -32, -36, -42, -45, -31, -34, -37, -42));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17);
    a *= Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2);
    EXPECT_EQ(a, Mat4(20, 24, 28, 33, 24, 28, 33, 36, 32, 36, 42, 45, 31, 34, 37, 42));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    b *= Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -12, -12, -13, -14, -15, -17);
    c *= Mat4(2, 1, 0, 1, 0, 3, 1, 0, 1, 0, 2, 1, 0, 1, 0, 2);
    EXPECT_EQ(c, Mat4(-20, -24, -28, -33, -24, -28, -33, -36, -32, -36, -42, -45, -31, -34, -37, -42));
}

TEST(Mat4ScalarOperators, Addition) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16) + 2.0f, Mat4(3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) + 0.0f, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16) + -2.0f, Mat4(-3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16, -17, -18));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    a += 2.0f;
    EXPECT_EQ(a, Mat4(3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    c += -2.0f;
    EXPECT_EQ(c, Mat4(-3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16, -17, -18));
}

TEST(Mat4ScalarOperators, Subtraction) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16) - 2.0f, Mat4(-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) - 0.0f, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16) - -2.0f, Mat4(1, 0, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    a -= 2.0f;
    EXPECT_EQ(a, Mat4(-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    c -= -2.0f;
    EXPECT_EQ(c, Mat4(1, 0, -1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14));
}

TEST(Mat4ScalarOperators, Multiplication) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16) * 2.0f, Mat4(2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) * 0.0f, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16) * -2.0f, Mat4(2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    a *= 2.0f;
    EXPECT_EQ(a, Mat4(2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    c *= -2.0f;
    EXPECT_EQ(c, Mat4(2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32));
}

TEST(Mat4ScalarOperators, Division) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16) / 2.0f, Mat4(0.5f, 1, 1.5f, 2, 2.5f, 3, 3.5f, 4, 4.5f, 5, 5.5f, 6, 6.5f, 7, 7.5f, 8));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16) / -2.0f, Mat4(0.5f, 1, 1.5f, 2, 2.5f, 3, 3.5f, 4, 4.5f, 5, 5.5f, 6, 6.5f, 7, 7.5f, 8));

    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    a /= 2.0f;
    EXPECT_EQ(a, Mat4(0.5f, 1, 1.5f, 2, 2.5f, 3, 3.5f, 4, 4.5f, 5, 5.5f, 6, 6.5f, 7, 7.5f, 8));

    Mat4 b(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    b /= -2.0f;
    EXPECT_EQ(b, Mat4(0.5f, 1, 1.5f, 2, 2.5f, 3, 3.5f, 4, 4.5f, 5, 5.5f, 6, 6.5f, 7, 7.5f, 8));

    Mat4 c(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    EXPECT_THROW(c / 0.0f, std::runtime_error);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
}

TEST(Mat4VectorOperator, Multiplication) {
    EXPECT_EQ(Mat4(0, 1, 0, 0, -1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1) * Vector4(1, 0, 0, 1), Vector4(0, 1, 0, 1));
    EXPECT_EQ(Mat4(1, 1, 0, 0, -1, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1) * Vector4(1, 0, 0, 1), Vector4(1, 1, 0, 1));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) * Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1) * Vector4(1, 0, 0, 1), Vector4(1, 0, 0, 1));
}

TEST(Mat4TernaryOperator, Ternary) {
    EXPECT_EQ(-Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16), Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16));
    EXPECT_EQ(-Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(-Mat4(-1, -2, 3, 4, 5, -6, -7, 8, 9, 10, -11, -12, -13, 14, 15, -16), Mat4(1, 2, -3, -4, -5, 6, 7, -8, -9, -10, 11, 12, 13, -14, -15, 16));
}

TEST(Mat4SubscriptOperators, Subscript) {
    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(a[1][0], 5);
    a[0][1] += 2;
    a[1][1] += 4;
    EXPECT_EQ(a[0][1], 4);
    EXPECT_EQ(a[1][1], 10);

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b[0][1], 0);

    Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    EXPECT_EQ(c[0][0], -1);
    EXPECT_EQ(c[1][1], -6);

    EXPECT_THROW(float d = a[-1][0], std::runtime_error);
    EXPECT_THROW(float d = a[4][0], std::runtime_error);
}

TEST(Mat4SubscriptOperators, ConstSubscript) {
    const Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(a[1][0], 5);

    const Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b[0][1], 0);

    const Mat4 c(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    EXPECT_EQ(c[0][0], -1);
    EXPECT_EQ(c[1][1], -6);

    EXPECT_THROW(float d = a[-1][0], std::runtime_error);
    EXPECT_THROW(float d = a[4][0], std::runtime_error);
}

TEST(Mat4OstreamOperator, Ostream) {
    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "[1, 5, 9, 13]\n[2, 6, 10, 14]\n[3, 7, 11, 15]\n[4, 8, 12, 16]\n");

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "[0, 0, 0, 0]\n[0, 0, 0, 0]\n[0, 0, 0, 0]\n[0, 0, 0, 0]\n");

    Mat4 c(-1, -2, -3, -4, -1e-7, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16);
    std::ostringstream cOS{};
    cOS << c;
    EXPECT_EQ(cOS.str(), "[-1, 0, -9, -13]\n[-2, -6, -10, -14]\n[-3, -7, -11, -15]\n[-4, -8, -12, -16]\n");
}

TEST(Mat4MemberMethods, Column) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).column(0), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0).column(0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).column(3), Vector4(13, 14, 15, 16));

    EXPECT_THROW(Vector4 d = Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).column(-1), std::runtime_error);
    EXPECT_THROW(Vector4 d = Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).column(4), std::runtime_error);
}

TEST(Mat4MemberMethods, Row) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).row(0), Vector4(1, 5, 9, 13));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0).row(0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Mat4(-1, -2, -3, -4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).row(2), Vector4(-3, 7, 11, 15));

    EXPECT_THROW(Vector4 d = Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).row(-1), std::runtime_error);
    EXPECT_THROW(Vector4 d = Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).row(4), std::runtime_error);
}

TEST(Mat4MemberMethods, Determinant) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 12, 13, 14, 15, 17).determinant(), -4);
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0).determinant(), 0);
    EXPECT_EQ(Mat4(-1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 3, 0, 0, 0, 0, 4).determinant(), -24);
}

TEST(Mat4MemberMethods, Transpose) {
    EXPECT_EQ(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16).transpose(), Mat4(1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16));
    EXPECT_EQ(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0).transpose(), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4(1, -2, 3, -4, -5, 6, -7, 8, 9, -10, 11, -12, -13, 14, -15, 16).transpose(), Mat4(1, -5, 9, -13, -2, 6, -10, 14, 3, -7, 11, -15, -4, 8, -12, 16));
}

TEST(Mat4MemberMethods, Transposed) {
    Mat4 a(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16);
    EXPECT_EQ(a.transposed(), Mat4(1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16));
    EXPECT_EQ(a, Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16));

    Mat4 b(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_EQ(b.transposed(), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(b, Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));

    Mat4 c(1, -2, 3, -4, -5, 6, -7, 8, 9, -10, 11, -12, -13, 14, -15, 16);
    EXPECT_EQ(c.transposed(), Mat4(1, -5, 9, -13, -2, 6, -10, 14, 3, -7, 11, -15, -4, 8, -12, 16));
    EXPECT_EQ(c, Mat4(1, -2, 3, -4, -5, 6, -7, 8, 9, -10, 11, -12, -13, 14, -15, 16));
}

TEST(Mat4MemberMethods, Invert) {
    Mat4 a(1, 0, 0, 0, 2, 1, 0, 0, 3, 4, 1, 0, 5, 6, 7, 1);
    Mat4 aInv = a;
    aInv.invert();
    EXPECT_EQ(a * aInv, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(aInv * a, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));

    Mat4 b(1, -2, 3, -4, 0, 1, -2, 3, 0, 0, 1, -2, 0, 0, 0, 1);
    Mat4 bInv = b;
    bInv.invert();
    EXPECT_EQ(b * bInv, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(bInv * b, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));

    Mat4 c(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_THROW(c.invert(), std::runtime_error);

    Mat4 singular(1, 2, 3, 4, 2, 4, 6, 8, 3, 6, 9, 12, 4, 8, 12, 16);
    EXPECT_THROW(Mat4 d = singular.inverse(), std::runtime_error);
}

TEST(Mat4MemberMethods, Inverse) {
    Mat4 a(1, 0, 0, 0, 2, 1, 0, 0, 3, 4, 1, 0, 5, 6, 7, 1);
    EXPECT_EQ(a * a.inverse(), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(a.inverse() * a, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(a, Mat4(1, 0, 0, 0, 2, 1, 0, 0, 3, 4, 1, 0, 5, 6, 7, 1));

    Mat4 b(1, -2, 3, -4, 0, 1, -2, 3, 0, 0, 1, -2, 0, 0, 0, 1);
    EXPECT_EQ(b * b.inverse(), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(b.inverse() * b, Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(b, Mat4(1, -2, 3, -4, 0, 1, -2, 3, 0, 0, 1, -2, 0, 0, 0, 1));

    Mat4 c(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    EXPECT_THROW(Mat4 d = c.inverse(), std::runtime_error);

    Mat4 singular(1, 2, 3, 4, 2, 4, 6, 8, 3, 6, 9, 12, 4, 8, 12, 16);
    EXPECT_THROW(Mat4 d = singular.inverse(), std::runtime_error);
}

TEST(Mat4StaticMethods, Abs) {
    EXPECT_EQ(Mat4::abs(Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16)), Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16));
    EXPECT_EQ(Mat4::abs(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
    EXPECT_EQ(Mat4::abs(Mat4(-1, -2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16)), Mat4(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16));
}

TEST(Mat4StaticMethods, Clamp) {
    EXPECT_EQ(Mat4::clamp(Mat4(1, 2, -3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16), Mat4(-2, -2, -3, -3, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -15, -16), Mat4(1, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16)), Mat4(1, 1, -3, -3, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16));
    EXPECT_EQ(Mat4::clamp(Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)), Mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
}

TEST(Mat4StaticMethods, Min) {
    EXPECT_EQ(Mat4::min(Mat4(1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16), Mat4(0, 1, 2, 6, -5, 8, 9, -10, 0, 12, -13, 14, -15, 16, -17, 18)), Mat4(0, -2, 2, -4, -5, -6, 7, -10, 0, -10, -13, -12, -15, -14, -17, -16));
}

TEST(Mat4StaticMethods, Max) {
    EXPECT_EQ(Mat4::max(Mat4(1, -2, 3, -4, 5, -6, 7, -8, 9, -10, 11, -12, 13, -14, 15, -16), Mat4(0, 1, 2, 6, -5, 8, 9, -10, 0, 12, -13, 14, -15, 16, -17, 18)), Mat4(1, 1, 3, 6, 5, 8, 9, -8, 9, 12, 11, 14, 13, 16, 15, 18));
}

TEST(Mat4StaticMethods, Scale) {
    EXPECT_EQ(Mat4::scale(1, 2, 3), Mat4(1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 3, 0, 0, 0, 0, 1));
    EXPECT_EQ(Mat4::scale(0, -2, 1), Mat4(0, 0, 0, 0, 0, -2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
    EXPECT_EQ(Mat4::scale(Vector3(0, -2, 1)), Mat4(0, 0, 0, 0, 0, -2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
}

TEST(Mat4StaticMethods, Translate) {
    EXPECT_EQ(Mat4::translate(1, 2, 3), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 2, 3, 1));
    EXPECT_EQ(Mat4::translate(0, -2, 1), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, -2, 1, 1));
    EXPECT_EQ(Mat4::translate(Vector3(1, 2, 3)), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 2, 3, 1));
}

TEST(Mat4StaticMethods, Rotate) {
    EXPECT_EQ(Mat4::rotate(Quaternion::fromAxis(Vector3(0, 1, 0), 90 * Angles::degreesToRadians)), Mat4(0, 0, -1, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1));
    EXPECT_EQ(Mat4::rotate(Quaternion::fromAxis(Vector3(1, 0, 0), 90 * Angles::degreesToRadians)), Mat4(1, 0, 0, 0, 0, 0, 1, 0, 0, -1, 0, 0, 0, 0, 0, 1));
    EXPECT_EQ(Mat4::rotate(Quaternion::fromAxis(Vector3(0, 0, 1), 360 * Angles::degreesToRadians)), Mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1));
}

TEST(Mat4StaticMethods, Perspective) {
    Mat4 perspective = Mat4::perspective(Angles::toRadians(70), 2560.0f / 1440.0f, 0.01f, 100.0f);

    Vector4 a(0, 0, -100.0f, 1);
    Vector4 clipA = perspective * a;
    expectNear(clipA / clipA.w, Vector4(0, 0, 1, 1));

    Vector4 b(0, 0, -0.01f, 1);
    Vector4 clipB = perspective * b;
    expectNear(clipB / clipB.w, Vector4(0, 0, -1, 1));

    EXPECT_THROW(Mat4::perspective(Angles::toRadians(70), 0.0f / 1920.0f, 0.01f), std::runtime_error);
    EXPECT_THROW(Mat4::perspective(Angles::toRadians(70), 1920.0f / 1080.0f, 0.000000000000001f, 100.0f), std::runtime_error);
}

TEST(Mat4StaticMethods, Orthographic) {
    Mat4 orthographic = Mat4::orthographic(-35.0f, 35.0f, -35.0f, 35.0f, 0.01f, 100.0f);

    expectNear(orthographic * Vector4(-35.0f, 35.0f, -0.01f, 1), Vector4(-1, 1, -1, 1));
    expectNear(orthographic * Vector4(-35.0f, 35.0f, -100.0f, 1), Vector4(-1, 1, 1, 1));

    EXPECT_THROW(Mat4::orthographic(35.0f, 35.0f, -35.0f, 35.0f, 0.01f, 100.0f), std::runtime_error);
    EXPECT_THROW(Mat4::orthographic(-35.0f, 35.0f, -35.0f, 35.0f, 0.01f, 0.01f), std::runtime_error);
}

TEST(Mat4StaticMethods, LookAt) {
    Mat4 view = Mat4::lookAt(Vector3(0, 0, 0), Vector3::right, Vector3::up);

    expectNear(view * Vector4(1, 0, 0, 1), Vector4(0, 0, -1, 1));
    expectNear(view * Vector4(0, 0, -1, 1), Vector4(-1, 0, 0, 1));

    EXPECT_THROW(Mat4::lookAt(Vector3(1, 2, 3), Vector3(1, 2, 3), Vector3::up), std::runtime_error);
    EXPECT_THROW(Mat4::lookAt(Vector3(0, 0, 0), Vector3(0, 0, 0), Vector3::up), std::runtime_error);
    EXPECT_THROW(Mat4::lookAt(Vector3(1, 2, 3), Vector3(8, 5, 2), Vector3::zero), std::runtime_error);
}
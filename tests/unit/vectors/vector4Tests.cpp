#include "math/angles.hpp"
#include "math/vectors/vector4.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

static void expectNear(const Vector4& actual, const Vector4& expected, const float tolerance = 1e-4) {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
    EXPECT_NEAR(actual.w, expected.w, tolerance);
}

TEST(Vector4Constructors, Constructors) {
    EXPECT_EQ(Vector4(), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(1), Vector4(1, 1, 1, 1));
    EXPECT_EQ(Vector4(1, 2, 3, 4), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4(Vector2(1, 2), 3, 4), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4(1, Vector2(2, 3), 4), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4(1, 2, Vector2(3, 4)), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4(Vector2(1, 2), Vector2(3, 4)), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4(Vector3(1, 2, 3), 4), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4(1, Vector3(2, 3, 4)), Vector4(1, 2, 3, 4));

    float array[4] = {1, 2, 3, 4};
    EXPECT_EQ(Vector4(array), Vector4(1, 2, 3, 4));
}

TEST(Vector4StaticConstants, Constants) {
    EXPECT_EQ(Vector4::zero, Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4::one, Vector4(1, 1, 1, 1));
}

TEST(Vector4Operators, Addition) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) + Vector4(5, 6, 7, 8), Vector4(6, 8, 10, 12));
    EXPECT_EQ(Vector4(0, 0, 0, 0) + Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) + Vector4(-5, 6, 7, 8), Vector4(-6, 4, 4, 4));

    Vector4 a(1, 2, 3, 4);
    a += Vector4(5, 6, 7, 8);
    EXPECT_EQ(a, Vector4(6, 8, 10, 12));

    Vector4 b(0, 0, 0, 0);
    b += Vector4(0, 0, 0, 0);
    EXPECT_EQ(b, Vector4(0, 0, 0, 0));

    Vector4 c(-1, -2, -3, -4);
    c += Vector4(-5, 6, 7, 8);
    EXPECT_EQ(c, Vector4(-6, 4, 4, 4));
}

TEST(Vector4Operators, Subtraction) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) - Vector4(5, 6, 7, 8), Vector4(-4, -4, -4, -4));
    EXPECT_EQ(Vector4(0, 0, 0, 0) - Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) - Vector4(-5, 6, 7, 8), Vector4(4, -8, -10, -12));

    Vector4 a(1, 2, 3, 4);
    a -= Vector4(5, 6, 7, 8);
    EXPECT_EQ(a, Vector4(-4, -4, -4, -4));

    Vector4 b(0, 0, 0, 0);
    b -= Vector4(0, 0, 0, 0);
    EXPECT_EQ(b, Vector4(0, 0, 0, 0));

    Vector4 c(-1, -2, -3, -4);
    c -= Vector4(-5, 6, 7, 8);
    EXPECT_EQ(c, Vector4(4, -8, -10, -12));
}

TEST(Vector4Operators, Multiplication) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) * Vector4(5, 6, 7, 8), Vector4(5, 12, 21, 32));
    EXPECT_EQ(Vector4(0, 0, 0, 0) * Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) * Vector4(-5, 6, 7, 8), Vector4(5, -12, -21, -32));

    Vector4 a(1, 2, 3, 4);
    a *= Vector4(5, 6, 7, 8);
    EXPECT_EQ(a, Vector4(5, 12, 21, 32));

    Vector4 b(0, 0, 0, 0);
    b *= Vector4(0, 0, 0, 0);
    EXPECT_EQ(b, Vector4(0, 0, 0, 0));

    Vector4 c(-1, -2, -3, -4);
    c *= Vector4(-5, 6, 7, 8);
    EXPECT_EQ(c, Vector4(5, -12, -21, -32));
}

TEST(Vector4Operators, Division) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) / Vector4(5, 6, 7, 8), Vector4(1.0f / 5.0f, 2.0f / 6.0f, 3.0f / 7.0f, 4.0f / 8.0f));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) / Vector4(-5, -6, -7, -8), Vector4(-1.0f / -5.0f, -2.0f / -6.0f, -3.0f / -7.0f, -4.0f / -8.0f));

    Vector4 a(1, 2, 3, 4);
    a /= Vector4(5, 6, 7, 8);
    EXPECT_EQ(a, Vector4(1.0f / 5.0f, 2.0f / 6.0f, 3.0f / 7.0f, 4.0f / 8.0f));

    Vector4 b(-1, -2, -3, -4);
    b /= Vector4(-5, -6, -7, -8);
    EXPECT_EQ(b, Vector4(-1.0f / -5.0f, -2.0f / -6.0f, -3.0f / -7.0f, -4.0f / -8.0f));

    Vector4 c(1, 2, 3, 4);
    EXPECT_THROW(c / Vector4(0, 6, 7, 8), std::runtime_error);
    EXPECT_THROW(c / Vector4(5, 0, 7, 8), std::runtime_error);
    EXPECT_THROW(c / Vector4(5, 6, 0, 8), std::runtime_error);
    EXPECT_THROW(c / Vector4(5, 6, 7, 0), std::runtime_error);
    EXPECT_THROW(c / Vector4(0, 0, 0, 0), std::runtime_error);

    EXPECT_THROW(c /= Vector4(0, 6, 7, 8), std::runtime_error);
    EXPECT_THROW(c /= Vector4(5, 0, 7, 8), std::runtime_error);
    EXPECT_THROW(c /= Vector4(5, 6, 0, 8), std::runtime_error);
    EXPECT_THROW(c /= Vector4(5, 6, 7, 0), std::runtime_error);
    EXPECT_THROW(c /= Vector4(0, 0, 0, 0), std::runtime_error);
}

TEST(Vector4ScalarOperators, Addition) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) + 2.0f, Vector4(3, 4, 5, 6));
    EXPECT_EQ(Vector4(0, 0, 0, 0) + 0.0f, Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) + -2.0f, Vector4(-3, -4, -5, -6));

    Vector4 a(1, 2, 3, 4);
    a += 2.0f;
    EXPECT_EQ(a, Vector4(3, 4, 5, 6));

    Vector4 b(0, 0, 0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Vector4(0, 0, 0, 0));

    Vector4 c(-1, -2, -3, -4);
    c += -2.0f;
    EXPECT_EQ(c, Vector4(-3, -4, -5, -6));
}

TEST(Vector4ScalarOperators, Subtraction) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) - 2.0f, Vector4(-1, 0, 1, 2));
    EXPECT_EQ(Vector4(0, 0, 0, 0) - 0.0f, Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) - -2.0f, Vector4(1, 0, -1, -2));

    Vector4 a(1, 2, 3, 4);
    a -= 2.0f;
    EXPECT_EQ(a, Vector4(-1, 0, 1, 2));

    Vector4 b(0, 0, 0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Vector4(0, 0, 0, 0));

    Vector4 c(-1, -2, -3, -4);
    c -= -2.0f;
    EXPECT_EQ(c, Vector4(1, 0, -1, -2));
}

TEST(Vector4ScalarOperators, Multiplication) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) * 2.0f, Vector4(2, 4, 6, 8));
    EXPECT_EQ(Vector4(0, 0, 0, 0) * 0.0f, Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) * -2.0f, Vector4(2, 4, 6, 8));

    Vector4 a(1, 2, 3, 4);
    a *= 2.0f;
    EXPECT_EQ(a, Vector4(2, 4, 6, 8));

    Vector4 b(0, 0, 0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Vector4(0, 0, 0, 0));

    Vector4 c(-1, -2, -3, -4);
    c *= -2.0f;
    EXPECT_EQ(c, Vector4(2, 4, 6, 8));
}

TEST(Vector4ScalarOperators, Division) {
    EXPECT_EQ(Vector4(1, 2, 3, 4) / 2.0f, Vector4(0.5f, 1.0f, 1.5f, 2.0f));
    EXPECT_EQ(Vector4(-1, -2, -3, -4) / -2.0f, Vector4(0.5f, 1.0f, 1.5f, 2.0f));

    Vector4 a(1, 2, 3, 4);
    a /= 2.0f;
    EXPECT_EQ(a, Vector4(0.5f, 1.0f, 1.5f, 2.0f));

    Vector4 b(-1, -2, -3, -4);
    b /= -2.0f;
    EXPECT_EQ(b, Vector4(0.5f, 1.0f, 1.5f, 2.0f));

    Vector4 c(1, 2, 3, 4);
    EXPECT_THROW(c / 0.0f, std::runtime_error);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
}

TEST(Vector4IncrementOperators, PrefixIncrement) {
    Vector4 a(1, 2, 3, 4);
    EXPECT_EQ(++a, Vector4(2, 3, 4, 5));
    EXPECT_EQ(a, Vector4(2, 3, 4, 5));

    Vector4 b(0, 0, 0, 0);
    EXPECT_EQ(++b, Vector4(1, 1, 1, 1));
    EXPECT_EQ(b, Vector4(1, 1, 1, 1));

    Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(++c, Vector4(0, -1, -2, -3));
    EXPECT_EQ(c, Vector4(0, -1, -2, -3));
}

TEST(Vector4IncrementOperators, PrefixDecrement) {
    Vector4 a(1, 2, 3, 4);
    EXPECT_EQ(--a, Vector4(0, 1, 2, 3));
    EXPECT_EQ(a, Vector4(0, 1, 2, 3));

    Vector4 b(0, 0, 0, 0);
    EXPECT_EQ(--b, Vector4(-1, -1, -1, -1));
    EXPECT_EQ(b, Vector4(-1, -1, -1, -1));

    Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(--c, Vector4(-2, -3, -4, -5));
    EXPECT_EQ(c, Vector4(-2, -3, -4, -5));
}

TEST(Vector4IncrementOperators, PostfixIncrement) {
    Vector4 a(1, 2, 3, 4);
    EXPECT_EQ(a++, Vector4(1, 2, 3, 4));
    EXPECT_EQ(a, Vector4(2, 3, 4, 5));

    Vector4 b(0, 0, 0, 0);
    EXPECT_EQ(b++, Vector4(0, 0, 0, 0));
    EXPECT_EQ(b, Vector4(1, 1, 1, 1));

    Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(c++, Vector4(-1, -2, -3, -4));
    EXPECT_EQ(c, Vector4(0, -1, -2, -3));
}

TEST(Vector4IncrementOperators, PostfixDecrement) {
    Vector4 a(1, 2, 3, 4);
    EXPECT_EQ(a--, Vector4(1, 2, 3, 4));
    EXPECT_EQ(a, Vector4(0, 1, 2, 3));

    Vector4 b(0, 0, 0, 0);
    EXPECT_EQ(b--, Vector4(0, 0, 0, 0));
    EXPECT_EQ(b, Vector4(-1, -1, -1, -1));

    Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(c--, Vector4(-1, -2, -3, -4));
    EXPECT_EQ(c, Vector4(-2, -3, -4, -5));
}

TEST(Vector4TernaryOperator, Ternary) {
    EXPECT_EQ(-Vector4(1, 2, 3, 4), Vector4(-1, -2, -3, -4));
    EXPECT_EQ(-Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0));
    EXPECT_EQ(-Vector4(-1, 2, -3, 4), Vector4(1, -2, 3, -4));
}

TEST(Vector4SubscriptOperators, Subscript) {
    Vector4 a(1, 2, 3, 4);
    EXPECT_EQ(a[0], a.x);
    EXPECT_EQ(a[1], a.y);
    EXPECT_EQ(a[2], a.z);
    EXPECT_EQ(a[3], a.w);
    EXPECT_EQ(a[0] += 1, 2);
    EXPECT_EQ(a[1] += 1, 3);
    EXPECT_EQ(a[2] += 1, 4);
    EXPECT_EQ(a[3] += 1, 5);

    Vector4 b(0, 0, 0, 0);
    EXPECT_EQ(b[0], b.x);
    EXPECT_EQ(b[1], b.y);
    EXPECT_EQ(b[2], b.z);
    EXPECT_EQ(b[3], b.w);

    Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(c[0], c.x);
    EXPECT_EQ(c[1], c.y);
    EXPECT_EQ(c[2], c.z);
    EXPECT_EQ(c[3], c.w);

    EXPECT_THROW(a[4], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(Vector4SubscriptOperators, ConstSubscript) {
    const Vector4 a(1, 2, 3, 4);
    EXPECT_EQ(a[0], a.x);
    EXPECT_EQ(a[1], a.y);
    EXPECT_EQ(a[2], a.z);
    EXPECT_EQ(a[3], a.w);

    const Vector4 b(0, 0, 0, 0);
    EXPECT_EQ(b[0], b.x);
    EXPECT_EQ(b[1], b.y);
    EXPECT_EQ(b[2], b.z);
    EXPECT_EQ(b[3], b.w);

    const Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(c[0], c.x);
    EXPECT_EQ(c[1], c.y);
    EXPECT_EQ(c[2], c.z);
    EXPECT_EQ(c[3], c.w);

    EXPECT_THROW(a[4], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(Vector4OstreamOperator, Ostream) {
    Vector4 a(1, 2, 3, 4);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "(1, 2, 3, 4)");

    Vector4 b(0, 0, 0, 0);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "(0, 0, 0, 0)");

    Vector4 c(-1, -2, -3, -4);
    std::ostringstream cOS{};
    cOS << c;
    EXPECT_EQ(cOS.str(), "(-1, -2, -3, -4)");
}

TEST(Vector4MemberMethods, Normalize) {
    EXPECT_EQ(Vector4(1, 0, 0, 0).normalize(), Vector4(1, 0, 0, 0));
    EXPECT_EQ(Vector4(1, 2, 3, 4).normalize(), Vector4(1.0f / std::sqrt(30), 2.0f / std::sqrt(30), 3.0f / std::sqrt(30), 4.0f / std::sqrt(30)));
    EXPECT_EQ(Vector4(-1, -2, -3, -4).normalize(), Vector4(-1.0f / std::sqrt(30), -2.0f / std::sqrt(30), -3.0f / std::sqrt(30), -4.0f / std::sqrt(30)));

    EXPECT_THROW(Vector4(0, 0, 0, 0).normalize(), std::runtime_error);
}

TEST(Vector4MemberMethods, Normalized) {
    Vector4 a(1, 0, 0, 0);
    EXPECT_EQ(a.normalized(), Vector4(1, 0, 0, 0));
    EXPECT_EQ(a, Vector4(1, 0, 0, 0));

    Vector4 b(1, 2, 3, 4);
    EXPECT_EQ(b.normalized(), Vector4(1.0f / std::sqrt(30), 2.0f / std::sqrt(30), 3.0f / std::sqrt(30), 4.0f / std::sqrt(30)));
    EXPECT_EQ(b, Vector4(1, 2, 3, 4));

    Vector4 c(-1, -2, -3, -4);
    EXPECT_EQ(c.normalized(), Vector4(-1.0f / std::sqrt(30), -2.0f / std::sqrt(30), -3.0f / std::sqrt(30), -4.0f / std::sqrt(30)));
    EXPECT_EQ(c, Vector4(-1, -2, -3, -4));

    EXPECT_THROW(Vector4 d = Vector4(0, 0, 0, 0).normalized(), std::runtime_error);
}

TEST(Vector4MemberMethods, Reciprocal) {
    EXPECT_EQ(Vector4(1, 2, 3, 4).reciprocal(), Vector4(1.0f / 1.0f, 1.0f / 2.0f, 1.0f / 3.0f, 1.0f / 4.0f));
    EXPECT_EQ(Vector4(0, 0, 0, 0).reciprocal(), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4(-1, 0, 3, 4).reciprocal(), Vector4(1.0f / -1.0f, 0, 1.0f / 3.0f, 1.0f / 4.0f));
}

TEST(Vector4MemberMethods, Length) {
    EXPECT_NEAR(Vector4(1, 2, 3, 4).length(), std::sqrt(30), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4(0, 0, 0, 0).length(), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4(-1, -2, -3, -4).length(), std::sqrt(30), VELOCITY_MATH_EPSILON);
}

TEST(Vector4MemberMethods, LengthSquared) {
    EXPECT_EQ(Vector4(1, 2, 3, 4).lengthSquared(), 30);
    EXPECT_EQ(Vector4(0, 0, 0, 0).lengthSquared(), 0);
    EXPECT_EQ(Vector4(-1, -2, -3, -4).lengthSquared(), 30);
}

TEST(Vector4StaticMethods, Distance) {
    EXPECT_NEAR(Vector4::distance(Vector4(1, 2, 3, 4), Vector4(1, 2, 3, 4)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4::distance(Vector4(1, 2, 3, 4), Vector4(5, 6, 7, 8)), 4 * std::sqrt(4), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4::distance(Vector4(1, 2, 3, 4), Vector4(-1, -2, -3, -4)), 2 * std::sqrt(30), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4::distance(Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0)), 0, VELOCITY_MATH_EPSILON);
}

TEST(Vector4StaticMethods, DistanceSquared) {
    EXPECT_EQ(Vector4::distanceSquared(Vector4(1, 2, 3, 4), Vector4(1, 2, 3, 4)), 0);
    EXPECT_EQ(Vector4::distanceSquared(Vector4(1, 2, 3, 4), Vector4(5, 6, 7, 8)), 64);
    EXPECT_EQ(Vector4::distanceSquared(Vector4(1, 2, 3, 4), Vector4(-1, -2, -3, -4)), 120);
    EXPECT_EQ(Vector4::distanceSquared(Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0)), 0);
}

TEST(Vector4StaticMethods, Angle) {
    EXPECT_NEAR(Vector4::angle(Vector4(1, 2, 3, 4), Vector4(5, 6, 7, 8)), std::acos(70.0f / (std::sqrt(30) * std::sqrt(174))), 1e-3);
    EXPECT_NEAR(Vector4::angle(Vector4(1, 2, 3, 4), Vector4(1, 2, 3, 4)), 0, 1e-3);
    EXPECT_NEAR(Vector4::angle(Vector4(1, 2, 3, 4), Vector4(-1, -2, -3, -4)), Angles::PI, 1e-3);

    EXPECT_THROW(Vector4::angle(Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0)), std::runtime_error);
}

TEST(Vector4StaticMethods, Dot) {
    EXPECT_NEAR(Vector4::dot(Vector4(1, 2, 3, 4), Vector4(5, 6, 7, 8)), 70, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4::dot(Vector4(1, 0, 0, 0), Vector4(0, 1, 0, 0)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4::dot(Vector4(1, 0, 0, 0), Vector4(-1, 0, 0, 0)), -1, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector4::dot(Vector4(1, 2, 3, 4).normalize(), Vector4(1, 2, 3, 4).normalize()), 1, VELOCITY_MATH_EPSILON);
}

TEST(Vector4StaticMethods, Reflect) {
    expectNear(Vector4::reflect(Vector4(-1, -2, -3, -4), Vector4(0, 1, 0, 0)), Vector4(-1, 2, -3, -4));
    expectNear(Vector4::reflect(Vector4(0, 0, 0, 0), Vector4(0, 1, 0, 0)), Vector4(0, 0, 0, 0));
    expectNear(Vector4::reflect(Vector4(1, 2, 3, 4), Vector4(3, 4, 5, 6).normalize()), Vector4(-2.48837, -2.65116, -2.81395, -2.97674));

    EXPECT_THROW(Vector4::reflect(Vector4(1, 2, 3, 4), Vector4(0, 0, 0, 0)), std::runtime_error);
}

TEST(Vector4StaticMethods, Refract) {
    expectNear(Vector4::refract(Vector4(-1, -2, -3, -4).normalize(), Vector4(0, 1, 0, 0), 1.2f), Vector4(0, 0, 0, 0));
    expectNear(Vector4::refract(Vector4(1, 2, 3, 4).normalize(), Vector4(0, 1, 0, 0), 0.8f), Vector4(0.1461, -0.6673, 0.4382, 0.5842));
    expectNear(Vector4::refract(Vector4(1, 0, 0, 0), Vector4(0, 1, 0, 0), 1.2f), Vector4(0, 0, 0, 0));

    EXPECT_THROW(Vector4::refract(Vector4(0, 0, 0, 0), Vector4(1, 0, 0, 0), 1.2), std::runtime_error);
    EXPECT_THROW(Vector4::refract(Vector4(1, 0, 0, 0), Vector4(0, 0, 0, 0), 1.2), std::runtime_error);
}

TEST(Vector4StaticMethods, Min) {
    EXPECT_EQ(Vector4::min(Vector4(1, 2, 3, 4), Vector4(0, 3, 4, 5)), Vector4(0, 2, 3, 4));
    EXPECT_EQ(Vector4::min(Vector4(-1, 2, 3, 4), Vector4(0, -3, 4, 5)), Vector4(-1, -3, 3, 4));
    EXPECT_EQ(Vector4::min(Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0)), Vector4(0, 0, 0, 0));
}

TEST(Vector4StaticMethods, Max) {
    EXPECT_EQ(Vector4::max(Vector4(1, 2, 3, 4), Vector4(0, 3, 4, 5)), Vector4(1, 3, 4, 5));
    EXPECT_EQ(Vector4::max(Vector4(-1, 2, 3, 4), Vector4(0, -3, 4, 5)), Vector4(0, 2, 4, 5));
    EXPECT_EQ(Vector4::max(Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0)), Vector4(0, 0, 0, 0));
}

TEST(Vector4StaticMethods, Abs) {
    EXPECT_EQ(Vector4::abs(Vector4(1, 2, 3, 4)), Vector4(1, 2, 3, 4));
    EXPECT_EQ(Vector4::abs(Vector4(0, 0, 0, 0)), Vector4(0, 0, 0, 0));
    EXPECT_EQ(Vector4::abs(Vector4(-1, -2, -3, -4)), Vector4(1, 2, 3, 4));
}

TEST(Vector4StaticMethods, Clamp) {
    EXPECT_EQ(Vector4::clamp(Vector4(1, 2, 3, 4), Vector4(-1, -1, -1, -1), Vector4(1, 1, 1, 1)), Vector4(1, 1, 1, 1));
    EXPECT_EQ(Vector4::clamp(Vector4(3, 4, 5, 6), Vector4(-1, -1, -1, -1), Vector4(5, 3, 4, 5)), Vector4(3, 3, 4, 5));
    EXPECT_EQ(Vector4::clamp(Vector4(-3, -4, -5, -6), Vector4(-5, -2, -4, -5), Vector4(5, 3, 3, 4)), Vector4(-3, -2, -4, -5));
}

TEST(Vector4StaticMethods, Lerp) {
    EXPECT_EQ(Vector4::lerp(Vector4(1, 0, 0, 0), Vector4(0, 1, 1, 1), 0), Vector4(1, 0, 0, 0));
    EXPECT_EQ(Vector4::lerp(Vector4(1, 0, 0, 0), Vector4(0, 1, 1, 1), 1), Vector4(0, 1, 1, 1));
    EXPECT_EQ(Vector4::lerp(Vector4(1, 2, 3, 4), Vector4(5, 6, 7, 8), 0.5), Vector4(3, 4, 5, 6));
    EXPECT_EQ(Vector4::lerp(Vector4(-1, 2, -3, 4), Vector4(5, -6, 7, -8), 0.6), Vector4(2.6, -2.8, 3, -3.2));
}

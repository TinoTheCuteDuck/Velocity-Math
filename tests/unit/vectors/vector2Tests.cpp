#include "math/angles.hpp"
#include "math/vectors/vector2.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

static void expectNear(const Vector2& actual, const Vector2& expected, const float tolerance = 1e-4) {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
}

TEST(Vector2Constructors, Constructors) {
    EXPECT_EQ(Vector2(), Vector2(0, 0));
    EXPECT_EQ(Vector2(1), Vector2(1, 1));
    EXPECT_EQ(Vector2(1, 2), Vector2(1, 2));

    float array[2] = {1, 2};
    EXPECT_EQ(Vector2(array), Vector2(1, 2));
}

TEST(Vector2StaticConstants, Constants) {
    EXPECT_EQ(Vector2::zero, Vector2(0, 0));
    EXPECT_EQ(Vector2::one, Vector2(1, 1));
    EXPECT_EQ(Vector2::right, Vector2(1, 0));
    EXPECT_EQ(Vector2::up, Vector2(0, 1));
}

TEST(Vector2Operators, Addition) {
    EXPECT_EQ(Vector2(1, 2) + Vector2(3, 4), Vector2(4, 6));
    EXPECT_EQ(Vector2(0, 0) + Vector2(0, 0), Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, -2) + Vector2(-3, 4), Vector2(-4, 2));

    Vector2 a(1, 2);
    a += Vector2(3, 4);
    EXPECT_EQ(a, Vector2(4, 6));

    Vector2 b(0, 0);
    b += Vector2(0, 0);
    EXPECT_EQ(b, Vector2(0, 0));

    Vector2 c(-1, -2);
    c += Vector2(-3, 4);
    EXPECT_EQ(c, Vector2(-4, 2));
}

TEST(Vector2Operators, Subtraction) {
    EXPECT_EQ(Vector2(1, 2) - Vector2(3, 4), Vector2(-2, -2));
    EXPECT_EQ(Vector2(0, 0) - Vector2(0, 0), Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, -2) - Vector2(-3, 4), Vector2(2, -6));

    Vector2 a(1, 2);
    a -= Vector2(3, 4);
    EXPECT_EQ(a, Vector2(-2, -2));

    Vector2 b(0, 0);
    b -= Vector2(0, 0);
    EXPECT_EQ(b, Vector2(0, 0));

    Vector2 c(-1, -2);
    c -= Vector2(-3, 4);
    EXPECT_EQ(c, Vector2(2, -6));
}

TEST(Vector2Operators, Multiplication) {
    EXPECT_EQ(Vector2(1, 2) * Vector2(3, 4), Vector2(3, 8));
    EXPECT_EQ(Vector2(0, 0) * Vector2(0, 0), Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, -2) * Vector2(-3, 4), Vector2(3, -8));

    Vector2 a(1, 2);
    a *= Vector2(3, 4);
    EXPECT_EQ(a, Vector2(3, 8));

    Vector2 b(0, 0);
    b *= Vector2(0, 0);
    EXPECT_EQ(b, Vector2(0, 0));

    Vector2 c(-1, -2);
    c *= Vector2(-3, 4);
    EXPECT_EQ(c, Vector2(3, -8));
}

TEST(Vector2Operators, Division) {
    EXPECT_EQ(Vector2(1, 2) / Vector2(3, 4), Vector2(1.0f / 3.0f, 2.0f / 4.0f));
    EXPECT_EQ(Vector2(-1, -2) / Vector2(-3, -4), Vector2(-1.0f / -3.0f, -2.0f / -4.0f));

    Vector2 a(1, 2);
    a /= Vector2(3, 4);
    EXPECT_EQ(a, Vector2(1.0f / 3.0f, 2.0f / 4.0f));

    Vector2 b(-1, -2);
    b /= Vector2(-3, -4);
    EXPECT_EQ(b, Vector2(-1.0f / -3.0f, -2.0f / -4.0f));

    Vector2 c(1, 2);
    EXPECT_THROW(c / Vector2(0, 4), std::runtime_error);
    EXPECT_THROW(c / Vector2(3, 0), std::runtime_error);
    EXPECT_THROW(c / Vector2(0, 0), std::runtime_error);

    EXPECT_THROW(c /= Vector2(0, 4), std::runtime_error);
    EXPECT_THROW(c /= Vector2(3, 0), std::runtime_error);
    EXPECT_THROW(c /= Vector2(0, 0), std::runtime_error);
}

TEST(Vector2ScalarOperators, Addition) {
    EXPECT_EQ(Vector2(1, 2) + 2.0f, Vector2(3, 4));
    EXPECT_EQ(Vector2(0, 0) + 0.0f, Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, -2) + -2.0f, Vector2(-3, -4));

    Vector2 a(1, 2);
    a += 2.0f;
    EXPECT_EQ(a, Vector2(3, 4));

    Vector2 b(0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Vector2(0, 0));

    Vector2 c(-1, -2);
    c += -2.0f;
    EXPECT_EQ(c, Vector2(-3, -4));
}

TEST(Vector2ScalarOperators, Subtraction) {
    EXPECT_EQ(Vector2(1, 2) - 2.0f, Vector2(-1, 0));
    EXPECT_EQ(Vector2(0, 0) - 0.0f, Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, -2) - -2.0f, Vector2(1, 0));

    Vector2 a(1, 2);
    a -= 2.0f;
    EXPECT_EQ(a, Vector2(-1, 0));

    Vector2 b(0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Vector2(0, 0));

    Vector2 c(-1, -2);
    c -= -2.0f;
    EXPECT_EQ(c, Vector2(1, 0));
}

TEST(Vector2ScalarOperators, Multiplication) {
    EXPECT_EQ(Vector2(1, 2) * 2.0f, Vector2(2, 4));
    EXPECT_EQ(Vector2(0, 0) * 0.0f, Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, -2) * -2.0f, Vector2(2, 4));

    Vector2 a(1, 2);
    a *= 2.0f;
    EXPECT_EQ(a, Vector2(2, 4));

    Vector2 b(0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Vector2(0, 0));

    Vector2 c(-1, -2);
    c *= -2.0f;
    EXPECT_EQ(c, Vector2(2, 4));
}

TEST(Vector2ScalarOperators, Division) {
    EXPECT_EQ(Vector2(1, 2) / 2.0f, Vector2(0.5f, 1.0f));
    EXPECT_EQ(Vector2(-1, -2) / -2.0f, Vector2(0.5f, 1.0f));

    Vector2 a(1, 2);
    a /= 2.0f;
    EXPECT_EQ(a, Vector2(0.5f, 1.0f));

    Vector2 b(-1, -2);
    b /= -2.0f;
    EXPECT_EQ(b, Vector2(0.5f, 1.0f));

    Vector2 c(1, 2);
    EXPECT_THROW(c / 0.0f, std::runtime_error);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
}

TEST(Vector2IncrementOperators, PrefixIncrement) {
    Vector2 a(1, 2);
    EXPECT_EQ(++a, Vector2(2, 3));
    EXPECT_EQ(a, Vector2(2, 3));

    Vector2 b(0, 0);
    EXPECT_EQ(++b, Vector2(1, 1));
    EXPECT_EQ(b, Vector2(1, 1));

    Vector2 c(-1, -2);
    EXPECT_EQ(++c, Vector2(0, -1));
    EXPECT_EQ(c, Vector2(0, -1));
}

TEST(Vector2IncrementOperators, PrefixDecrement) {
    Vector2 a(1, 2);
    EXPECT_EQ(--a, Vector2(0, 1));
    EXPECT_EQ(a, Vector2(0, 1));

    Vector2 b(0, 0);
    EXPECT_EQ(--b, Vector2(-1, -1));
    EXPECT_EQ(b, Vector2(-1, -1));

    Vector2 c(-1, -2);
    EXPECT_EQ(--c, Vector2(-2, -3));
    EXPECT_EQ(c, Vector2(-2, -3));
}

TEST(Vector2IncrementOperators, PostfixIncrement) {
    Vector2 a(1, 2);
    EXPECT_EQ(a++, Vector2(1, 2));
    EXPECT_EQ(a, Vector2(2, 3));

    Vector2 b(0, 0);
    EXPECT_EQ(b++, Vector2(0, 0));
    EXPECT_EQ(b, Vector2(1, 1));

    Vector2 c(-1, -2);
    EXPECT_EQ(c++, Vector2(-1, -2));
    EXPECT_EQ(c, Vector2(0, -1));
}

TEST(Vector2IncrementOperators, PostfixDecrement) {
    Vector2 a(1, 2);
    EXPECT_EQ(a--, Vector2(1, 2));
    EXPECT_EQ(a, Vector2(0, 1));

    Vector2 b(0, 0);
    EXPECT_EQ(b--, Vector2(0, 0));
    EXPECT_EQ(b, Vector2(-1, -1));

    Vector2 c(-1, -2);
    EXPECT_EQ(c--, Vector2(-1, -2));
    EXPECT_EQ(c, Vector2(-2, -3));
}

TEST(Vector2TernaryOperator, Ternary) {
    EXPECT_EQ(-Vector2(1, 2), Vector2(-1, -2));
    EXPECT_EQ(-Vector2(0, 0), Vector2(0, 0));
    EXPECT_EQ(-Vector2(-1, 2), Vector2(1, -2));
}

TEST(Vector2SubscriptOperators, Subscript) {
    Vector2 a(1, 2);
    EXPECT_EQ(a[0], a.x);
    EXPECT_EQ(a[1], a.y);
    EXPECT_EQ(a[0] += 1, 2);
    EXPECT_EQ(a[1] += 1, 3);

    Vector2 b(0, 0);
    EXPECT_EQ(b[0], b.x);
    EXPECT_EQ(b[1], b.y);

    Vector2 c(-1, -2);
    EXPECT_EQ(c[0], c.x);
    EXPECT_EQ(c[1], c.y);

    EXPECT_THROW(a[2], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(Vector2SubscriptOperators, ConstSubscript) {
    const Vector2 a(1, 2);
    EXPECT_EQ(a[0], a.x);
    EXPECT_EQ(a[1], a.y);

    const Vector2 b(0, 0);
    EXPECT_EQ(b[0], b.x);
    EXPECT_EQ(b[1], b.y);

    const Vector2 c(-1, -2);
    EXPECT_EQ(c[0], c.x);
    EXPECT_EQ(c[1], c.y);

    EXPECT_THROW(a[2], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(Vector2OstreamOperator, Ostream) {
    Vector2 a(1, 2);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "(1, 2)");

    Vector2 b(0, 0);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "(0, 0)");

    Vector2 c(-1, -2);
    std::ostringstream cOS{};
    cOS << c;
    EXPECT_EQ(cOS.str(), "(-1, -2)");
}

TEST(Vector2MemberMethods, Normalize) {
    EXPECT_EQ(Vector2(1, 0).normalize(), Vector2(1, 0));
    EXPECT_EQ(Vector2(1, 2).normalize(), Vector2(1.0f / std::sqrt(5), 2.0f / std::sqrt(5)));
    EXPECT_EQ(Vector2(-1, -2).normalize(), Vector2(-1.0f / std::sqrt(5), -2.0f / std::sqrt(5)));

    EXPECT_THROW(Vector2(0, 0).normalize(), std::runtime_error);
}

TEST(Vector2MemberMethods, Normalized) {
    Vector2 a(1, 0);
    EXPECT_EQ(a.normalized(), Vector2(1, 0));
    EXPECT_EQ(a, Vector2(1, 0));

    Vector2 b(1, 2);
    EXPECT_EQ(b.normalized(), Vector2(1.0f / std::sqrt(5), 2.0f / std::sqrt(5)));
    EXPECT_EQ(b, Vector2(1, 2));

    Vector2 c(-1, -2);
    EXPECT_EQ(c.normalized(), Vector2(-1.0f / std::sqrt(5), -2.0f / std::sqrt(5)));
    EXPECT_EQ(c, Vector2(-1, -2));

    EXPECT_THROW(Vector2 d = Vector2(0, 0).normalized(), std::runtime_error);
}

TEST(Vector2MemberMethods, Reciprocal) {
    EXPECT_EQ(Vector2(1, 2).reciprocal(), Vector2(1.0f / 1.0f, 1.0f / 2.0f));
    EXPECT_EQ(Vector2(0, 0).reciprocal(), Vector2(0, 0));
    EXPECT_EQ(Vector2(-1, 0).reciprocal(), Vector2(1.0f / -1.0f, 0));
}

TEST(Vector2MemberMethods, Length) {
    EXPECT_NEAR(Vector2(1, 2).length(), std::sqrt(5), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2(0, 0).length(), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2(-1, -2).length(), std::sqrt(5), VELOCITY_MATH_EPSILON);
}

TEST(Vector2MemberMethods, LengthSquared) {
    EXPECT_EQ(Vector2(1, 2).lengthSquared(), 5);
    EXPECT_EQ(Vector2(0, 0).lengthSquared(), 0);
    EXPECT_EQ(Vector2(-1, -2).lengthSquared(), 5);
}

TEST(Vector2StaticMethods, Distance) {
    EXPECT_NEAR(Vector2::distance(Vector2(1, 2), Vector2(1, 2)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2::distance(Vector2(1, 2), Vector2(3, 4)), 2 * std::sqrt(2), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2::distance(Vector2(1, 2), Vector2(-1, -2)), 2 * std::sqrt(5), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2::distance(Vector2(0, 0), Vector2(0, 0)), 0, VELOCITY_MATH_EPSILON);
}

TEST(Vector2StaticMethods, DistanceSquared) {
    EXPECT_EQ(Vector2::distanceSquared(Vector2(1, 2), Vector2(1, 2)), 0);
    EXPECT_EQ(Vector2::distanceSquared(Vector2(1, 2), Vector2(3, 4)), 8);
    EXPECT_EQ(Vector2::distanceSquared(Vector2(1, 2), Vector2(-1, -2)), 20);
    EXPECT_EQ(Vector2::distanceSquared(Vector2(0, 0), Vector2(0, 0)), 0);
}

TEST(Vector2StaticMethods, Angle) {
    EXPECT_NEAR(Vector2::angle(Vector2(1, 2), Vector2(3, 4)), std::acos(11.0f / (5 * std::sqrt(5))), 1e-3);
    EXPECT_NEAR(Vector2::angle(Vector2(1, 2), Vector2(1, 2)), 0, 1e-3);
    EXPECT_NEAR(Vector2::angle(Vector2(1, 2), Vector2(-1, -2)), Angles::PI, 1e-3);

    EXPECT_THROW(Vector2::angle(Vector2(0, 0), Vector2(0, 0)), std::runtime_error);
}

TEST(Vector2StaticMethods, Dot) {
    EXPECT_NEAR(Vector2::dot(Vector2(1, 2), Vector2(3, 4)), 11, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2::dot(Vector2(1, 0), Vector2(0, 1)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2::dot(Vector2(1, 0), Vector2(-1, 0)), -1, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector2::dot(Vector2(1, 2).normalize(), Vector2(1, 2).normalize()), 1, VELOCITY_MATH_EPSILON);
}

TEST(Vector2StaticMethods, Reflect) {
    expectNear(Vector2::reflect(Vector2(-1, -2), Vector2(0, 1)), Vector2(-1, 2));
    expectNear(Vector2::reflect(Vector2(0, 0), Vector2(0, 1)), Vector2(0, 0));
    expectNear(Vector2::reflect(Vector2(1, 2), Vector2(3, 4).normalize()), Vector2(-1.64, -1.52));

    EXPECT_THROW(Vector2::reflect(Vector2(1, 2), Vector2(0, 0)), std::runtime_error);
}

TEST(Vector2StaticMethods, Refract) {
    expectNear(Vector2::refract(Vector2(-1, -2).normalize(), Vector2(0, 1), 1.2f), Vector2(-0.5367, -0.8438));
    expectNear(Vector2::refract(Vector2(1, 2).normalize(), Vector2(0, 1), 0.8f), Vector2(0.3578, -0.9338));
    expectNear(Vector2::refract(Vector2(1, 0), Vector2(0, 1), 1.2f), Vector2(0, 0));

    EXPECT_THROW(Vector2::refract(Vector2(0, 0), Vector2(1, 0), 1.2), std::runtime_error);
    EXPECT_THROW(Vector2::refract(Vector2(1, 0), Vector2(0, 0), 1.2), std::runtime_error);
}

TEST(Vector2StaticMethods, Min) {
    EXPECT_EQ(Vector2::min(Vector2(1, 2), Vector2(0, 3)), Vector2(0, 2));
    EXPECT_EQ(Vector2::min(Vector2(-1, 2), Vector2(0, -3)), Vector2(-1, -3));
    EXPECT_EQ(Vector2::min(Vector2(0, 0), Vector2(0, 0)), Vector2(0, 0));
}

TEST(Vector2StaticMethods, Max) {
    EXPECT_EQ(Vector2::max(Vector2(1, 2), Vector2(0, 3)), Vector2(1, 3));
    EXPECT_EQ(Vector2::max(Vector2(-1, 2), Vector2(0, -3)), Vector2(0, 2));
    EXPECT_EQ(Vector2::max(Vector2(0, 0), Vector2(0, 0)), Vector2(0, 0));
}

TEST(Vector2StaticMethods, Abs) {
    EXPECT_EQ(Vector2::abs(Vector2(1, 2)), Vector2(1, 2));
    EXPECT_EQ(Vector2::abs(Vector2(0, 0)), Vector2(0, 0));
    EXPECT_EQ(Vector2::abs(Vector2(-1, -2)), Vector2(1, 2));
}

TEST(Vector2StaticMethods, Clamp) {
    EXPECT_EQ(Vector2::clamp(Vector2(1, 2), Vector2(-1, -1), Vector2(1, 1)), Vector2(1, 1));
    EXPECT_EQ(Vector2::clamp(Vector2(3, 4), Vector2(-1, -1), Vector2(5, 3)), Vector2(3, 3));
    EXPECT_EQ(Vector2::clamp(Vector2(-3, -4), Vector2(-5, -2), Vector2(5, 3)), Vector2(-3, -2));
}

TEST(Vector2StaticMethods, Lerp) {
    EXPECT_EQ(Vector2::lerp(Vector2(1, 0), Vector2(0, 1), 0), Vector2(1, 0));
    EXPECT_EQ(Vector2::lerp(Vector2(1, 0), Vector2(0, 1), 1), Vector2(0, 1));
    EXPECT_EQ(Vector2::lerp(Vector2(1, 2), Vector2(3, 4), 0.5), Vector2(2, 3));
    EXPECT_EQ(Vector2::lerp(Vector2(-1, 2), Vector2(3, -4), 0.6), Vector2(1.4, -1.6));
}
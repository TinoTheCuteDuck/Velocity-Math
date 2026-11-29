#include "math/vectors/vector3.hpp"
#include "math/angles.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

static void expectNear(const Vector3& actual, const Vector3& expected, const float tolerance = 1e-4) {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
}

TEST(Vector3Constructors, Constructors) {
    EXPECT_EQ(Vector3(), Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(1), Vector3(1, 1, 1));
    EXPECT_EQ(Vector3(1, 2, 3), Vector3(1, 2, 3));
    EXPECT_EQ(Vector3(Vector2(1, 2), 3), Vector3(1, 2, 3));
    EXPECT_EQ(Vector3(1, Vector2(2, 3)), Vector3(1, 2, 3));

    float array[3] = {1, 2, 3};
    EXPECT_EQ(Vector3(array), Vector3(1, 2, 3));
}

TEST(Vector3StaticConstants, Constants) {
    EXPECT_EQ(Vector3::zero, Vector3(0, 0, 0));
    EXPECT_EQ(Vector3::one, Vector3(1, 1, 1));
    EXPECT_EQ(Vector3::right, Vector3(1, 0, 0));
    EXPECT_EQ(Vector3::up, Vector3(0, 1, 0));
    EXPECT_EQ(Vector3::forward, Vector3(0, 0, -1));
}

TEST(Vector3Operators, Addition) {
    EXPECT_EQ(Vector3(1, 2, 3) + Vector3(4, 5, 6), Vector3(5, 7, 9));
    EXPECT_EQ(Vector3(0, 0, 0) + Vector3(0, 0, 0), Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, -2, -3) + Vector3(-4, 5, 6), Vector3(-5, 3, 3));

    Vector3 a(1, 2, 3);
    a += Vector3(4, 5, 6);
    EXPECT_EQ(a, Vector3(5, 7, 9));

    Vector3 b(0, 0, 0);
    b += Vector3(0, 0, 0);
    EXPECT_EQ(b, Vector3(0, 0, 0));

    Vector3 c(-1, -2, -3);
    c += Vector3(-4, 5, 6);
    EXPECT_EQ(c, Vector3(-5, 3, 3));
}

TEST(Vector3Operators, Subtraction) {
    EXPECT_EQ(Vector3(1, 2, 3) - Vector3(4, 5, 6), Vector3(-3, -3, -3));
    EXPECT_EQ(Vector3(0, 0, 0) - Vector3(0, 0, 0), Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, -2, -3) - Vector3(-4, 5, 6), Vector3(3, -7, -9));

    Vector3 a(1, 2, 3);
    a -= Vector3(4, 5, 6);
    EXPECT_EQ(a, Vector3(-3, -3, -3));

    Vector3 b(0, 0, 0);
    b -= Vector3(0, 0, 0);
    EXPECT_EQ(b, Vector3(0, 0, 0));

    Vector3 c(-1, -2, -3);
    c -= Vector3(-4, 5, 6);
    EXPECT_EQ(c, Vector3(3, -7, -9));
}

TEST(Vector3Operators, Multiplication) {
    EXPECT_EQ(Vector3(1, 2, 3) * Vector3(4, 5, 6), Vector3(4, 10, 18));
    EXPECT_EQ(Vector3(0, 0, 0) * Vector3(0, 0, 0), Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, -2, -3) * Vector3(-4, 5, 6), Vector3(4, -10, -18));

    Vector3 a(1, 2, 3);
    a *= Vector3(4, 5, 6);
    EXPECT_EQ(a, Vector3(4, 10, 18));

    Vector3 b(0, 0, 0);
    b *= Vector3(0, 0, 0);
    EXPECT_EQ(b, Vector3(0, 0, 0));

    Vector3 c(-1, -2, -3);
    c *= Vector3(-4, 5, 6);
    EXPECT_EQ(c, Vector3(4, -10, -18));
}

TEST(Vector3Operators, Division) {
    EXPECT_EQ(Vector3(1, 2, 3) / Vector3(4, 5, 6), Vector3(1.0f / 4.0f, 2.0f / 5.0f, 3.0f / 6.0f));
    EXPECT_EQ(Vector3(-1, -2, -3) / Vector3(-4, -5, -6), Vector3(-1.0f / -4.0f, -2.0f / -5.0f, -3.0f / -6.0f));

    Vector3 a(1, 2, 3);
    a /= Vector3(4, 5, 6);
    EXPECT_EQ(a, Vector3(1.0f / 4.0f, 2.0f / 5.0f, 3.0f / 6.0f));

    Vector3 b(-1, -2, -3);
    b /= Vector3(-4, -5, -6);
    EXPECT_EQ(b, Vector3(-1.0f / -4.0f, -2.0f / -5.0f, -3.0f / -6.0f));

    Vector3 c(1, 2, 3);
    EXPECT_THROW(c / Vector3(0, 5, 6), std::runtime_error);
    EXPECT_THROW(c / Vector3(4, 0, 6), std::runtime_error);
    EXPECT_THROW(c / Vector3(4, 5, 0), std::runtime_error);
    EXPECT_THROW(c / Vector3(0, 0, 0), std::runtime_error);

    EXPECT_THROW(c /= Vector3(0, 5, 6), std::runtime_error);
    EXPECT_THROW(c /= Vector3(4, 0, 6), std::runtime_error);
    EXPECT_THROW(c /= Vector3(4, 5, 0), std::runtime_error);
    EXPECT_THROW(c /= Vector3(0, 0, 0), std::runtime_error);
}

TEST(Vector3ScalarOperators, Addition) {
    EXPECT_EQ(Vector3(1, 2, 3) + 2.0f, Vector3(3, 4, 5));
    EXPECT_EQ(Vector3(0, 0, 0) + 0.0f, Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, -2, -3) + -2.0f, Vector3(-3, -4, -5));

    Vector3 a(1, 2, 3);
    a += 2.0f;
    EXPECT_EQ(a, Vector3(3, 4, 5));

    Vector3 b(0, 0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Vector3(0, 0, 0));

    Vector3 c(-1, -2, -3);
    c += -2.0f;
    EXPECT_EQ(c, Vector3(-3, -4, -5));
}

TEST(Vector3ScalarOperators, Subtraction) {
    EXPECT_EQ(Vector3(1, 2, 3) - 2.0f, Vector3(-1, 0, 1));
    EXPECT_EQ(Vector3(0, 0, 0) - 0.0f, Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, -2, -3) - -2.0f, Vector3(1, 0, -1));

    Vector3 a(1, 2, 3);
    a -= 2.0f;
    EXPECT_EQ(a, Vector3(-1, 0, 1));

    Vector3 b(0, 0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Vector3(0, 0, 0));

    Vector3 c(-1, -2, -3);
    c -= -2.0f;
    EXPECT_EQ(c, Vector3(1, 0, -1));
}

TEST(Vector3ScalarOperators, Multiplication) {
    EXPECT_EQ(Vector3(1, 2, 3) * 2.0f, Vector3(2, 4, 6));
    EXPECT_EQ(Vector3(0, 0, 0) * 0.0f, Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, -2, -3) * -2.0f, Vector3(2, 4, 6));

    Vector3 a(1, 2, 3);
    a *= 2.0f;
    EXPECT_EQ(a, Vector3(2, 4, 6));

    Vector3 b(0, 0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Vector3(0, 0, 0));

    Vector3 c(-1, -2, -3);
    c *= -2.0f;
    EXPECT_EQ(c, Vector3(2, 4, 6));
}

TEST(Vector3ScalarOperators, Division) {
    EXPECT_EQ(Vector3(1, 2, 3) / 2.0f, Vector3(0.5f, 1.0f, 1.5f));
    EXPECT_EQ(Vector3(-1, -2, -3) / -2.0f, Vector3(0.5f, 1.0f, 1.5f));

    Vector3 a(1, 2, 3);
    a /= 2.0f;
    EXPECT_EQ(a, Vector3(0.5f, 1.0f, 1.5f));

    Vector3 b(-1, -2, -3);
    b /= -2.0f;
    EXPECT_EQ(b, Vector3(0.5f, 1.0f, 1.5f));

    Vector3 c(1, 2, 3);
    EXPECT_THROW(c / 0.0f, std::runtime_error);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
}

TEST(Vector3IncrementOperators, PrefixIncrement) {
    Vector3 a(1, 2, 3);
    EXPECT_EQ(++a, Vector3(2, 3, 4));
    EXPECT_EQ(a, Vector3(2, 3, 4));

    Vector3 b(0, 0, 0);
    EXPECT_EQ(++b, Vector3(1, 1, 1));
    EXPECT_EQ(b, Vector3(1, 1, 1));

    Vector3 c(-1, -2, -3);
    EXPECT_EQ(++c, Vector3(0, -1, -2));
    EXPECT_EQ(c, Vector3(0, -1, -2));
}

TEST(Vector3IncrementOperators, PrefixDecrement) {
    Vector3 a(1, 2, 3);
    EXPECT_EQ(--a, Vector3(0, 1, 2));
    EXPECT_EQ(a, Vector3(0, 1, 2));

    Vector3 b(0, 0, 0);
    EXPECT_EQ(--b, Vector3(-1, -1, -1));
    EXPECT_EQ(b, Vector3(-1, -1, -1));

    Vector3 c(-1, -2, -3);
    EXPECT_EQ(--c, Vector3(-2, -3, -4));
    EXPECT_EQ(c, Vector3(-2, -3, -4));
}

TEST(Vector3IncrementOperators, PostfixIncrement) {
    Vector3 a(1, 2, 3);
    EXPECT_EQ(a++, Vector3(1, 2, 3));
    EXPECT_EQ(a, Vector3(2, 3, 4));

    Vector3 b(0, 0, 0);
    EXPECT_EQ(b++, Vector3(0, 0, 0));
    EXPECT_EQ(b, Vector3(1, 1, 1));

    Vector3 c(-1, -2, -3);
    EXPECT_EQ(c++, Vector3(-1, -2, -3));
    EXPECT_EQ(c, Vector3(0, -1, -2));
}

TEST(Vector3IncrementOperators, PostfixDecrement) {
    Vector3 a(1, 2, 3);
    EXPECT_EQ(a--, Vector3(1, 2, 3));
    EXPECT_EQ(a, Vector3(0, 1, 2));

    Vector3 b(0, 0, 0);
    EXPECT_EQ(b--, Vector3(0, 0, 0));
    EXPECT_EQ(b, Vector3(-1, -1, -1));

    Vector3 c(-1, -2, -3);
    EXPECT_EQ(c--, Vector3(-1, -2, -3));
    EXPECT_EQ(c, Vector3(-2, -3, -4));
}

TEST(Vector3TernaryOperator, Ternary) {
    EXPECT_EQ(-Vector3(1, 2, 3), Vector3(-1, -2, -3));
    EXPECT_EQ(-Vector3(0, 0, 0), Vector3(0, 0, 0));
    EXPECT_EQ(-Vector3(-1, 2, -3), Vector3(1, -2, 3));
}

TEST(Vector3SubscriptOperators, Subscript) {
    Vector3 a(1, 2, 3);
    EXPECT_EQ(a[0], a.x);
    EXPECT_EQ(a[1], a.y);
    EXPECT_EQ(a[2], a.z);
    EXPECT_EQ(a[0] += 1, 2);
    EXPECT_EQ(a[1] += 1, 3);
    EXPECT_EQ(a[2] += 1, 4);

    Vector3 b(0, 0, 0);
    EXPECT_EQ(b[0], b.x);
    EXPECT_EQ(b[1], b.y);
    EXPECT_EQ(b[2], b.z);

    Vector3 c(-1, -2, -3);
    EXPECT_EQ(c[0], c.x);
    EXPECT_EQ(c[1], c.y);
    EXPECT_EQ(c[2], c.z);

    EXPECT_THROW(a[3], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(Vector3SubscriptOperators, ConstSubscript) {
    const Vector3 a(1, 2, 3);
    EXPECT_EQ(a[0], a.x);
    EXPECT_EQ(a[1], a.y);
    EXPECT_EQ(a[2], a.z);

    const Vector3 b(0, 0, 0);
    EXPECT_EQ(b[0], b.x);
    EXPECT_EQ(b[1], b.y);
    EXPECT_EQ(b[2], b.z);

    const Vector3 c(-1, -2, -3);
    EXPECT_EQ(c[0], c.x);
    EXPECT_EQ(c[1], c.y);
    EXPECT_EQ(c[2], c.z);

    EXPECT_THROW(a[3], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(Vector3OstreamOperator, Ostream) {
    Vector3 a(1, 2, 3);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "(1, 2, 3)");

    Vector3 b(0, 0, 0);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "(0, 0, 0)");

    Vector3 c(-1, -2, -3);
    std::ostringstream cOS{};
    cOS << c;
    EXPECT_EQ(cOS.str(), "(-1, -2, -3)");
}

TEST(Vector3MemberMethods, Normalize) {
    EXPECT_EQ(Vector3(1, 0, 0).normalize(), Vector3(1, 0, 0));
    EXPECT_EQ(Vector3(1, 2, 3).normalize(),
              Vector3(1.0f / std::sqrt(14), 2.0f / std::sqrt(14), 3.0f / std::sqrt(14)));
    EXPECT_EQ(Vector3(-1, -2, -3).normalize(),
              Vector3(-1.0f / std::sqrt(14), -2.0f / std::sqrt(14), -3.0f / std::sqrt(14)));

    EXPECT_THROW(Vector3(0, 0, 0).normalize(), std::runtime_error);
}

TEST(Vector3MemberMethods, Normalized) {
    Vector3 a(1, 0, 0);
    EXPECT_EQ(a.normalized(), Vector3(1, 0, 0));
    EXPECT_EQ(a, Vector3(1, 0, 0));

    Vector3 b(1, 2, 3);
    EXPECT_EQ(b.normalized(),
              Vector3(1.0f / std::sqrt(14), 2.0f / std::sqrt(14), 3.0f / std::sqrt(14)));
    EXPECT_EQ(b, Vector3(1, 2, 3));

    Vector3 c(-1, -2, -3);
    EXPECT_EQ(c.normalized(),
              Vector3(-1.0f / std::sqrt(14), -2.0f / std::sqrt(14), -3.0f / std::sqrt(14)));
    EXPECT_EQ(c, Vector3(-1, -2, -3));

    EXPECT_THROW(Vector3 d = Vector3(0, 0, 0).normalized(), std::runtime_error);
}

TEST(Vector3MemberMethods, Reciprocal) {
    EXPECT_EQ(Vector3(1, 2, 3).reciprocal(),
              Vector3(1.0f / 1.0f, 1.0f / 2.0f, 1.0f / 3.0f));
    EXPECT_EQ(Vector3(0, 0, 0).reciprocal(), Vector3(0, 0, 0));
    EXPECT_EQ(Vector3(-1, 0, 3).reciprocal(), Vector3(1.0f / -1.0f, 0, 1.0f / 3.0f));
}

TEST(Vector3MemberMethods, Length) {
    EXPECT_NEAR(Vector3(1, 2, 3).length(), std::sqrt(14), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3(0, 0, 0).length(), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3(-1, -2, -3).length(), std::sqrt(14), VELOCITY_MATH_EPSILON);
}

TEST(Vector3MemberMethods, LengthSquared) {
    EXPECT_EQ(Vector3(1, 2, 3).lengthSquared(), 14);
    EXPECT_EQ(Vector3(0, 0, 0).lengthSquared(), 0);
    EXPECT_EQ(Vector3(-1, -2, -3).lengthSquared(), 14);
}

TEST(Vector3StaticMethods, Distance) {
    EXPECT_NEAR(Vector3::distance(Vector3(1, 2, 3), Vector3(1, 2, 3)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3::distance(Vector3(1, 2, 3), Vector3(4, 5, 6)), 3 * std::sqrt(3), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3::distance(Vector3(1, 2, 3), Vector3(-1, -2, -3)), 2 * std::sqrt(14), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3::distance(Vector3(0, 0, 0), Vector3(0, 0, 0)), 0, VELOCITY_MATH_EPSILON);
}

TEST(Vector3StaticMethods, DistanceSquared) {
    EXPECT_EQ(Vector3::distanceSquared(Vector3(1, 2, 3), Vector3(1, 2, 3)), 0);
    EXPECT_EQ(Vector3::distanceSquared(Vector3(1, 2, 3), Vector3(4, 5, 6)), 27);
    EXPECT_EQ(Vector3::distanceSquared(Vector3(1, 2, 3), Vector3(-1, -2, -3)), 56);
    EXPECT_EQ(Vector3::distanceSquared(Vector3(0, 0, 0), Vector3(0, 0, 0)), 0);
}

TEST(Vector3StaticMethods, Angle) {
    EXPECT_NEAR(Vector3::angle(Vector3(1, 2, 3), Vector3(4, 5, 6)), std::acos(32.0f / (std::sqrt(14) * std::sqrt(77))), 1e-3);
    EXPECT_NEAR(Vector3::angle(Vector3(1, 2, 3), Vector3(1, 2, 3)), 0, 1e-3);
    EXPECT_NEAR(Vector3::angle(Vector3(1, 2, 3), Vector3(-1, -2, -3)), Angles::PI, 1e-3);

    EXPECT_THROW(Vector3::angle(Vector3(0, 0, 0), Vector3(0, 0, 0)), std::runtime_error);
}

TEST(Vector3StaticMethods, Dot) {
    EXPECT_NEAR(Vector3::dot(Vector3(1, 2, 3), Vector3(4, 5, 6)), 32, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3::dot(Vector3(1, 0, 0), Vector3(0, 1, 0)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3::dot(Vector3(1, 0, 0), Vector3(-1, 0, 0)), -1, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Vector3::dot(Vector3(1, 2, 3).normalize(), Vector3(1, 2, 3).normalize()), 1, VELOCITY_MATH_EPSILON);
}

TEST(Vector3StaticMethods, Cross) {
    EXPECT_EQ(Vector3::cross(Vector3(1, 0, 0), Vector3(0, 1, 0)), Vector3(0, 0, 1));
    EXPECT_EQ(Vector3::cross(Vector3(0, 1, 0), Vector3(1, 0, 0)), Vector3(0, 0, -1));
    EXPECT_EQ(Vector3::cross(Vector3(0, 0, 0), Vector3(0, 1, 0)), Vector3(0, 0, 0));
}

TEST(Vector3StaticMethods, Reflect) {
    expectNear(Vector3::reflect(Vector3(-1, -2, -3), Vector3(0, 1, 0)), Vector3(-1, 2, -3));
    expectNear(Vector3::reflect(Vector3(0, 0, 0), Vector3(0, 1, 0)), Vector3(0, 0, 0));
    expectNear(Vector3::reflect(Vector3(1, 2, 3), Vector3(3, 4, 5).normalize()), Vector3(-2.12, -2.16, -2.2));

    EXPECT_THROW(Vector3::reflect(Vector3(1, 2, 3), Vector3(0, 0, 0)), std::runtime_error);
}

TEST(Vector3StaticMethods, Refract) {
    expectNear(Vector3::refract(Vector3(-1, -2, -3).normalize(), Vector3(0, 1, 0), 1.2f), Vector3(0, 0, 0));
    expectNear(Vector3::refract(Vector3(1, 2, 3).normalize(), Vector3(0, 1, 0), 0.8f), Vector3(0.2138, -0.7368, 0.6414));
    expectNear(Vector3::refract(Vector3(1, 0, 0), Vector3(0, 1, 0), 1.2f), Vector3(0, 0, 0));

    EXPECT_THROW(Vector3::refract(Vector3(0, 0, 0), Vector3(1, 0, 0), 1.2), std::runtime_error);
    EXPECT_THROW(Vector3::refract(Vector3(1, 0, 0), Vector3(0, 0, 0), 1.2), std::runtime_error);
}

TEST(Vector3StaticMethods, Min) {
    EXPECT_EQ(Vector3::min(Vector3(1, 2, 3), Vector3(0, 3, 4)), Vector3(0, 2, 3));
    EXPECT_EQ(Vector3::min(Vector3(-1, 2, 3), Vector3(0, -3, 4)), Vector3(-1, -3, 3));
    EXPECT_EQ(Vector3::min(Vector3(0, 0, 0), Vector3(0, 0, 0)), Vector3(0, 0, 0));
}

TEST(Vector3StaticMethods, Max) {
    EXPECT_EQ(Vector3::max(Vector3(1, 2, 3), Vector3(0, 3, 4)), Vector3(1, 3, 4));
    EXPECT_EQ(Vector3::max(Vector3(-1, 2, 3), Vector3(0, -3, 4)), Vector3(0, 2, 4));
    EXPECT_EQ(Vector3::max(Vector3(0, 0, 0), Vector3(0, 0, 0)), Vector3(0, 0, 0));
}

TEST(Vector3StaticMethods, Abs) {
    EXPECT_EQ(Vector3::abs(Vector3(1, 2, 3)), Vector3(1, 2, 3));
    EXPECT_EQ(Vector3::abs(Vector3(0, 0, 0)), Vector3(0, 0, 0));
    EXPECT_EQ(Vector3::abs(Vector3(-1, -2, -3)), Vector3(1, 2, 3));
}

TEST(Vector3StaticMethods, Clamp) {
    EXPECT_EQ(Vector3::clamp(Vector3(1, 2, 3), Vector3(-1, -1, -1), Vector3(1, 1, 1)), Vector3(1, 1, 1));
    EXPECT_EQ(Vector3::clamp(Vector3(3, 4, 5), Vector3(-1, -1, -1), Vector3(5, 3, 4)), Vector3(3, 3, 4));
    EXPECT_EQ(Vector3::clamp(Vector3(-3, -4, -5), Vector3(-5, -2, -4), Vector3(5, 3, 3)), Vector3(-3, -2, -4));
}

TEST(Vector3StaticMethods, Lerp) {
    EXPECT_EQ(Vector3::lerp(Vector3(1, 0, 0), Vector3(0, 1, 1), 0), Vector3(1, 0, 0));
    EXPECT_EQ(Vector3::lerp(Vector3(1, 0, 0), Vector3(0, 1, 1), 1), Vector3(0, 1, 1));
    EXPECT_EQ(Vector3::lerp(Vector3(1, 2, 3), Vector3(4, 5, 6), 0.5), Vector3(2.5, 3.5, 4.5));
    EXPECT_EQ(Vector3::lerp(Vector3(-1, 2, -3), Vector3(4, -5, 6), 0.6), Vector3(2, -2.2, 2.4));
}

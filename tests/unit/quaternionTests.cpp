#include "math/angles.hpp"
#include "math/matrices/mat4.hpp"
#include "math/quaternion.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

static void expectNear(const Vector3& actual, const Vector3& expected, const float tolerance = 1e-4) {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
}

static void expectNear(const Quaternion& actual, const Quaternion& expected, const float tolerance = 1e-4) {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
    EXPECT_NEAR(actual.w, expected.w, tolerance);
}

TEST(QuaternionConstructors, Consturctors) {
    EXPECT_EQ(Quaternion(), Quaternion(0, 0, 0, 1));
    EXPECT_EQ(Quaternion(1, 0, 0, 0), Quaternion(1, 0, 0, 0));
    EXPECT_EQ(Quaternion(Vector2(0, 1), 0, 0), Quaternion(0, 1, 0, 0));
    EXPECT_EQ(Quaternion(0, Vector2(0, 1), 0), Quaternion(0, 0, 1, 0));
    EXPECT_EQ(Quaternion(0, 0, Vector2(0, 1)), Quaternion(0, 0, 0, 1));
    EXPECT_EQ(Quaternion(Vector2(0, 0), Vector2(1, 0)), Quaternion(0, 0, 1, 0));
    EXPECT_EQ(Quaternion(Vector3(0, 0, 1), 0), Quaternion(0, 0, 1, 0));
    EXPECT_EQ(Quaternion(0, Vector3(0, 0, 1)), Quaternion(0, 0, 0, 1));
    EXPECT_EQ(Quaternion(Vector4(0, 1, 0, 0)), Quaternion(0, 1, 0, 0));

    float array[4] = {0, 0, 1, 0};
    EXPECT_EQ(Quaternion(array), Quaternion(0, 0, 1, 0));
}

TEST(QuaternionStaticConstants, Constants) {
    EXPECT_EQ(Quaternion::zero, Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion::identity, Quaternion(0, 0, 0, 1));
}

TEST(QuaternionOperators, Addition) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) + Quaternion(5, 6, 7, 8), Quaternion(6, 8, 10, 12));
    EXPECT_EQ(Quaternion(0, 0, 0, 0) + Quaternion(0, 0, 0, 0), Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) + Quaternion(5, 6, -7, 8), Quaternion(6, 4, -4, 4));

    Quaternion a(1, 2, 3, 4);
    a += Quaternion(5, 6, 7, 8);
    EXPECT_EQ(a, Quaternion(6, 8, 10, 12));

    Quaternion b(0, 0, 0, 0);
    b += Quaternion(0, 0, 0, 0);
    EXPECT_EQ(b, Quaternion(0, 0, 0, 0));

    Quaternion c(1, -2, 3, -4);
    c += Quaternion(5, 6, -7, 8);
    EXPECT_EQ(c, Quaternion(6, 4, -4, 4));
}

TEST(QuaternionOperators, Subtraction) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) - Quaternion(5, 6, 7, 8), Quaternion(-4, -4, -4, -4));
    EXPECT_EQ(Quaternion(0, 0, 0, 0) - Quaternion(0, 0, 0, 0), Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) - Quaternion(5, 6, -7, 8), Quaternion(-4, -8, 10, -12));

    Quaternion a(1, 2, 3, 4);
    a -= Quaternion(5, 6, 7, 8);
    EXPECT_EQ(a, Quaternion(-4, -4, -4, -4));

    Quaternion b(0, 0, 0, 0);
    b -= Quaternion(0, 0, 0, 0);
    EXPECT_EQ(b, Quaternion(0, 0, 0, 0));

    Quaternion c(1, -2, 3, -4);
    c -= Quaternion(5, 6, -7, 8);
    EXPECT_EQ(c, Quaternion(-4, -8, 10, -12));
}

TEST(QuaternionOperators, Multiplication) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) * Quaternion(5, 6, 7, 8), Quaternion(24, 48, 48, -6));
    EXPECT_EQ(Quaternion(0, 0, 0, 0) * Quaternion(0, 0, 0, 0), Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) * Quaternion(5, 6, -7, 8), Quaternion(-16, -18, 68, -4));

    Quaternion a(1, 2, 3, 4);
    a *= Quaternion(5, 6, 7, 8);
    EXPECT_EQ(a, Quaternion(24, 48, 48, -6));

    Quaternion b(0, 0, 0, 0);
    b *= Quaternion(0, 0, 0, 0);
    EXPECT_EQ(b, Quaternion(0, 0, 0, 0));

    Quaternion c(1, -2, 3, -4);
    c *= Quaternion(5, 6, -7, 8);
    EXPECT_EQ(c, Quaternion(-16, -18, 68, -4));
}

TEST(QuaternionOperators, Division) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) / Quaternion(5, 6, 7, 8), Quaternion(-4.0f / 87.0f, -8.0f / 87.0f, 0, 35.0f / 87.0f));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) / Quaternion(5, 6, -7, 8), Quaternion(16.0f / 87.0f, -7.0f / 87.0f, -10.0f / 87.0f, -10.0f / 29.0f));

    Quaternion a(1, 2, 3, 4);
    a /= Quaternion(5, 6, 7, 8);
    EXPECT_EQ(a, Quaternion(-4.0f / 87.0f, -8.0f / 87.0f, 0, 35.0f / 87.0f));

    Quaternion b(1, -2, 3, -4);
    b /= Quaternion(5, 6, -7, 8);
    EXPECT_EQ(b, Quaternion(16.0f / 87.0f, -7.0f / 87.0f, -10.0f / 87.0f, -10.0f / 29.0f));

    Quaternion c(0, 0, 0, 0);
    EXPECT_THROW(c /= Quaternion(0, 0, 0, 0), std::runtime_error);
    EXPECT_THROW(Quaternion(0, 0, 0, 0) / Quaternion(0, 0, 0, 0), std::runtime_error);
}

TEST(QuaternionScalarOperators, Addition) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) + 2.0f, Quaternion(3, 4, 5, 6));
    EXPECT_EQ(Quaternion(0, 0, 0, 0) + 0.0f, Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) + -2.0f, Quaternion(-1, -4, 1, -6));

    Quaternion a(1, 2, 3, 4);
    a += 2.0f;
    EXPECT_EQ(a, Quaternion(3, 4, 5, 6));

    Quaternion b(0, 0, 0, 0);
    b += 0.0f;
    EXPECT_EQ(b, Quaternion(0, 0, 0, 0));

    Quaternion c(1, -2, 3, -4);
    c += -2.0f;
    EXPECT_EQ(c, Quaternion(-1, -4, 1, -6));
}

TEST(QuaternionScalarOperators, Subtraction) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) - 2.0f, Quaternion(-1, 0, 1, 2));
    EXPECT_EQ(Quaternion(0, 0, 0, 0) - 0.0f, Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) - -2.0f, Quaternion(3, 0, 5, -2));

    Quaternion a(1, 2, 3, 4);
    a -= 2.0f;
    EXPECT_EQ(a, Quaternion(-1, 0, 1, 2));

    Quaternion b(0, 0, 0, 0);
    b -= 0.0f;
    EXPECT_EQ(b, Quaternion(0, 0, 0, 0));

    Quaternion c(1, -2, 3, -4);
    c -= -2.0f;
    EXPECT_EQ(c, Quaternion(3, 0, 5, -2));
}

TEST(QuaternionScalarOperators, Multiplication) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) * 2.0f, Quaternion(2, 4, 6, 8));
    EXPECT_EQ(Quaternion(0, 0, 0, 0) * 0.0f, Quaternion(0, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) * -2.0f, Quaternion(-2, 4, -6, 8));

    Quaternion a(1, 2, 3, 4);
    a *= 2.0f;
    EXPECT_EQ(a, Quaternion(2, 4, 6, 8));

    Quaternion b(0, 0, 0, 0);
    b *= 0.0f;
    EXPECT_EQ(b, Quaternion(0, 0, 0, 0));

    Quaternion c(1, -2, 3, -4);
    c *= -2.0f;
    EXPECT_EQ(c, Quaternion(-2, 4, -6, 8));
}

TEST(QuaternionScalarOperators, Division) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) / 2.0f, Quaternion(0.5f, 1.0f, 1.5f, 2.0f));
    EXPECT_EQ(Quaternion(1, -2, 3, -4) / -2.0f, Quaternion(-0.5f, 1.0f, -1.5f, 2.0f));

    Quaternion a(1, 2, 3, 4);
    a /= 2.0f;
    EXPECT_EQ(a, Quaternion(0.5f, 1.0f, 1.5f, 2.0f));

    Quaternion b(1, -2, 3, -4);
    b /= -2.0f;
    EXPECT_EQ(b, Quaternion(-0.5f, 1.0f, -1.5f, 2.0f));

    Quaternion c(0, 0, 0, 0);
    EXPECT_THROW(c /= 0.0f, std::runtime_error);
    EXPECT_THROW(Quaternion(0, 0, 0, 0) / 0.0f, std::runtime_error);
}

TEST(QuaternionVectorOperators, Multiplication) {
    EXPECT_EQ(Quaternion::fromAxis(Vector3::up, Angles::toRadians(90)) * Vector3(Vector3::right), Vector3(0, 0, -1));
    EXPECT_EQ(Quaternion::fromAxis(Vector3::right, Angles::toRadians(90)) * Vector3(Vector3::forward), Vector3(0, 1, 0));
}

TEST(QuaternionTernaryOperator, Ternary) {
    EXPECT_EQ(-Quaternion(1, 2, 3, 4), Quaternion(-1, -2, -3, -4));
    EXPECT_EQ(-Quaternion(1, -2, -3, 0), Quaternion(-1, 2, 3, 0));
}

TEST(QuaternionSubscriptOperators, Subscript) {
    Quaternion a(1, 2, 3, 4);
    EXPECT_EQ(a[3], 4);
    EXPECT_EQ(a[0], 1);
    a[2] += 6;
    a[1] += 3;
    EXPECT_EQ(a[2], 9);
    EXPECT_EQ(a[1], 5);

    EXPECT_THROW(a[4], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(QuaternionSubscriptOperators, ConstSubscript) {
    constexpr Quaternion a(1, 2, 3, 4);
    EXPECT_EQ(a[3], 4);
    EXPECT_EQ(a[0], 1);

    EXPECT_THROW(a[4], std::runtime_error);
    EXPECT_THROW(a[-1], std::runtime_error);
}

TEST(QuaternionOstreamOperator, Ostream) {
    Quaternion a(1, 2, 3, 4);
    std::ostringstream aOS{};
    aOS << a;
    EXPECT_EQ(aOS.str(), "(1i, 2j, 3k, 4)");

    Quaternion b(-1, 0.00000000001f, 3, -4);
    std::ostringstream bOS{};
    bOS << b;
    EXPECT_EQ(bOS.str(), "(-1i, 0j, 3k, -4)");
}

TEST(QuaternionMemberMethods, Normalize) {
    EXPECT_EQ(Quaternion(1, 0, 0, 0).normalize(), Quaternion(1, 0, 0, 0));
    EXPECT_EQ(Quaternion(1, 1, 1, 1).normalize(), Quaternion(0.5f, 0.5f, 0.5f, 0.5f));

    EXPECT_THROW(Quaternion(0, 0, 0, 0).normalize(), std::runtime_error);
}

TEST(QuaternionMemberMethods, Normalized) {
    Quaternion a(1, 0, 0, 0);
    EXPECT_EQ(a.normalized(), Quaternion(1, 0, 0, 0));
    EXPECT_EQ(a, Quaternion(1, 0, 0, 0));

    Quaternion b(1, 1, 1, 1);
    EXPECT_EQ(b.normalized(), Quaternion(0.5f, 0.5f, 0.5f, 0.5f));
    EXPECT_EQ(b, Quaternion(1, 1, 1, 1));

    EXPECT_THROW(Quaternion d = Quaternion(0, 0, 0, 0).normalized(), std::runtime_error);
}

TEST(QuaternionMemberMethods, Conjugate) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4).conjugate(), Quaternion(-1, -2, -3, 4));

    Quaternion a = Quaternion::fromAxis(Vector3::up, Angles::toRadians(90));
    Quaternion aConjugate = a;
    aConjugate.conjugate();
    EXPECT_EQ(a * aConjugate, Quaternion(0, 0, 0, 1));
}

TEST(QuaternionMemberMethods, Conjugated) {
    Quaternion a(1, 2, 3, 4);
    EXPECT_EQ(Quaternion(1, 2, 3, 4).conjugate(), Quaternion(-1, -2, -3, 4));
    EXPECT_EQ(a, Quaternion(1, 2, 3, 4));

    Quaternion b = Quaternion::fromAxis(Vector3::up, Angles::toRadians(90));
    EXPECT_EQ(b * b.conjugated(), Quaternion(0, 0, 0, 1));
}

TEST(QuaternionMemberMethods, Invert) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) * Quaternion(1, 2, 3, 4).invert(), Quaternion(0, 0, 0, 1));

    Quaternion a(-2, 3, 1, 4);
    Quaternion aInv = a;
    aInv.invert();
    EXPECT_EQ(a * aInv, Quaternion(0, 0, 0, 1));

    EXPECT_THROW(Quaternion(0, 0, 0, 0).invert(), std::runtime_error);
}

TEST(QuaternionMemberMethods, Inverse) {
    EXPECT_EQ(Quaternion(1, 2, 3, 4) * Quaternion(1, 2, 3, 4).inverse(), Quaternion(0, 0, 0, 1));

    Quaternion a(-2, 3, 1, 4);
    EXPECT_EQ(a * a.inverse(), Quaternion(0, 0, 0, 1));
    EXPECT_EQ(a, Quaternion(-2, 3, 1, 4));

    EXPECT_THROW(Quaternion d = Quaternion(0, 0, 0, 0).inverse(), std::runtime_error);
}

TEST(QuaternionMemberMethods, Magnitude) {
    EXPECT_NEAR(Quaternion(1, 2, 3, 4).magnitude(), std::sqrt(30), VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Quaternion(-1, 0, -3, 6).magnitude(), std::sqrt(46), VELOCITY_MATH_EPSILON);

    EXPECT_EQ(Quaternion(0, 0, 0, 0).magnitude(), 0);
    EXPECT_NEAR(Quaternion(1, 2, 3, 4).normalize().magnitude(), 1, VELOCITY_MATH_EPSILON);
}

TEST(QuaternionMemberMethods, MagnitudeSquared) {
    EXPECT_NEAR(Quaternion(1, 2, 3, 4).magnitudeSquared(), 30, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Quaternion(-1, 0, -3, 6).magnitudeSquared(), 46, VELOCITY_MATH_EPSILON);

    EXPECT_EQ(Quaternion(0, 0, 0, 0).magnitudeSquared(), 0);
    EXPECT_NEAR(Quaternion(1, 2, 3, 4).normalize().magnitudeSquared(), 1, VELOCITY_MATH_EPSILON);
}

TEST(QuaternionMemberMethods, ToEuler) {
    expectNear(Quaternion(0.391904f, 0.200562f, 0.531976f, 0.723317f).toEuler() * Angles::radiansToDegrees, Vector3(30, 45, 60));
    expectNear(Quaternion::fromEuler(Vector3(0, 90, 0) * Angles::degreesToRadians).toEuler() * Angles::radiansToDegrees, Vector3(0, 90, 0));
    expectNear(Quaternion::fromEuler(Vector3(30, 90, 60) * Angles::degreesToRadians).toEuler() * Angles::radiansToDegrees, Vector3(90, 90, 0));
}

TEST(QuaternionMemberMethods, ToAxis) {
    EXPECT_EQ(Quaternion(1, 0, 0, 0).toAxis(), Vector4(1, 0, 0, Angles::PI));
    EXPECT_EQ(Quaternion(0, 0, 0, 1).toAxis(), Vector4(1, 0, 0, 0));
}

TEST(QuaternionStaticMethods, Dot) {
    EXPECT_NEAR(Quaternion::dot(Quaternion(1, 2, 3, 4), Quaternion(5, 6, 7, 8)), 70, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Quaternion::dot(Quaternion(1, 0, 0, 0), Quaternion(0, 1, 0, 0)), 0, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Quaternion::dot(Quaternion(1, 0, 0, 0), Quaternion(-1, 0, 0, 0)), -1, VELOCITY_MATH_EPSILON);
    EXPECT_NEAR(Quaternion::dot(Quaternion(1, 2, 3, 4).normalize(), Quaternion(1, 2, 3, 4).normalize()), 1, VELOCITY_MATH_EPSILON);
}

TEST(QuaternionStaticMethods, Pow) {
    expectNear(Quaternion::pow(Quaternion(1, 2, 3, 4).normalize(), 2), Quaternion(0.266667, 0.533333, 0.800000, 0.066667));
    expectNear(Quaternion::pow(Quaternion(1, 2, 3, 4).normalize(), -1), Quaternion(1, 2, 3, 4).normalize().invert());
    expectNear(Quaternion::pow(Quaternion(-1, 0, 4, 3).normalize(), 5), Quaternion(0.242534, 0.000000, -0.970137, -0.003481));
}

TEST(QuaternionStaticMethods, FromEuler) {
    expectNear(Quaternion::fromEuler(Vector3(90, 0, 0) * Angles::degreesToRadians), Quaternion(std::sqrt(2.0f) / 2.0f, 0, 0, std::sqrt(2.0f) / 2.0f));
    expectNear(Quaternion::fromEuler(Vector3(90, 90, 90) * Angles::degreesToRadians), Quaternion(std::sqrt(2.0f) / 2.0f, 0, std::sqrt(2.0f) / 2.0f, 0));
    expectNear(Quaternion::fromEuler(Vector3(90, 0, 180) * Angles::degreesToRadians), Quaternion(0, -std::sqrt(2.0f) / 2.0f, std::sqrt(2.0f) / 2.0f, 0));

    expectNear(Quaternion::fromEuler(90 * Angles::degreesToRadians, 0, 0), Quaternion(std::sqrt(2.0f) / 2.0f, 0, 0, std::sqrt(2.0f) / 2.0f));
    expectNear(Quaternion::fromEuler(90 * Angles::degreesToRadians, 90 * Angles::degreesToRadians, 90 * Angles::degreesToRadians), Quaternion(std::sqrt(2.0f) / 2.0f, 0, std::sqrt(2.0f) / 2.0f, 0));
    expectNear(Quaternion::fromEuler(90 * Angles::degreesToRadians, 0, 180 * Angles::degreesToRadians), Quaternion(0, -std::sqrt(2.0f) / 2.0f, std::sqrt(2.0f) / 2.0f, 0));
}

TEST(QuaternionStaticMethods, FromEulerZYX) {
    expectNear(Quaternion::fromEulerZYX(Vector3(90, 0, 0) * Angles::degreesToRadians), Quaternion(std::sqrt(2.0f) / 2.0f, 0, 0, std::sqrt(2.0f) / 2.0f));
    expectNear(Quaternion::fromEulerZYX(Vector3(90, 90, 90) * Angles::degreesToRadians), Quaternion(0, std::sqrt(2.0f) / 2.0f, 0, std::sqrt(2.0f) / 2.0f));
    expectNear(Quaternion::fromEulerZYX(Vector3(90, 0, 180) * Angles::degreesToRadians), Quaternion(0, std::sqrt(2.0f) / 2.0f, std::sqrt(2.0f) / 2.0f, 0));

    expectNear(Quaternion::fromEulerZYX(90 * Angles::degreesToRadians, 0, 0), Quaternion(std::sqrt(2.0f) / 2.0f, 0, 0, std::sqrt(2.0f) / 2.0f));
    expectNear(Quaternion::fromEulerZYX(90 * Angles::degreesToRadians, 90 * Angles::degreesToRadians, 90 * Angles::degreesToRadians), Quaternion(0, std::sqrt(2.0f) / 2.0f, 0, std::sqrt(2.0f) / 2.0f));
    expectNear(Quaternion::fromEulerZYX(90 * Angles::degreesToRadians, 0, 180 * Angles::degreesToRadians), Quaternion(0, std::sqrt(2.0f) / 2.0f, std::sqrt(2.0f) / 2.0f, 0));
}

TEST(QuaternionStaticMethods, FromMatrix) {
    Quaternion a = Quaternion(5, 1, 6, 8).normalize();
    Mat4 rA = Mat4::rotate(a);
    Mat3 rotA = Mat3(rA[0][0], rA[0][1], rA[0][2], rA[1][0], rA[1][1], rA[1][2], rA[2][0], rA[2][1], rA[2][2]);
    expectNear(Quaternion::fromMatrix(rotA), a);

    Quaternion b = Quaternion(3, 7, -3, 2).normalize();
    Mat4 rB = Mat4::rotate(b);
    Mat3 rotB = Mat3(rB[0][0], rB[0][1], rB[0][2], rB[1][0], rB[1][1], rB[1][2], rB[2][0], rB[2][1], rB[2][2]);
    expectNear(Quaternion::fromMatrix(rotB), b);

    Quaternion c = Quaternion(0, 0, 0, 1).normalize();
    Mat4 rC = Mat4::rotate(c);
    Mat3 rotC = Mat3(rC[0][0], rC[0][1], rC[0][2], rC[1][0], rC[1][1], rC[1][2], rC[2][0], rC[2][1], rC[2][2]);
    expectNear(Quaternion::fromMatrix(rotC), c);
}

TEST(QuaternionStaticMethods, FromAxis) {
    EXPECT_EQ(Quaternion::fromAxis(Vector3(1, 0, 0), Angles::toRadians(180)), Quaternion(1, 0, 0, 0));
    EXPECT_EQ(Quaternion::fromAxis(Vector3(0, 1, 0), Angles::toRadians(90)), Quaternion(0, std::sqrt(2.0f) / 2.0f, 0, std::sqrt(2.0f) / 2.0f));

    EXPECT_EQ(Quaternion::fromAxis(1, 0, 0, Angles::toRadians(180)), Quaternion(1, 0, 0, 0));
    EXPECT_EQ(Quaternion::fromAxis(0, 1, 0, Angles::toRadians(90)), Quaternion(0, std::sqrt(2.0f) / 2.0f, 0, std::sqrt(2.0f) / 2.0f));
}

TEST(QuaternionStaticMethods, Lerp) {
    Quaternion a = Quaternion::fromAxis(0, 1, 0, Angles::toRadians(90));
    Quaternion b = Quaternion::fromAxis(0, 1, 0, Angles::toRadians(180));
    EXPECT_EQ(Quaternion::lerp(a, b, 0), a);
    EXPECT_EQ(Quaternion::lerp(a, b, 0.5f), Quaternion::fromAxis(0, 1, 0, Angles::toRadians(135)));
    EXPECT_EQ(Quaternion::lerp(a, b, 1), b);

    EXPECT_THROW(Quaternion::lerp(Quaternion::zero, Quaternion::zero, 0.7), std::runtime_error);
}

TEST(QuaternionStaticMethods, Slerp) {
    Quaternion a = Quaternion::fromAxis(0, 1, 0, Angles::toRadians(90));
    Quaternion b = Quaternion::fromAxis(0, 1, 0, Angles::toRadians(180));
    EXPECT_EQ(Quaternion::slerp(a, b, 0), a);
    EXPECT_EQ(Quaternion::slerp(a, b, 0.5f), Quaternion::fromAxis(0, 1, 0, Angles::toRadians(135)));
    EXPECT_EQ(Quaternion::slerp(a, b, 1), b);

    EXPECT_THROW(Quaternion::slerp(Quaternion::zero, Quaternion::zero, 0.7), std::runtime_error);
}
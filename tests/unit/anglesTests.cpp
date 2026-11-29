#include "math/angles.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

TEST(AnglesConstants, PI) {
    EXPECT_EQ(Angles::PI, 3.1415927410125732421875);
}

TEST(AnglesConstants, DegreesToRadians) {
    EXPECT_EQ(90 * Angles::degreesToRadians, Angles::PI / 2.0f);
    EXPECT_EQ(180 * Angles::degreesToRadians, Angles::PI);
}

TEST(AnglesConstants, RadiansToDegrees) {
    EXPECT_EQ(Angles::PI / 2.0f * Angles::radiansToDegrees, 90.0f);
    EXPECT_EQ(Angles::PI * Angles::radiansToDegrees, 180.0f);
}

TEST(AnglesMethods, ToRadians) {
    EXPECT_EQ(Angles::toRadians(90), Angles::PI / 2.0f);
    EXPECT_EQ(Angles::toRadians(180), Angles::PI);
}

TEST(AnglesMethods, ToDegrees) {
    EXPECT_EQ(Angles::toDegrees(Angles::PI) / 2.0f, 90.0f);
    EXPECT_EQ(Angles::toDegrees(Angles::PI), 180.0f);
}
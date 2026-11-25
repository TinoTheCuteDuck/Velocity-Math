#include "math/vectors/vector2.hpp"
#include "math/vectors/vector3.hpp"

#include <gtest/gtest.h>

using namespace Velocity::Math;

struct Vector2CompoundAdditionTestCase {
    Vector2 a;
    Vector2 b;
    Vector2 expected;
};

class Vector2CompoundAdditionTestSuite : public testing::TestWithParam<Vector2CompoundAdditionTestCase> {};

TEST_P(Vector2CompoundAdditionTestSuite, Vector2CompoundAdditionTest) {
    const auto& test = GetParam();

    Vector2 result = test.a;
    result += test.b;

    EXPECT_EQ(result, test.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Vector2CompoundAdditionTests,
    Vector2CompoundAdditionTestSuite,
    testing::Values(
        Vector2CompoundAdditionTestCase{{1,2}, {3, 4}, {4, 6}},
        Vector2CompoundAdditionTestCase{{0,0}, {3, 4}, {3, 4}},
        Vector2CompoundAdditionTestCase{{0,0}, {0, 0}, {0, 0}},
        Vector2CompoundAdditionTestCase{{-1,2}, {3, -4}, {2, -2}},
        Vector2CompoundAdditionTestCase{{125,-25}, {-125, 25}, {0, 0}}
    )
);

struct Vector2CompoundSubtractionTestCase {
    Vector2 a;
    Vector2 b;
    Vector2 expected;
};

class Vector2CompoundSubtractionTestSuite : public testing::TestWithParam<Vector2CompoundSubtractionTestCase> {};

TEST_P(Vector2CompoundSubtractionTestSuite, Vector2CompoundSubtractionTest) {
    const auto& test = GetParam();

    Vector2 result = test.a;
    result -= test.b;

    EXPECT_EQ(result, test.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Vector2CompoundSubtractionTests,
    Vector2CompoundSubtractionTestSuite,
    testing::Values(
        Vector2CompoundSubtractionTestCase{{1,2}, {3, 4}, {-2, -2}},
        Vector2CompoundSubtractionTestCase{{0,0}, {3, 4}, {-3, -4}},
        Vector2CompoundSubtractionTestCase{{0,0}, {0, 0}, {0, 0}},
        Vector2CompoundSubtractionTestCase{{-1,2}, {3, -4}, {-4, 6}},
        Vector2CompoundSubtractionTestCase{{125,-25}, {125, -25}, {0, 0}}
    )
);

struct Vector2CompoundMultiplicationTestCase {
    Vector2 a;
    Vector2 b;
    Vector2 expected;
};

class Vector2CompoundMultiplicationTestSuite : public testing::TestWithParam<Vector2CompoundMultiplicationTestCase> {};

TEST_P(Vector2CompoundMultiplicationTestSuite, Vector2CompoundMultiplicationTest) {
    const auto& test = GetParam();

    Vector2 result = test.a;
    result *= test.b;

    EXPECT_EQ(result, test.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Vector2CompoundMultiplicationTests,
    Vector2CompoundMultiplicationTestSuite,
    testing::Values(
        Vector2CompoundMultiplicationTestCase{{1,2}, {3, 4}, {3, 8}},
        Vector2CompoundMultiplicationTestCase{{0,0}, {3, 4}, {0, 0}},
        Vector2CompoundMultiplicationTestCase{{0,0}, {0, 0}, {0, 0}},
        Vector2CompoundMultiplicationTestCase{{-1,2}, {3, -4}, {-3, -8}},
        Vector2CompoundMultiplicationTestCase{{125,-25}, {-125, 25}, {-15625, -625}}
    )
);

struct Vector2CompoundDivisionTestCase {
    Vector2 a;
    Vector2 b;
    Vector2 expected;
};

class Vector2CompoundDivisionTestSuite : public testing::TestWithParam<Vector2CompoundDivisionTestCase> {};

TEST_P(Vector2CompoundDivisionTestSuite, Vector2CompoundDivisionTest) {
    const auto& test = GetParam();

    Vector2 result = test.a;
    result += test.b;

    EXPECT_EQ(result, test.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Vector2CompoundDivisionTests,
    Vector2CompoundDivisionTestSuite,
    testing::Values(
        Vector2CompoundDivisionTestCase{{1,2}, {3, 4}, {4, 6}},
        Vector2CompoundDivisionTestCase{{0,0}, {3, 4}, {0, 0}},
        Vector2CompoundDivisionTestCase{{0,0}, {0, 0}, {0, 0}},
        Vector2CompoundDivisionTestCase{{-1,2}, {3, -4}, {3, -2}},
        Vector2CompoundDivisionTestCase{{125,-25}, {-125, 25}, {0, 0}}
    )
);
#include "math/quaternion.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void QuaternionArithmeticAddition(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr Quaternion b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticSubtraction(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr Quaternion b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticMultiplication(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr Quaternion b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticDivision(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr Quaternion b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticScalarAddition(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticScalarSubtraction(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticScalarMultiplication(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionArithmeticScalarDivision(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionVector3Multiplication(benchmark::State& state) {
    Quaternion a = Quaternion::fromAxis(Vector3(0.56, 0.64, 0.52) * Angles::degreesToRadians, Angles::toRadians(24));
    Vector3 b(6, 1, 4);

    for (auto _ : state) {
        b = a * b;
        benchmark::DoNotOptimize(b);
    }
}

static void QuaternionNormalize(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a.normalize();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionNormalized(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a = a.normalized();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionConjugate(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a.conjugate();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionConjugated(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a = a.conjugated();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionInvert(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a.invert();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionInverse(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a = a.inverse();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionMagnitude(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a.x = a.magnitude();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionMagnitudeSquared(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);

    for (auto _ : state) {
        a.x = a.magnitudeSquared();
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionToEuler(benchmark::State& state) {
    Quaternion a = Quaternion::fromEuler(45, 60, 90);

    for (auto _ : state) {
        auto result = a.toEuler();
        a = Quaternion(result, a.w);
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionToAxis(benchmark::State& state) {
    Quaternion a = Quaternion::fromEuler(45, 60, 90);

    for (auto _ : state) {
        a = Quaternion(a.toAxis());
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionDot(benchmark::State& state) {
    Quaternion a(5, 7, 3, -2);
    constexpr Quaternion b(6, 1, 4, -7);

    for (auto _ : state) {
        a.x = Quaternion::dot(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionPow(benchmark::State& state) {
    Quaternion a = Quaternion(5, 7, 3, -2).normalize();
    constexpr float power = 4;

    for (auto _ : state) {
        a = Quaternion::pow(a, power);
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionFromEuler(benchmark::State& state) {
    Vector3 a = Vector3(45, 60, 90) * Angles::degreesToRadians;

    for (auto _ : state) {
        auto result = Quaternion::fromEuler(a);
        a = Vector3(result.x, result.y, result.z);
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionFromAxis(benchmark::State& state) {
    Vector3 a = Vector3(5, 7, 3).normalize();
    float angle = Angles::toRadians(24);

    for (auto _ : state) {
        auto result = Quaternion::fromAxis(a, angle);
        a = Vector3(result.x, result.y, result.z);
        angle = result.w;
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(angle);
    }
}

static void QuaternionLerp(benchmark::State& state) {
    Quaternion a = Quaternion(5, 7, 3, -2).normalize();
    Quaternion b = Quaternion(6, 1, 4, -7).normalize();

    for (auto _ : state) {
        a = Quaternion::lerp(a, b, 0.66);
        benchmark::DoNotOptimize(a);
    }
}

static void QuaternionSlerp(benchmark::State& state) {
    Quaternion a = Quaternion(5, 7, 3, -2).normalize();
    Quaternion b = Quaternion(6, 1, 4, -7).normalize();

    for (auto _ : state) {
        a = Quaternion::slerp(a, b, 0.66);
        benchmark::DoNotOptimize(a);
    }
}

BENCHMARK(QuaternionArithmeticAddition)->Name("Quaternion/Arithmetic/Addition");
BENCHMARK(QuaternionArithmeticSubtraction)->Name("Quaternion/Arithmetic/Subtraction");
BENCHMARK(QuaternionArithmeticMultiplication)->Name("Quaternion/Arithmetic/Multiplication");
BENCHMARK(QuaternionArithmeticDivision)->Name("Quaternion/Arithmetic/Division");
BENCHMARK(QuaternionArithmeticScalarAddition)->Name("Quaternion/ScalarArithmetic/Addition");
BENCHMARK(QuaternionArithmeticScalarSubtraction)->Name("Quaternion/ScalarArithmetic/Subtraction");
BENCHMARK(QuaternionArithmeticScalarMultiplication)->Name("Quaternion/ScalarArithmetic/Multiplication");
BENCHMARK(QuaternionArithmeticScalarDivision)->Name("Quaternion/ScalarArithmetic/Division");
BENCHMARK(QuaternionVector3Multiplication)->Name("Quaternion/VectorArithmetic/Multiplication");
BENCHMARK(QuaternionNormalize)->Name("Quaternion/Normalization/Normalize");
BENCHMARK(QuaternionNormalized)->Name("Quaternion/Normalization/Normalized");
BENCHMARK(QuaternionConjugate)->Name("Quaternion/Geometry/Conjugate");
BENCHMARK(QuaternionConjugated)->Name("Quaternion/Geometry/Conjugated");
BENCHMARK(QuaternionInvert)->Name("Quaternion/Geometry/Invert");
BENCHMARK(QuaternionInverse)->Name("Quaternion/Geometry/Inverse");
BENCHMARK(QuaternionMagnitude)->Name("Quaternion/Geometry/Magnitude");
BENCHMARK(QuaternionMagnitudeSquared)->Name("Quaternion/Geometry/MagnitudeSquared");
BENCHMARK(QuaternionToEuler)->Name("Quaternion/Conversion/ToEuler");
BENCHMARK(QuaternionToAxis)->Name("Quaternion/Conversion/ToAxis");
BENCHMARK(QuaternionDot)->Name("Quaternion/Geometry/Dot");
BENCHMARK(QuaternionPow)->Name("Quaternion/Arithmetic/Pow");
BENCHMARK(QuaternionFromEuler)->Name("Quaternion/Conversion/FromEuler");
BENCHMARK(QuaternionFromAxis)->Name("Quaternion/Conversion/FromAxis");
BENCHMARK(QuaternionLerp)->Name("Quaternion/Geometry/Lerp");
BENCHMARK(QuaternionSlerp)->Name("Quaternion/Geometry/Slerp");

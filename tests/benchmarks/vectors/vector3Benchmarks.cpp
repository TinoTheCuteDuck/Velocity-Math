#include "math/vectors/vector3.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void Vector3ArithmeticAddition(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticSubtraction(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticMultiplication(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticDivision(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticScalarAddition(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticScalarSubtraction(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticScalarMultiplication(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3ArithmeticScalarDivision(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Normalize(benchmark::State& state) {
    Vector3 a(5, 7, 3);

    for (auto _ : state) {
        a.normalize();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Normalized(benchmark::State& state) {
    Vector3 a(5, 7, 3);

    for (auto _ : state) {
        a = a.normalized();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Length(benchmark::State& state) {
    Vector3 a(5, 7, 3);

    for (auto _ : state) {
        a.x = a.length();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3LengthSquared(benchmark::State& state) {
    Vector3 a(5, 7, 3);

    for (auto _ : state) {
        a.x = a.lengthSquared();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Reciprocal(benchmark::State& state) {
    Vector3 a(5, 0, 3);

    for (auto _ : state) {
        a = a.reciprocal();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Distance(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a.x = Vector3::distance(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3DistanceSquared(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a.x = Vector3::distanceSquared(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Angle(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a.x = Vector3::angle(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Dot(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a.x = Vector3::dot(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Cross(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = Vector3::cross(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Reflect(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    Vector3 b = Vector3(0, 1, 4).normalize();

    for (auto _ : state) {
        a = Vector3::reflect(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Refract(benchmark::State& state) {
    Vector3 a = Vector3(5, 7, 3).normalized();
    Vector3 b = Vector3(0, 1, 4).normalize();

    for (auto _ : state) {
        a = Vector3::refract(a, b, 0.8);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Min(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = Vector3::min(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Max(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = Vector3::max(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Abs(benchmark::State& state) {
    Vector3 a(-5, 7, 3);

    for (auto _ : state) {
        a = Vector3::abs(a);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Clamp(benchmark::State& state) {
    Vector3 a(-5, 7, 3);
    const Vector3 min(-4, 2, -2);
    const Vector3 max(5, 6, 2);

    for (auto _ : state) {
        a = Vector3::clamp(a, min, max);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector3Lerp(benchmark::State& state) {
    Vector3 a(5, 7, 3);
    const Vector3 b(6, 1, 4);

    for (auto _ : state) {
        a = Vector3::lerp(a, b, 0.66);
        benchmark::DoNotOptimize(a);
    }
}

BENCHMARK(Vector3ArithmeticAddition)->Name("Vector3/Arithmetic/Addition");
BENCHMARK(Vector3ArithmeticSubtraction)->Name("Vector3/Arithmetic/Subtraction");
BENCHMARK(Vector3ArithmeticMultiplication)->Name("Vector3/Arithmetic/Multiplication");
BENCHMARK(Vector3ArithmeticDivision)->Name("Vector3/Arithmetic/Division");
BENCHMARK(Vector3ArithmeticScalarAddition)->Name("Vector3/ScalarArithmetic/Addition");
BENCHMARK(Vector3ArithmeticScalarSubtraction)->Name("Vector3/ScalarArithmetic/Subtraction");
BENCHMARK(Vector3ArithmeticScalarMultiplication)->Name("Vector3/ScalarArithmetic/Multiplication");
BENCHMARK(Vector3ArithmeticScalarDivision)->Name("Vector3/ScalarArithmetic/Division");
BENCHMARK(Vector3Normalize)->Name("Vector3/Normalization/Normalize");
BENCHMARK(Vector3Normalized)->Name("Vector3/Normalization/Normalized");
BENCHMARK(Vector3Length)->Name("Vector3/Geometry/Length");
BENCHMARK(Vector3LengthSquared)->Name("Vector3/Geometry/LengthSquared");
BENCHMARK(Vector3Reciprocal)->Name("Vector3/ComponentOperations/Reciprocal");
BENCHMARK(Vector3Distance)->Name("Vector3/Geometry/Distance");
BENCHMARK(Vector3DistanceSquared)->Name("Vector3/Geometry/DistanceSquared");
BENCHMARK(Vector3Angle)->Name("Vector3/Geometry/Angle");
BENCHMARK(Vector3Dot)->Name("Vector3/Geometry/Dot");
BENCHMARK(Vector3Cross)->Name("Vector3/Geometry/Cross");
BENCHMARK(Vector3Reflect)->Name("Vector3/Geometry/Reflect");
BENCHMARK(Vector3Refract)->Name("Vector3/Geometry/Refract");
BENCHMARK(Vector3Min)->Name("Vector3/ComponentOperations/Min");
BENCHMARK(Vector3Max)->Name("Vector3/ComponentOperations/Max");
BENCHMARK(Vector3Abs)->Name("Vector3/ComponentOperations/Abs");
BENCHMARK(Vector3Clamp)->Name("Vector3/ComponentOperations/Clamp");
BENCHMARK(Vector3Lerp)->Name("Vector3/Geometry/Lerp");
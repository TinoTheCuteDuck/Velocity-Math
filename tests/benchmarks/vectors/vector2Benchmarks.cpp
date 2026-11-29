#include "math/vectors/vector2.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void Vector2ArithmeticAddition(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticSubtraction(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticMultiplication(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticDivision(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticScalarAddition(benchmark::State& state) {
    Vector2 a(5, 7);
    const float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticScalarSubtraction(benchmark::State& state) {
    Vector2 a(5, 7);
    const float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticScalarMultiplication(benchmark::State& state) {
    Vector2 a(5, 7);
    const float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2ArithmeticScalarDivision(benchmark::State& state) {
    Vector2 a(5, 7);
    const float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Normalize(benchmark::State& state) {
    Vector2 a(5, 7);

    for (auto _ : state) {
        a.normalize();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Normalized(benchmark::State& state) {
    Vector2 a(5, 7);

    for (auto _ : state) {
        a = a.normalized();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Length(benchmark::State& state) {
    Vector2 a(5, 7);

    for (auto _ : state) {
        a.x = a.length();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2LengthSquared(benchmark::State& state) {
    Vector2 a(5, 7);

    for (auto _ : state) {
        a.x = a.lengthSquared();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Reciprocal(benchmark::State& state) {
    Vector2 a(5, 0);

    for (auto _ : state) {
        a = a.reciprocal();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Distance(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a.x = Vector2::distance(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2DistanceSquared(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a.x = Vector2::distanceSquared(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Angle(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a.x = Vector2::angle(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Dot(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a.x = Vector2::dot(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Reflect(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(0, 1);

    for (auto _ : state) {
        a = Vector2::reflect(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Refract(benchmark::State& state) {
    Vector2 a = Vector2(5, 7).normalized();
    const Vector2 b(0, 1);

    for (auto _ : state) {
        a = Vector2::refract(a, b, 0.8);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Min(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = Vector2::min(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Max(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = Vector2::max(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Abs(benchmark::State& state) {
    Vector2 a(-5, 7);

    for (auto _ : state) {
        a = Vector2::abs(a);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Clamp(benchmark::State& state) {
    Vector2 a(-5, 7);
    const Vector2 min(-4, 2);
    const Vector2 max(5, 6);

    for (auto _ : state) {
        a = Vector2::clamp(a, min, max);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector2Lerp(benchmark::State& state) {
    Vector2 a(5, 7);
    const Vector2 b(6, 1);

    for (auto _ : state) {
        a = Vector2::lerp(a, b, 0.66);
        benchmark::DoNotOptimize(a);
    }
}

BENCHMARK(Vector2ArithmeticAddition)->Name("Vector2/Arithmetic/Addition");
BENCHMARK(Vector2ArithmeticSubtraction)->Name("Vector2/Arithmetic/Subtraction");
BENCHMARK(Vector2ArithmeticMultiplication)->Name("Vector2/Arithmetic/Multiplication");
BENCHMARK(Vector2ArithmeticDivision)->Name("Vector2/Arithmetic/Division");
BENCHMARK(Vector2ArithmeticScalarAddition)->Name("Vector2/ScalarArithmetic/Addition");
BENCHMARK(Vector2ArithmeticScalarSubtraction)->Name("Vector2/ScalarArithmetic/Subtraction");
BENCHMARK(Vector2ArithmeticScalarMultiplication)->Name("Vector2/ScalarArithmetic/Multiplication");
BENCHMARK(Vector2ArithmeticScalarDivision)->Name("Vector2/ScalarArithmetic/Division");
BENCHMARK(Vector2Normalize)->Name("Vector2/Normalization/Normalize");
BENCHMARK(Vector2Normalized)->Name("Vector2/Normalization/Normalized");
BENCHMARK(Vector2Length)->Name("Vector2/Geometry/Length");
BENCHMARK(Vector2LengthSquared)->Name("Vector2/Geometry/LengthSquared");
BENCHMARK(Vector2Reciprocal)->Name("Vector2/ComponentOperations/Reciprocal");
BENCHMARK(Vector2Distance)->Name("Vector2/Geometry/Distance");
BENCHMARK(Vector2DistanceSquared)->Name("Vector2/Geometry/DistanceSquared");
BENCHMARK(Vector2Angle)->Name("Vector2/Geometry/Angle");
BENCHMARK(Vector2Dot)->Name("Vector2/Geometry/Dot");
BENCHMARK(Vector2Reflect)->Name("Vector2/Geometry/Reflect");
BENCHMARK(Vector2Refract)->Name("Vector2/Geometry/Refract");
BENCHMARK(Vector2Min)->Name("Vector2/ComponentOperations/Min");
BENCHMARK(Vector2Max)->Name("Vector2/ComponentOperations/Max");
BENCHMARK(Vector2Abs)->Name("Vector2/ComponentOperations/Abs");
BENCHMARK(Vector2Clamp)->Name("Vector2/ComponentOperations/Clamp");
BENCHMARK(Vector2Lerp)->Name("Vector2/Geometry/Lerp");
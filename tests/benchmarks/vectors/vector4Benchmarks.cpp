#include "math/vectors/vector4.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void Vector4ArithmeticAddition(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticSubtraction(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticMultiplication(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticDivision(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticScalarAddition(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticScalarSubtraction(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticScalarMultiplication(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4ArithmeticScalarDivision(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Normalize(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);

    for (auto _ : state) {
        a.normalize();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Normalized(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);

    for (auto _ : state) {
        a = a.normalized();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Length(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);

    for (auto _ : state) {
        a.x = a.length();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4LengthSquared(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);

    for (auto _ : state) {
        a.x = a.lengthSquared();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Reciprocal(benchmark::State& state) {
    Vector4 a(5, 0, 3, -2);

    for (auto _ : state) {
        a = a.reciprocal();
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Distance(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a.x = Vector4::distance(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4DistanceSquared(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a.x = Vector4::distanceSquared(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Angle(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a.x = Vector4::angle(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Dot(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a.x = Vector4::dot(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Reflect(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    Vector4 b = Vector4(0, 1, 4, -7).normalize();

    for (auto _ : state) {
        a = Vector4::reflect(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Refract(benchmark::State& state) {
    Vector4 a = Vector4(5, 7, 3, -2).normalized();
    Vector4 b = Vector4(0, 1, 4, -7).normalize();

    for (auto _ : state) {
        a = Vector4::refract(a, b, 0.8);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Min(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = Vector4::min(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Max(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = Vector4::max(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Abs(benchmark::State& state) {
    Vector4 a(-5, 7, 3, -2);

    for (auto _ : state) {
        a = Vector4::abs(a);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Clamp(benchmark::State& state) {
    Vector4 a(-5, 7, 3, -2);
    const Vector4 min(-4, 2, -2, -1);
    const Vector4 max(5, 6, 2, 5);

    for (auto _ : state) {
        a = Vector4::clamp(a, min, max);
        benchmark::DoNotOptimize(a);
    }
}

static void Vector4Lerp(benchmark::State& state) {
    Vector4 a(5, 7, 3, -2);
    const Vector4 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = Vector4::lerp(a, b, 0.66);
        benchmark::DoNotOptimize(a);
    }
}

BENCHMARK(Vector4ArithmeticAddition)->Name("Vector4/Arithmetic/Addition");
BENCHMARK(Vector4ArithmeticSubtraction)->Name("Vector4/Arithmetic/Subtraction");
BENCHMARK(Vector4ArithmeticMultiplication)->Name("Vector4/Arithmetic/Multiplication");
BENCHMARK(Vector4ArithmeticDivision)->Name("Vector4/Arithmetic/Division");
BENCHMARK(Vector4ArithmeticScalarAddition)->Name("Vector4/ScalarArithmetic/Addition");
BENCHMARK(Vector4ArithmeticScalarSubtraction)->Name("Vector4/ScalarArithmetic/Subtraction");
BENCHMARK(Vector4ArithmeticScalarMultiplication)->Name("Vector4/ScalarArithmetic/Multiplication");
BENCHMARK(Vector4ArithmeticScalarDivision)->Name("Vector4/ScalarArithmetic/Division");
BENCHMARK(Vector4Normalize)->Name("Vector4/Normalization/Normalize");
BENCHMARK(Vector4Normalized)->Name("Vector4/Normalization/Normalized");
BENCHMARK(Vector4Length)->Name("Vector4/Geometry/Length");
BENCHMARK(Vector4LengthSquared)->Name("Vector4/Geometry/LengthSquared");
BENCHMARK(Vector4Reciprocal)->Name("Vector4/ComponentOperations/Reciprocal");
BENCHMARK(Vector4Distance)->Name("Vector4/Geometry/Distance");
BENCHMARK(Vector4DistanceSquared)->Name("Vector4/Geometry/DistanceSquared");
BENCHMARK(Vector4Angle)->Name("Vector4/Geometry/Angle");
BENCHMARK(Vector4Dot)->Name("Vector4/Geometry/Dot");
BENCHMARK(Vector4Reflect)->Name("Vector4/Geometry/Reflect");
BENCHMARK(Vector4Refract)->Name("Vector4/Geometry/Refract");
BENCHMARK(Vector4Min)->Name("Vector4/ComponentOperations/Min");
BENCHMARK(Vector4Max)->Name("Vector4/ComponentOperations/Max");
BENCHMARK(Vector4Abs)->Name("Vector4/ComponentOperations/Abs");
BENCHMARK(Vector4Clamp)->Name("Vector4/ComponentOperations/Clamp");
BENCHMARK(Vector4Lerp)->Name("Vector4/Geometry/Lerp");
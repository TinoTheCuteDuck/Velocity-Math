#include "math/matrices/mat3.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void Mat3ArithmeticAddition(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const Mat3 b(6, 1, 4, -7, 9, -1, 2, 0, 2);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3ArithmeticSubtraction(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const Mat3 b(6, 1, 4, -7, 9, -1, 2, 0, 2);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3ArithmeticMultiplication(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const Mat3 b(6, 1, 4, -7, 9, -1, 2, 0, 2);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3ArithmeticScalarAddition(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3ArithmeticScalarSubtraction(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3ArithmeticScalarMultiplication(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3ArithmeticScalarDivision(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Vector3Multiplication(benchmark::State& state) {
    const Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    Vector3 b(4, 1, -3);

    for (auto _ : state) {
        b = a * b;
        benchmark::DoNotOptimize(b);
    }
}

static void Mat3Determinant(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);

    for (auto _ : state) {
        a[0][0] = a.determinant();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Transpose(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);

    for (auto _ : state) {
        a.transpose();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Transposed(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);

    for (auto _ : state) {
        a = a.transposed();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Invert(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);

    for (auto _ : state) {
        a.invert();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Inverse(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);

    for (auto _ : state) {
        a = a.inverse();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Abs(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);

    for (auto _ : state) {
        a = Mat3::abs(a);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Clamp(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const Mat3 min(4, -2, -1, 1, 3, 1, -3, 0, 4);
    const Mat3 max(5, 6, 3, 4, 4, 5, 0, 1, 7);

    for (auto _ : state) {
        a = Mat3::clamp(a, min, max);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Min(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const Mat3 b(6, 1, 4, -7, 9, -1, 2, 0, 2);

    for (auto _ : state) {
        a = Mat3::min(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat3Max(benchmark::State& state) {
    Mat3 a(5, 7, -2, 6, 1, -6, 8, -1, 8);
    const Mat3 b(6, 1, 4, -7, 9, -1, 2, 0, 2);

    for (auto _ : state) {
        a = Mat3::max(a, b);
        benchmark::DoNotOptimize(a);
    }
}

BENCHMARK(Mat3ArithmeticAddition)->Name("Mat3/Arithmetic/Addition");
BENCHMARK(Mat3ArithmeticSubtraction)->Name("Mat3/Arithmetic/Subtraction");
BENCHMARK(Mat3ArithmeticMultiplication)->Name("Mat3/Arithmetic/Multiplication");
BENCHMARK(Mat3ArithmeticScalarAddition)->Name("Mat3/ScalarArithmetic/Addition");
BENCHMARK(Mat3ArithmeticScalarSubtraction)->Name("Mat3/ScalarArithmetic/Subtraction");
BENCHMARK(Mat3ArithmeticScalarMultiplication)->Name("Mat3/ScalarArithmetic/Multiplication");
BENCHMARK(Mat3ArithmeticScalarDivision)->Name("Mat3/ScalarArithmetic/Division");
BENCHMARK(Mat3Vector3Multiplication)->Name("Mat3/VectorArithmetic/Multiplication");
BENCHMARK(Mat3Determinant)->Name("Mat3/Geometry/Determinant");
BENCHMARK(Mat3Transpose)->Name("Mat3/Geometry/Transpose");
BENCHMARK(Mat3Transposed)->Name("Mat3/Geometry/Transposed");
BENCHMARK(Mat3Invert)->Name("Mat3/Geometry/Invert");
BENCHMARK(Mat3Inverse)->Name("Mat3/Geometry/Inverse");
BENCHMARK(Mat3Abs)->Name("Mat3/ComponentOperations/Abs");
BENCHMARK(Mat3Clamp)->Name("Mat3/ComponentOperations/Clamp");
BENCHMARK(Mat3Min)->Name("Mat3/ComponentOperations/Min");
BENCHMARK(Mat3Max)->Name("Mat3/ComponentOperations/Max");
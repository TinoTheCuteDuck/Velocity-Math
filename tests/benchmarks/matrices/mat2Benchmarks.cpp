#include "math/matrices/mat2.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void Mat2ArithmeticAddition(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const Mat2 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2ArithmeticSubtraction(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const Mat2 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2ArithmeticMultiplication(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const Mat2 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2ArithmeticScalarAddition(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2ArithmeticScalarSubtraction(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2ArithmeticScalarMultiplication(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2ArithmeticScalarDivision(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Vector2Multiplication(benchmark::State& state) {
    const Mat2 a(5, 7, -2, 6);
    Vector2 b(4, 1);

    for (auto _ : state) {
        b = a * b;
        benchmark::DoNotOptimize(b);
    }
}

static void Mat2Determinant(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);

    for (auto _ : state) {
        a[0][0] = a.determinant();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Transpose(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);

    for (auto _ : state) {
        a.transpose();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Transposed(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);

    for (auto _ : state) {
        a = a.transposed();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Invert(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);

    for (auto _ : state) {
        a.invert();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Inverse(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);

    for (auto _ : state) {
        a = a.inverse();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Abs(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);

    for (auto _ : state) {
        a = Mat2::abs(a);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Clamp(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const Mat2 min(4, -2, -1, 1);
    const Mat2 max(5, 6, 3, 4);

    for (auto _ : state) {
        a = Mat2::clamp(a, min, max);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Min(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const Mat2 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = Mat2::min(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat2Max(benchmark::State& state) {
    Mat2 a(5, 7, -2, 6);
    const Mat2 b(6, 1, 4, -7);

    for (auto _ : state) {
        a = Mat2::max(a, b);
        benchmark::DoNotOptimize(a);
    }
}

BENCHMARK(Mat2ArithmeticAddition)->Name("Mat2/Arithmetic/Addition");
BENCHMARK(Mat2ArithmeticSubtraction)->Name("Mat2/Arithmetic/Subtraction");
BENCHMARK(Mat2ArithmeticMultiplication)->Name("Mat2/Arithmetic/Multiplication");
BENCHMARK(Mat2ArithmeticScalarAddition)->Name("Mat2/ScalarArithmetic/Addition");
BENCHMARK(Mat2ArithmeticScalarSubtraction)->Name("Mat2/ScalarArithmetic/Subtraction");
BENCHMARK(Mat2ArithmeticScalarMultiplication)->Name("Mat2/ScalarArithmetic/Multiplication");
BENCHMARK(Mat2ArithmeticScalarDivision)->Name("Mat2/ScalarArithmetic/Division");
BENCHMARK(Mat2Vector2Multiplication)->Name("Mat2/VectorArithmetic/Multiplication");
BENCHMARK(Mat2Determinant)->Name("Mat2/Geometry/Determinant");
BENCHMARK(Mat2Transpose)->Name("Mat2/Geometry/Transpose");
BENCHMARK(Mat2Transposed)->Name("Mat2/Geometry/Transposed");
BENCHMARK(Mat2Invert)->Name("Mat2/Geometry/Invert");
BENCHMARK(Mat2Inverse)->Name("Mat2/Geometry/Inverse");
BENCHMARK(Mat2Abs)->Name("Mat2/ComponentOperations/Abs");
BENCHMARK(Mat2Clamp)->Name("Mat2/ComponentOperations/Clamp");
BENCHMARK(Mat2Min)->Name("Mat2/ComponentOperations/Min");
BENCHMARK(Mat2Max)->Name("Mat2/ComponentOperations/Max");
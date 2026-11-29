#include "math/matrices/mat4.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void Mat4ArithmeticAddition(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const Mat4 b(6, 1, 4, -7, 9, -1, 2, 0, 2, 1, 0, 1, 6, 8, 1, -4);

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4ArithmeticSubtraction(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const Mat4 b(6, 1, 4, -7, 9, -1, 2, 0, 2, 1, 0, 1, 6, 8, 1, -4);

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4ArithmeticMultiplication(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const Mat4 b(6, 1, 4, -7, 9, -1, 2, 0, 2, 1, 0, 1, 6, 8, 1, -4);

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4ArithmeticScalarAddition(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a + b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4ArithmeticScalarSubtraction(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a - b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4ArithmeticScalarMultiplication(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a * b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4ArithmeticScalarDivision(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const float b = 5;

    for (auto _ : state) {
        a = a / b;
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Vector4Multiplication(benchmark::State& state) {
    const Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    Vector4 b(4, 1, -3, 6);

    for (auto _ : state) {
        b = a * b;
        benchmark::DoNotOptimize(b);
    }
}

static void Mat4Determinant(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);

    for (auto _ : state) {
        a[0][0] = a.determinant();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Transpose(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);

    for (auto _ : state) {
        a.transpose();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Transposed(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);

    for (auto _ : state) {
        a = a.transposed();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Invert(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);

    for (auto _ : state) {
        a.invert();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Inverse(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);

    for (auto _ : state) {
        a = a.inverse();
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Abs(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);

    for (auto _ : state) {
        a = Mat4::abs(a);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Clamp(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const Mat4 min(4, -2, -1, 1, 6, 1, -3, 1, 4, 0, -2, 5, 6, -6, 1, -7);
    const Mat4 max(5, 6, 3, 4, 7, 5, 4, 2, 7, 1, 0, 15, 7, 7, 3, 5);

    for (auto _ : state) {
        a = Mat4::clamp(a, min, max);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Min(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const Mat4 b(6, 1, 4, -7, 9, -1, 2, 0, 2, 1, 0, 1, 6, 8, 1, -4);

    for (auto _ : state) {
        a = Mat4::min(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Max(benchmark::State& state) {
    Mat4 a(5, 7, -2, 6, 1, -6, 8, -1, 8, 1, 0, 5, 6, 9, -5, 3);
    const Mat4 b(6, 1, 4, -7, 9, -1, 2, 0, 2, 1, 0, 1, 6, 8, 1, -4);

    for (auto _ : state) {
        a = Mat4::max(a, b);
        benchmark::DoNotOptimize(a);
    }
}

static void Mat4Scale(benchmark::State& state) {
    Vector3 a(3, 7, 1);

    for (auto _ : state) {
        auto result = Mat4::scale(a);
        a = Vector3(result[0][0], result[1][1], result[2][2]);
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(result);
    }
}

static void Mat4Translate(benchmark::State& state) {
    Vector3 a(3, 7, 1);

    for (auto _ : state) {
        auto result = Mat4::translate(a);
        a = Vector3(result[3][0], result[3][1], result[3][2]);
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(result);
    }
}

static void Mat4Rotate(benchmark::State& state) {
    Quaternion a = Quaternion::fromAxis(Vector3(0.56, 0.64, 0.52).normalize(), Angles::toRadians(24));

    for (auto _ : state) {
        auto result = Mat4::rotate(a);
        a = Quaternion(result[0][0], result[1][1], result[2][2], result[3][3]);
        benchmark::DoNotOptimize(a);
        benchmark::DoNotOptimize(result);
    }
}

static void Mat4Perspective(benchmark::State& state) {
    float fov = Angles::toRadians(70);
    float aspect = 1920.0f / 1080.0f;
    float zNear = 0.01f;
    float zFar = 100.0f;

    for (auto _ : state) {
        auto result = Mat4::perspective(fov, aspect, zNear, zFar);
        fov = result[0][0];
        aspect = result[1][1];
        zNear = result[2][2];
        zFar = result[3][2];
        benchmark::DoNotOptimize(fov);
        benchmark::DoNotOptimize(result);
    }
}

static void Mat4PerspectiveInfinite(benchmark::State& state) {
    float fov = Angles::toRadians(70);
    float aspect = 1920.0f / 1080.0f;
    float zNear = 0.01f;

    for (auto _ : state) {
        auto result = Mat4::perspective(fov, aspect, zNear);
        fov = result[0][0];
        aspect = result[1][1];
        zNear = result[3][2];
        benchmark::DoNotOptimize(fov);
        benchmark::DoNotOptimize(result);
    }
}

static void Mat4Orthographic(benchmark::State& state) {
    float left = -35.0f;
    float right = 35.0f;
    float bottom = -35.0f;
    float top = 35.0f;
    float zNear = 0.01f;
    float zFar = 100.0f;

    for (auto _ : state) {
        auto result = Mat4::orthographic(left, right, bottom, top, zNear, zFar);
        left = result[3][0];
        right = result[0][0];
        bottom = result[3][1];
        top = result[1][1];
        zNear = result[2][2];
        zFar = result[3][2];
        benchmark::DoNotOptimize(left);
        benchmark::DoNotOptimize(result);
    }
}

static void Mat4LookAt(benchmark::State& state) {
    Vector3 eye(4, 1, 3);
    const Vector3 target = eye + Vector3::forward;
    const Vector3 up = Vector3::up;

    for (auto _ : state) {
        auto result = Mat4::lookAt(eye, target, up);
        eye = Vector3(result[3][0], result[3][1], result[3][2]);
        benchmark::DoNotOptimize(eye);
        benchmark::DoNotOptimize(result);
    }
}

BENCHMARK(Mat4ArithmeticAddition)->Name("Mat4/Arithmetic/Addition");
BENCHMARK(Mat4ArithmeticSubtraction)->Name("Mat4/Arithmetic/Subtraction");
BENCHMARK(Mat4ArithmeticMultiplication)->Name("Mat4/Arithmetic/Multiplication");
BENCHMARK(Mat4ArithmeticScalarAddition)->Name("Mat4/ScalarArithmetic/Addition");
BENCHMARK(Mat4ArithmeticScalarSubtraction)->Name("Mat4/ScalarArithmetic/Subtraction");
BENCHMARK(Mat4ArithmeticScalarMultiplication)->Name("Mat4/ScalarArithmetic/Multiplication");
BENCHMARK(Mat4ArithmeticScalarDivision)->Name("Mat4/ScalarArithmetic/Division");
BENCHMARK(Mat4Vector4Multiplication)->Name("Mat4/VectorArithmetic/Multiplication");
BENCHMARK(Mat4Determinant)->Name("Mat4/Geometry/Determinant");
BENCHMARK(Mat4Transpose)->Name("Mat4/Geometry/Transpose");
BENCHMARK(Mat4Transposed)->Name("Mat4/Geometry/Transposed");
BENCHMARK(Mat4Invert)->Name("Mat4/Geometry/Invert");
BENCHMARK(Mat4Inverse)->Name("Mat4/Geometry/Inverse");
BENCHMARK(Mat4Abs)->Name("Mat4/ComponentOperations/Abs");
BENCHMARK(Mat4Clamp)->Name("Mat4/ComponentOperations/Clamp");
BENCHMARK(Mat4Min)->Name("Mat4/ComponentOperations/Min");
BENCHMARK(Mat4Max)->Name("Mat4/ComponentOperations/Max");
BENCHMARK(Mat4Scale)->Name("Mat4/Transformation/Scale");
BENCHMARK(Mat4Translate)->Name("Mat4/Transformation/Translate");
BENCHMARK(Mat4Rotate)->Name("Mat4/Transformation/Rotate");
BENCHMARK(Mat4Perspective)->Name("Mat4/Projection/Perspective");
BENCHMARK(Mat4PerspectiveInfinite)->Name("Mat4/Projection/InfinitePerspective");
BENCHMARK(Mat4Orthographic)->Name("Mat4/Projection/Orthographic");
BENCHMARK(Mat4LookAt)->Name("Mat4/Camera/LookAt");
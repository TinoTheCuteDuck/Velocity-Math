#include "math/angles.hpp"

#include <benchmark/benchmark.h>

using namespace Velocity::Math;

static void AnglesToRadians(benchmark::State& state) {
    float angle = 61;

    for (auto _ : state) {
        angle = Angles::toRadians(angle);
        benchmark::DoNotOptimize(angle);
    }
}

static void AnglesToDegrees(benchmark::State& state) {
    float angle = 0.8;

    for (auto _ : state) {
        angle = Angles::toDegrees(angle);
        benchmark::DoNotOptimize(angle);
    }
}

BENCHMARK(AnglesToRadians)->Name("Angles/ToRadians");
BENCHMARK(AnglesToDegrees)->Name("Angles/ToDegrees");
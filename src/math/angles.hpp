#pragma once

#include <numbers>

namespace Velocity::Math::Angles {
// Constants
constexpr float PI = std::numbers::pi;
constexpr float degreesToRadians = PI / 180.0f;
constexpr float radiansToDegrees = 180.0f / PI;

// Methods
constexpr float toRadians(const float degrees) {
    return degrees * degreesToRadians;
}
constexpr float toDegrees(const float radians) {
    return radians * radiansToDegrees;
}
}
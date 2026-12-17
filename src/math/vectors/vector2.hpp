// ================================================================
// __      ________ _      ____   _____ _____ _________     __
// \ \    / /  ____| |    / __ \ / ____|_   _|__   __\ \   / /
//  \ \  / /| |__  | |   | |  | | |      | |    | |   \ \_/ /
//   \ \/ / |  __| | |   | |  | | |      | |    | |    \   /
//    \  /  | |____| |___| |__| | |____ _| |_   | |     | |
//     \/   |______|______\____/ \_____|_____|  |_|     |_|
//
//
//  __  __       _______ _    _
// |  \/  |   /\|__   __| |  | |
// | \  / |  /  \  | |  | |__| |
// | |\/| | / /\ \ | |  |  __  |
// | |  | |/ ____ \| |  | |  | |
// |_|  |_/_/    \_\_|  |_|  |_|
//
// The math library used for Velocity Engine
// ================================================================

// Copyright (c) 2026 TinoTheCuteDuck
// SPDX-License-Identifier: MIT

#pragma once

#include "math/defines.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ostream>

namespace Velocity::Math {
template <typename T>
struct Vector2T {
    // Members
    union { T x, r, s; };
    union { T y, g, t; };

    VELOCITY_MATH_SWIZZLE_VECTOR2

    // Constructors
    constexpr Vector2T() : x(0.0f), y(0.0f) {}
    constexpr Vector2T(const T xy) : x(xy), y(xy) {}
    constexpr Vector2T(const T x, const T y) : x(x), y(y) {}
    constexpr Vector2T(const T values[2]) : x(values[0]), y(values[1]) {}

    // Static constants
    static const Vector2T zero;
    static const Vector2T one;
    static const Vector2T right;
    static const Vector2T up;

    // Compound vector assignment
    constexpr Vector2T& operator+=(const Vector2T& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    constexpr Vector2T& operator-=(const Vector2T& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
    constexpr Vector2T& operator*=(const Vector2T& other) {
        x *= other.x;
        y *= other.y;
        return *this;
    }
    constexpr Vector2T& operator/=(const Vector2T& other) {
        if (std::abs(other.x) < VELOCITY_MATH_EPSILON || std::abs(other.y) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector2 by zero");
            return *this;
        }

        x /= other.x;
        y /= other.y;
        return *this;
    }

    // Arithmetic vector operators
    constexpr Vector2T operator+(const Vector2T& other) const {
        return {
            x + other.x,
            y + other.y
        };
    }
    constexpr Vector2T operator-(const Vector2T& other) const {
        return {
            x - other.x,
            y - other.y
        };
    }
    constexpr Vector2T operator*(const Vector2T& other) const {
        return {
            x * other.x,
            y * other.y
        };
    }
    constexpr Vector2T operator/(const Vector2T& other) const {
        if (std::abs(other.x) < VELOCITY_MATH_EPSILON || std::abs(other.y) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector2 by zero");
            return *this;
        }

        return {
            x / other.x,
            y / other.y
        };
    }

    // Compound scalar assignment
    constexpr Vector2T& operator+=(const float scalar) {
        x += scalar;
        y += scalar;
        return *this;
    }
    constexpr Vector2T& operator-=(const float scalar) {
        x -= scalar;
        y -= scalar;
        return *this;
    }
    constexpr Vector2T& operator*=(const float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }
    constexpr Vector2T& operator/=(const float scalar) {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector2 by zero");
            return *this;
        }

        x /= scalar;
        y /= scalar;
        return *this;
    }

    // Arithmetic scalar operators
    constexpr Vector2T operator+(const float scalar) const {
        return {
            x + scalar,
            y + scalar
        };
    }
    constexpr Vector2T operator-(const float scalar) const {
        return {
            x - scalar,
            y - scalar
        };
    }
    constexpr Vector2T operator*(const float scalar) const {
        return {
            x * scalar,
            y * scalar
        };
    }
    constexpr Vector2T operator/(const float scalar) const {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector2 by zero");
            return *this;
        }

        return {
            x / scalar,
            y / scalar
        };
    }

    // Increment operators
    constexpr Vector2T& operator++() {
        ++x;
        ++y;
        return *this;
    }
    constexpr Vector2T& operator--() {
        --x;
        --y;
        return *this;
    }
    constexpr Vector2T operator++(int) {
        const Vector2T old = *this;
        ++*this;
        return old;
    }
    constexpr Vector2T operator--(int) {
        const Vector2T old = *this;
        --*this;
        return old;
    }

    // Miscellaneous operators
    friend constexpr Vector2T operator*(const float scalar, const Vector2T& vector) {
        return vector * scalar;
    }
    constexpr Vector2T operator-() const {
        return {
            -x,
            -y
        };
    }
    constexpr float& operator[](const size_t index) {
        if (index >= 2) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector2");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector2");
            return x;
        }
    }
    constexpr const float& operator[](const size_t index) const {
        if (index >= 2) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector2");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector2");
            return x;
        }
    }
    constexpr bool operator==(const Vector2T& other) const {
        return std::abs(x - other.x) < VELOCITY_MATH_EPSILON &&
               std::abs(y - other.y) < VELOCITY_MATH_EPSILON;
    }
    constexpr bool operator!=(const Vector2T& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& os, const Vector2T& vector) {
        os << "(" << (std::abs(vector.x) > VELOCITY_MATH_EPSILON ? vector.x : 0.0f) << ", "
           << (std::abs(vector.y) > VELOCITY_MATH_EPSILON ? vector.y : 0.0f)
           << ")";
        return os;
    }

    // Member methods
    constexpr Vector2T& normalize() {
        const float len = length();
        if (std::abs(len) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to normalize Vector2 with length zero");
            return *this;
        }

        x /= len;
        y /= len;
        return *this;
    }
    [[nodiscard]] constexpr Vector2T normalized() const {
        const float len = length();
        if (std::abs(len) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to normalize Vector2 with length zero");
            return *this;
        }

        return {
            x / len,
            y / len
        };
    }
    [[nodiscard]] constexpr Vector2T reciprocal() const {
        return {
            std::abs(x) > VELOCITY_MATH_EPSILON ? 1.0f / x : 0.0f,
            std::abs(y) > VELOCITY_MATH_EPSILON ? 1.0f / y : 0.0f
        };
    }
    [[nodiscard]] constexpr float length() const {
        return std::sqrt(x * x + y * y);
    }
    [[nodiscard]] constexpr float lengthSquared() const {
        return x * x + y * y;
    }

    // Static methods
    static constexpr float distance(const Vector2T& a, const Vector2T& b) {
        return (a - b).length();
    }
    static constexpr float distanceSquared(const Vector2T& a, const Vector2T& b) {
        return (a - b).lengthSquared();
    }
    static constexpr float angle(const Vector2T& a, const Vector2T& b) {
        return std::acos(std::clamp(dot(a.normalized(), b.normalized()), -1.0f, 1.0f));
    }

    static constexpr float dot(const Vector2T& a, const Vector2T& b) {
        return a.x * b.x + a.y * b.y;
    }
    static constexpr Vector2T reflect(const Vector2T& incident, const Vector2T& normal) {
        // normal vector must be normalized
        if (normal.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to reflect Vector2 with length zero normal");
            return incident;
        }

        const Vector2T projected = dot(incident, normal) * normal;
        const Vector2T tangential = incident - projected;
        const Vector2T reflected = tangential - projected;
        return reflected;
    }
    static constexpr Vector2T refract(const Vector2T& incident, const Vector2T& normal, const float eta) {
        // normal and incident vector must be normalized
        if (incident.lengthSquared() < VELOCITY_MATH_EPSILON || normal.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to refract Vector2 with length zero incident or normal");
            return incident;
        }

        const Vector2T incidentPerpendicular = dot(incident, normal) * normal;
        const Vector2T incidentParallel = incident - incidentPerpendicular;
        const Vector2T refractedParallel = incidentParallel * eta;

        if (refractedParallel.lengthSquared() > 1) {
            return zero;
        }

        const Vector2T refractedPerpendicular = std::sqrt(std::max(0.0f, 1.0f - refractedParallel.lengthSquared())) * -normal;
        const Vector2T refracted = refractedParallel + refractedPerpendicular;
        return refracted;
    }

    static constexpr Vector2T min(const Vector2T& a, const Vector2T& b) {
        return {std::min(a.x, b.x), std::min(a.y, b.y)};
    }
    static constexpr Vector2T max(const Vector2T& a, const Vector2T& b) {
        return {std::max(a.x, b.x), std::max(a.y, b.y)};
    }
    static constexpr Vector2T abs(const Vector2T& vector) {
        return {
            std::abs(vector.x),
            std::abs(vector.y)
        };
    }
    static constexpr Vector2T clamp(const Vector2T& vector, const Vector2T& min, const Vector2T& max) {
        return {
            std::clamp(vector.x, min.x, max.x),
            std::clamp(vector.y, min.y, max.y)
        };
    }

    static constexpr Vector2T lerp(const Vector2T& a, const Vector2T& b, const float t) {
        return a + t * (b - a);
    }
};

using Vector2 = Vector2T<float>;
using Vector2d = Vector2T<double>;
using Vector2i = Vector2T<int>;
using Vector2u = Vector2T<unsigned int>;

template <typename T>
constexpr Vector2T<T> Vector2T<T>::zero = Vector2(0.0f);
template <typename T>
constexpr Vector2T<T> Vector2T<T>::one = Vector2(1.0f);
template <typename T>
constexpr Vector2T<T> Vector2T<T>::right = Vector2(1.0f, 0.0f);
template <typename T>
constexpr Vector2T<T> Vector2T<T>::up = Vector2(0.0f, 1.0f);
}
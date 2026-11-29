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
#include "math/vectors/vector2.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ostream>

namespace Velocity::Math {
struct Vector3 {
    // Members
    union { float x, r, s; };
    union { float y, g, t; };
    union { float z, b, p; };

    VELOCITY_MATH_SWIZZLE_VECTOR3

    // Constructors
    constexpr Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    constexpr Vector3(const float xyz) : x(xyz), y(xyz), z(xyz) {}
    constexpr Vector3(const float x, const float y, const float z) : x(x), y(y), z(z) {}
    constexpr Vector3(const Vector2& other, const float z) : x(other.x), y(other.y), z(z) {}
    constexpr Vector3(const float x, const Vector2& other) : x(x), y(other.x), z(other.y) {}
    constexpr Vector3(const float values[3]) : x(values[0]), y(values[1]), z(values[2]) {}

    // Static constants
    static const Vector3 zero;
    static const Vector3 one;
    static const Vector3 right;
    static const Vector3 up;
    static const Vector3 forward;

    // Compound vector assignment
    constexpr Vector3& operator+=(const Vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    constexpr Vector3& operator-=(const Vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
    constexpr Vector3& operator*=(const Vector3& other) {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }
    constexpr Vector3& operator/=(const Vector3& other) {
        if (std::abs(other.x) < VELOCITY_MATH_EPSILON || std::abs(other.y) < VELOCITY_MATH_EPSILON || std::abs(other.z) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector3 by zero");
            return *this;
        }

        x /= other.x;
        y /= other.y;
        z /= other.z;
        return *this;
    }

    // Arithmetic vector operators
    constexpr Vector3 operator+(const Vector3& other) const {
        return {
            x + other.x,
            y + other.y,
            z + other.z
        };
    }
    constexpr Vector3 operator-(const Vector3& other) const {
        return {
            x - other.x,
            y - other.y,
            z - other.z
        };
    }
    constexpr Vector3 operator*(const Vector3& other) const {
        return {
            x * other.x,
            y * other.y,
            z * other.z
        };
    }
    constexpr Vector3 operator/(const Vector3& other) const {
        if (std::abs(other.x) < VELOCITY_MATH_EPSILON || std::abs(other.y) < VELOCITY_MATH_EPSILON || std::abs(other.z) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector3 by zero");
            return *this;
        }

        return {
            x / other.x,
            y / other.y,
            z / other.z
        };
    }

    // Compound scalar assignment
    constexpr Vector3& operator+=(const float scalar) {
        x += scalar;
        y += scalar;
        z += scalar;
        return *this;
    }
    constexpr Vector3& operator-=(const float scalar) {
        x -= scalar;
        y -= scalar;
        z -= scalar;
        return *this;
    }
    constexpr Vector3& operator*=(const float scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }
    constexpr Vector3& operator/=(const float scalar) {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector3 by zero");
            return *this;
        }

        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }

    // Arithmetic scalar operators
    constexpr Vector3 operator+(const float scalar) const {
        return {
            x + scalar,
            y + scalar,
            z + scalar
        };
    }
    constexpr Vector3 operator-(const float scalar) const {
        return {
            x - scalar,
            y - scalar,
            z - scalar
        };
    }
    constexpr Vector3 operator*(const float scalar) const {
        return {
            x * scalar,
            y * scalar,
            z * scalar
        };
    }
    constexpr Vector3 operator/(const float scalar) const {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector3 by zero");
            return *this;
        }

        return {
            x / scalar,
            y / scalar,
            z / scalar
        };
    }

    // Increment operators
    constexpr Vector3& operator++() {
        ++x;
        ++y;
        ++z;
        return *this;
    }
    constexpr Vector3& operator--() {
        --x;
        --y;
        --z;
        return *this;
    }
    constexpr Vector3 operator++(int) {
        const Vector3 old = *this;
        ++*this;
        return old;
    }
    constexpr Vector3 operator--(int) {
        const Vector3 old = *this;
        --*this;
        return old;
    }

    // Miscellaneous operators
    friend constexpr Vector3 operator*(const float scalar, const Vector3& vector) {
        return vector * scalar;
    }
    constexpr Vector3 operator-() const {
        return {
            -x,
            -y,
            -z
        };
    }
    constexpr float& operator[](const size_t index) {
        if (index >= 3) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector3");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector3");
            return x;
        }
    }
    constexpr const float& operator[](const size_t index) const {
        if (index >= 3) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector3");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector3");
            return x;
        }
    }
    constexpr bool operator==(const Vector3& other) const {
        return std::abs(x - other.x) < VELOCITY_MATH_EPSILON &&
               std::abs(y - other.y) < VELOCITY_MATH_EPSILON &&
               std::abs(z - other.z) < VELOCITY_MATH_EPSILON;
    }
    constexpr bool operator!=(const Vector3& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& os, const Vector3& vector) {
        os << "("
           << (std::abs(vector.x) > VELOCITY_MATH_EPSILON ? vector.x : 0.0f) << ", "
           << (std::abs(vector.y) > VELOCITY_MATH_EPSILON ? vector.y : 0.0f) << ", "
           << (std::abs(vector.z) > VELOCITY_MATH_EPSILON ? vector.z : 0.0f)
           << ")";
        return os;
    }

    // Member methods
    constexpr Vector3& normalize() {
        const float len = length();
        if (std::abs(len) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to normalize Vector3 with length zero");
            return *this;
        }

        x /= len;
        y /= len;
        z /= len;
        return *this;
    }
    [[nodiscard]] constexpr Vector3 normalized() const {
        const float len = length();
        if (std::abs(len) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to normalize Vector3 with length zero");
            return *this;
        }

        return {
            x / len,
            y / len,
            z / len
        };
    }
    [[nodiscard]] constexpr Vector3 reciprocal() const {
        return {
            std::abs(x) > VELOCITY_MATH_EPSILON ? 1.0f / x : 0.0f,
            std::abs(y) > VELOCITY_MATH_EPSILON ? 1.0f / y : 0.0f,
            std::abs(z) > VELOCITY_MATH_EPSILON ? 1.0f / z : 0.0f
        };
    }
    [[nodiscard]] constexpr float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }
    [[nodiscard]] constexpr float lengthSquared() const {
        return x * x + y * y + z * z;
    }

    // Static methods
    static constexpr float distance(const Vector3& a, const Vector3& b) {
        return (a - b).length();
    }
    static constexpr float distanceSquared(const Vector3& a, const Vector3& b) {
        return (a - b).lengthSquared();
    }
    static constexpr float angle(const Vector3& a, const Vector3& b) {
        return std::acos(std::clamp(dot(a.normalized(), b.normalized()), -1.0f, 1.0f));
    }

    static constexpr float dot(const Vector3& a, const Vector3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
    static constexpr Vector3 cross(const Vector3& a, const Vector3& b) {
        return {
            a.y * b.z - b.y * a.z,
            b.x * a.z - a.x * b.z,
            a.x * b.y - b.x * a.y
        };
    }
    static constexpr Vector3 reflect(const Vector3& incident, const Vector3& normal) {
        // normal vector must be normalized
        if (normal.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to reflect Vector3 with length zero normal");
            return incident;
        }

        const Vector3 projected = dot(incident, normal) * normal;
        const Vector3 tangential = incident - projected;
        const Vector3 reflected = tangential - projected;
        return reflected;
    }
    static constexpr Vector3 refract(const Vector3& incident, const Vector3& normal, const float eta) {
        // normal and incident vector must be normalized
        if (incident.lengthSquared() < VELOCITY_MATH_EPSILON || normal.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to refract Vector4 with length zero incident or normal");
            return incident;
        }

        const Vector3 incidentPerpendicular = dot(incident, normal) * normal;
        const Vector3 incidentParallel = incident - incidentPerpendicular;
        const Vector3 refractedParallel = incidentParallel * eta;

        if (refractedParallel.lengthSquared() > 1) {
            return zero;
        }

        const Vector3 refractedPerpendicular = std::sqrt(std::max(0.0f, 1.0f - refractedParallel.lengthSquared())) * -normal;
        const Vector3 refracted = refractedParallel + refractedPerpendicular;
        return refracted;
    }

    static constexpr Vector3 min(const Vector3& a, const Vector3& b) {
        return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z)};
    }
    static constexpr Vector3 max(const Vector3& a, const Vector3& b) {
        return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)};
    }
    static constexpr Vector3 abs(const Vector3& vector) {
        return {
            std::abs(vector.x),
            std::abs(vector.y),
            std::abs(vector.z)
        };
    }
    static constexpr Vector3 clamp(const Vector3& vector, const Vector3& min, const Vector3& max) {
        return {
            std::clamp(vector.x, min.x, max.x),
            std::clamp(vector.y, min.y, max.y),
            std::clamp(vector.z, min.z, max.z)
        };
    }

    static constexpr Vector3 lerp(const Vector3& a, const Vector3& b, const float t) {
        return a + t * (b - a);
    }
};

constexpr Vector3 Vector3::zero = Vector3(0.0f);
constexpr Vector3 Vector3::one = Vector3(1.0f);
constexpr Vector3 Vector3::right = Vector3(1.0f, 0.0f, 0.0f);
constexpr Vector3 Vector3::up = Vector3(0.0f, 1.0f, 0.0f);
constexpr Vector3 Vector3::forward = Vector3(0.0f, 0.0f, -1.0f);
}
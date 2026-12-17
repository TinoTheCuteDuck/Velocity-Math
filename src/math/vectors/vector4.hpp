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
#include "math/vectors/vector3.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ostream>

namespace Velocity::Math {
template <typename T>
struct Vector4T {
    // Members
    union { T x, r, s; };
    union { T y, g, t; };
    union { T z, b, p; };
    union { T w, a, q; };

    VELOCITY_MATH_SWIZZLE_VECTOR4

    // Constructors
    constexpr Vector4T() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    constexpr Vector4T(const T xyzw) : x(xyzw), y(xyzw), z(xyzw), w(xyzw) {}
    constexpr Vector4T(const T x, const T y, const T z, const T w) : x(x), y(y), z(z), w(w) {}
    constexpr Vector4T(const Vector2& vec, const T z, const T w) : x(vec.x), y(vec.y), z(z), w(w) {}
    constexpr Vector4T(const T x, const Vector2& vec, const float w) : x(x), y(vec.x), z(vec.y), w(w) {}
    constexpr Vector4T(const T x, const float y, const Vector2& vec) : x(x), y(y), z(vec.x), w(vec.y) {}
    constexpr Vector4T(const Vector2& vec1, const Vector2& vec2) : x(vec1.x), y(vec1.y), z(vec2.x), w(vec2.y) {}
    constexpr Vector4T(const Vector3& vec, const float w) : x(vec.x), y(vec.y), z(vec.z), w(w) {}
    constexpr Vector4T(const T x, const Vector3& vec) : x(x), y(vec.x), z(vec.y), w(vec.z) {}
    constexpr Vector4T(const T values[4]) : x(values[0]), y(values[1]), z(values[2]), w(values[3]) {}

    // Static constants
    static const Vector4T zero;
    static const Vector4T one;

    // Compound vector assignment
    constexpr Vector4T& operator+=(const Vector4T& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;
        return *this;
    }
    constexpr Vector4T& operator-=(const Vector4T& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        w -= other.w;
        return *this;
    }
    constexpr Vector4T& operator*=(const Vector4T& other) {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        w *= other.w;
        return *this;
    }
    constexpr Vector4T& operator/=(const Vector4T& other) {
        if (std::abs(other.x) < VELOCITY_MATH_EPSILON || std::abs(other.y) < VELOCITY_MATH_EPSILON || std::abs(other.z) < VELOCITY_MATH_EPSILON || std::abs(other.w) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector4 by zero");
            return *this;
        }

        x /= other.x;
        y /= other.y;
        z /= other.z;
        w /= other.w;
        return *this;
    }

    // Arithmetic vector operators
    constexpr Vector4T operator+(const Vector4T& other) const {
        return {
            x + other.x,
            y + other.y,
            z + other.z,
            w + other.w
        };
    }
    constexpr Vector4T operator-(const Vector4T& other) const {
        return {
            x - other.x,
            y - other.y,
            z - other.z,
            w - other.w
        };
    }
    constexpr Vector4T operator*(const Vector4T& other) const {
        return {
            x * other.x,
            y * other.y,
            z * other.z,
            w * other.w
        };
    }
    constexpr Vector4T operator/(const Vector4T& other) const {
        if (std::abs(other.x) < VELOCITY_MATH_EPSILON || std::abs(other.y) < VELOCITY_MATH_EPSILON || std::abs(other.z) < VELOCITY_MATH_EPSILON || std::abs(other.w) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector4 by zero");
            return *this;
        }

        return {
            x / other.x,
            y / other.y,
            z / other.z,
            w / other.w
        };
    }

    // Compound scalar assignment
    constexpr Vector4T& operator+=(const float scalar) {
        x += scalar;
        y += scalar;
        z += scalar;
        w += scalar;
        return *this;
    }
    constexpr Vector4T& operator-=(const float scalar) {
        x -= scalar;
        y -= scalar;
        z -= scalar;
        w -= scalar;
        return *this;
    }
    constexpr Vector4T& operator*=(const float scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        w *= scalar;
        return *this;
    }
    constexpr Vector4T& operator/=(const float scalar) {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector4 by zero");
            return *this;
        }

        x /= scalar;
        y /= scalar;
        z /= scalar;
        w /= scalar;
        return *this;
    }

    // Arithmetic scalar operators
    constexpr Vector4T operator+(const float scalar) const {
        return {
            x + scalar,
            y + scalar,
            z + scalar,
            w + scalar
        };
    }
    constexpr Vector4T operator-(const float scalar) const {
        return {
            x - scalar,
            y - scalar,
            z - scalar,
            w - scalar
        };
    }
    constexpr Vector4T operator*(const float scalar) const {
        return {
            x * scalar,
            y * scalar,
            z * scalar,
            w * scalar
        };
    }
    constexpr Vector4T operator/(const float scalar) const {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Vector4 by zero");
            return *this;
        }

        return {
            x / scalar,
            y / scalar,
            z / scalar,
            w / scalar
        };
    }

    // Increment operators
    constexpr Vector4T& operator++() {
        ++x;
        ++y;
        ++z;
        ++w;
        return *this;
    }
    constexpr Vector4T& operator--() {
        --x;
        --y;
        --z;
        --w;
        return *this;
    }
    constexpr Vector4T operator++(int) {
        const Vector4T old = *this;
        ++*this;
        return old;
    }
    constexpr Vector4T operator--(int) {
        const Vector4T old = *this;
        --*this;
        return old;
    }

    // Miscellaneous operators
    friend constexpr Vector4T operator*(const float scalar, const Vector4T& vector) {
        return vector * scalar;
    }
    constexpr Vector4T operator-() const {
        return {
            -x,
            -y,
            -z,
            -w
        };
    }
    constexpr float& operator[](const size_t index) {
        if (index >= 4) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector4");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        case 3: return w;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector4");
            return x;
        }
    }
    constexpr const float& operator[](const size_t index) const {
        if (index >= 4) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector4");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        case 3: return w;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on Vector4");
            return x;
        }
    }
    constexpr bool operator==(const Vector4T& other) const {
        return std::abs(x - other.x) < VELOCITY_MATH_EPSILON &&
               std::abs(y - other.y) < VELOCITY_MATH_EPSILON &&
               std::abs(z - other.z) < VELOCITY_MATH_EPSILON &&
               std::abs(w - other.w) < VELOCITY_MATH_EPSILON;
    }
    constexpr bool operator!=(const Vector4T& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& os, const Vector4T& vector) {
        os << "("
           << (std::abs(vector.x) > VELOCITY_MATH_EPSILON ? vector.x : 0.0f) << ", "
           << (std::abs(vector.y) > VELOCITY_MATH_EPSILON ? vector.y : 0.0f) << ", "
           << (std::abs(vector.z) > VELOCITY_MATH_EPSILON ? vector.z : 0.0f) << ", "
           << (std::abs(vector.w) > VELOCITY_MATH_EPSILON ? vector.w : 0.0f)
           << ")";
        return os;
    }

    // Member methods
    constexpr Vector4T& normalize() {
        const float len = length();
        if (std::abs(len) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to normalize Vector4 with length zero");
            return *this;
        }

        x /= len;
        y /= len;
        z /= len;
        w /= len;
        return *this;
    }
    [[nodiscard]] constexpr Vector4T normalized() const {
        const float len = length();
        if (std::abs(len) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to normalize Vector4 with length zero");
            return *this;
        }

        return {
            x / len,
            y / len,
            z / len,
            w / len
        };
    }
    [[nodiscard]] constexpr Vector4T reciprocal() const {
        return {
            std::abs(x) > VELOCITY_MATH_EPSILON ? 1.0f / x : 0.0f,
            std::abs(y) > VELOCITY_MATH_EPSILON ? 1.0f / y : 0.0f,
            std::abs(z) > VELOCITY_MATH_EPSILON ? 1.0f / z : 0.0f,
            std::abs(w) > VELOCITY_MATH_EPSILON ? 1.0f / w : 0.0f,
        };
    }
    [[nodiscard]] constexpr float length() const {
        return std::sqrt(x * x + y * y + z * z + w * w);
    }
    [[nodiscard]] constexpr float lengthSquared() const {
        return x * x + y * y + z * z + w * w;
    }

    // Static methods
    static constexpr float distance(const Vector4T& a, const Vector4T& b) {
        return (a - b).length();
    }
    static constexpr float distanceSquared(const Vector4T& a, const Vector4T& b) {
        return (a - b).lengthSquared();
    }
    static constexpr float angle(const Vector4T& a, const Vector4T& b) {
        return std::acos(std::clamp(dot(a.normalized(), b.normalized()), -1.0f, 1.0f));
    }

    static constexpr float dot(const Vector4T& a, const Vector4T& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    }
    static constexpr Vector4T reflect(const Vector4T& incident, const Vector4T& normal) {
        // normal vector must be normalized
        if (normal.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to reflect Vector4 with length zero normal");
            return incident;
        }

        const Vector4T projected = dot(incident, normal) * normal;
        const Vector4T tangential = incident - projected;
        const Vector4T reflected = tangential - projected;
        return reflected;
    }
    static constexpr Vector4T refract(const Vector4T& incident, const Vector4T& normal, const float eta) {
        // normal and incident vector must be normalized
        if (incident.lengthSquared() < VELOCITY_MATH_EPSILON || normal.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to refract Vector4 with length zero incident or normal");
            return incident;
        }

        const Vector4T incidentPerpendicular = dot(incident, normal) * normal;
        const Vector4T incidentParallel = incident - incidentPerpendicular;
        const Vector4T refractedParallel = incidentParallel * eta;

        if (refractedParallel.lengthSquared() > 1) {
            return zero;
        }

        const Vector4T refractedPerpendicular = std::sqrt(std::max(0.0f, 1.0f - refractedParallel.lengthSquared())) * -normal;
        const Vector4T refracted = refractedParallel + refractedPerpendicular;
        return refracted;
    }

    static constexpr Vector4T min(const Vector4T& a, const Vector4T& b) {
        return {std::min(a.x, b.x), std::min(a.y, b.y), std::min(a.z, b.z), std::min(a.w, b.w)};
    }
    static constexpr Vector4T max(const Vector4T& a, const Vector4T& b) {
        return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z), std::max(a.w, b.w)};
    }
    static constexpr Vector4T abs(const Vector4T& vector) {
        return {
            std::abs(vector.x),
            std::abs(vector.y),
            std::abs(vector.z),
            std::abs(vector.w)
        };
    }
    static constexpr Vector4T clamp(const Vector4T& vector, const Vector4T& min, const Vector4T& max) {
        return {
            std::clamp(vector.x, min.x, max.x),
            std::clamp(vector.y, min.y, max.y),
            std::clamp(vector.z, min.z, max.z),
            std::clamp(vector.w, min.w, max.w)
        };
    }

    static constexpr Vector4T lerp(const Vector4T& a, const Vector4T& b, const float t) {
        return a + t * (b - a);
    }
};

using Vector4 = Vector4T<float>;
using Vector4d = Vector4T<double>;
using Vector4i = Vector4T<int>;
using Vector4u = Vector4T<unsigned int>;

template <typename T>
constexpr Vector4T<T> Vector4T<T>::zero = Vector4T(0.0f);
template <typename T>
constexpr Vector4T<T> Vector4T<T>::one = Vector4T(1.0f);
}
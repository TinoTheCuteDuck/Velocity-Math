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

#include "angles.hpp"
#include "defines.hpp"
#include "math/vectors/vector2.hpp"
#include "math/vectors/vector3.hpp"
#include "math/vectors/vector4.hpp"
#include "math/matrices/mat3.hpp"

#include <cmath>
#include <algorithm>
#include <cstddef>
#include <ostream>

namespace Velocity::Math {
template <typename T>
struct QuaternionT {
    // Members
    T x, y, z, w;

    VELOCITY_MATH_SWIZZLE_QUATERNION

    // Constructors
    constexpr QuaternionT() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    constexpr QuaternionT(const T x, const T y, const T z, const T w) : x(x), y(y), z(z), w(w) {}
    constexpr QuaternionT(const Vector2& vec, const T z, const T w) : x(vec.x), y(vec.y), z(z), w(w) {}
    constexpr QuaternionT(const T x, const Vector2& vec, const T w) : x(x), y(vec.x), z(vec.y), w(w) {}
    constexpr QuaternionT(const T x, const T y, const Vector2& vec) : x(x), y(y), z(vec.x), w(vec.y) {}
    constexpr QuaternionT(const Vector2& vec1, const Vector2& vec2) : x(vec1.x), y(vec1.y), z(vec2.x), w(vec2.y) {}
    constexpr QuaternionT(const Vector3& vec, const T w) : x(vec.x), y(vec.y), z(vec.z), w(w) {}
    constexpr QuaternionT(const T x, const Vector3& vec) : x(x), y(vec.x), z(vec.y), w(vec.z) {}
    constexpr QuaternionT(const Vector4& vec) : x(vec.x), y(vec.y), z(vec.z), w(vec.w) {}
    constexpr QuaternionT(const T values[4]) : x(values[0]), y(values[1]), z(values[2]), w(values[3]) {}

    // Static constants
    static const QuaternionT zero;
    static const QuaternionT identity;

    // Compound quaternion assignment
    constexpr QuaternionT& operator+=(const QuaternionT& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        w += other.w;

        return *this;
    }
    constexpr QuaternionT& operator-=(const QuaternionT& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        w -= other.w;

        return *this;
    }
    constexpr QuaternionT& operator*=(const QuaternionT& other) {
        *this = {
            x * other.w + y * other.z - z * other.y + w * other.x,
            -x * other.z + y * other.w + z * other.x + w * other.y,
            x * other.y - y * other.x + z * other.w + w * other.z,
            -x * other.x - y * other.y - z * other.z + w * other.w
        };

        return *this;
    }
    constexpr QuaternionT& operator/=(const QuaternionT& other) {
        *this = *this * other.inverse();

        return *this;
    }

    // Arithmetic quaternion operators
    constexpr QuaternionT operator+(const QuaternionT& other) const {
        return {
            x + other.x,
            y + other.y,
            z + other.z,
            w + other.w
        };
    }
    constexpr QuaternionT operator-(const QuaternionT& other) const {
        return {
            x - other.x,
            y - other.y,
            z - other.z,
            w - other.w
        };
    }
    constexpr QuaternionT operator*(const QuaternionT& other) const {
        return {
            x * other.w + y * other.z - z * other.y + w * other.x,
            -x * other.z + y * other.w + z * other.x + w * other.y,
            x * other.y - y * other.x + z * other.w + w * other.z,
            -x * other.x - y * other.y - z * other.z + w * other.w
        };
    }
    constexpr QuaternionT operator/(const QuaternionT& other) const {
        return *this * other.inverse();
    }

    // Compound scalar assignment
    constexpr QuaternionT& operator+=(const float scalar) {
        x += scalar;
        y += scalar;
        z += scalar;
        w += scalar;

        return *this;
    }
    constexpr QuaternionT& operator-=(const float scalar) {
        x -= scalar;
        y -= scalar;
        z -= scalar;
        w -= scalar;

        return *this;
    }
    constexpr QuaternionT& operator*=(const float scalar) {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        w *= scalar;

        return *this;
    }
    constexpr QuaternionT& operator/=(const float scalar) {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide QuaternionT by zero");
            return *this;
        }

        x /= scalar;
        y /= scalar;
        z /= scalar;
        w /= scalar;

        return *this;
    }

    // Arithmetic scalar operators
    constexpr QuaternionT operator+(const float scalar) const {
        return {
            x + scalar,
            y + scalar,
            z + scalar,
            w + scalar
        };
    }
    constexpr QuaternionT operator-(const float scalar) const {
        return {
            x - scalar,
            y - scalar,
            z - scalar,
            w - scalar
        };
    }
    constexpr QuaternionT operator*(const float scalar) const {
        return {
            x * scalar,
            y * scalar,
            z * scalar,
            w * scalar
        };
    }
    constexpr QuaternionT operator/(const float scalar) const {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide QuaternionT by zero");
            return *this;
        }

        return {
            x / scalar,
            y / scalar,
            z / scalar,
            w / scalar
        };
    }

    // Miscellaneous operators
    friend constexpr QuaternionT operator*(const float scalar, const QuaternionT& quaternion) {
        return quaternion * scalar;
    }
    constexpr Vector3 operator*(const Vector3& vector) const {
        const QuaternionT vq = {vector, 0.0f};
        const QuaternionT result = *this * vq * conjugated();

        return result.xyz();
    }
    constexpr QuaternionT operator-() const {
        return {-x, -y, -z, -w};
    }
    constexpr float& operator[](const size_t index) {
        if (index >= 4) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on QuaternionT");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        case 3: return w;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on QuaternionT");
            return x;
        }
    }
    constexpr const float& operator[](const size_t index) const {
        if (index >= 4) {
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on QuaternionT");
            return x;
        }

        switch (index) {
        case 0: return x;
        case 1: return y;
        case 2: return z;
        case 3: return w;
        default:
            VELOCITY_MATH_ERROR("Tried to access index out of bounds on QuaternionT");
            return x;
        }
    }
    constexpr bool operator==(const QuaternionT& other) const {
        return (std::abs(x - other.x) < VELOCITY_MATH_EPSILON &&
                std::abs(y - other.y) < VELOCITY_MATH_EPSILON &&
                std::abs(z - other.z) < VELOCITY_MATH_EPSILON &&
                std::abs(w - other.w) < VELOCITY_MATH_EPSILON) ||

               (std::abs(-x - other.x) < VELOCITY_MATH_EPSILON &&
                std::abs(-y - other.y) < VELOCITY_MATH_EPSILON &&
                std::abs(-z - other.z) < VELOCITY_MATH_EPSILON &&
                std::abs(-w - other.w) < VELOCITY_MATH_EPSILON);
    }
    constexpr bool operator!=(const QuaternionT& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& os, const QuaternionT& quaternion) {
        os << "("
           << (std::abs(quaternion.x) > VELOCITY_MATH_EPSILON ? quaternion.x : 0.0f) << "i, "
           << (std::abs(quaternion.y) > VELOCITY_MATH_EPSILON ? quaternion.y : 0.0f) << "j, "
           << (std::abs(quaternion.z) > VELOCITY_MATH_EPSILON ? quaternion.z : 0.0f) << "k, "
           << (std::abs(quaternion.w) > VELOCITY_MATH_EPSILON ? quaternion.w : 0.0f)
           << ")";
        return os;
    }

    // Member methods
    constexpr QuaternionT& normalize() {
        const float mag = magnitude();
        if (std::abs(mag) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to normalize QuaternionT with magnitude zero");
            return *this;
        }

        x /= mag;
        y /= mag;
        z /= mag;
        w /= mag;
        return *this;
    }
    [[nodiscard]] QuaternionT normalized() const {
        const float mag = magnitude();
        if (std::abs(mag) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Attempted to normalize QuaternionT with magnitude zero");
            return *this;
        }

        return {
            x / mag,
            y / mag,
            z / mag,
            w / mag
        };
    }
    constexpr QuaternionT& conjugate() {
        x = -x;
        y = -y;
        z = -z;

        return *this;
    }
    [[nodiscard]] constexpr QuaternionT conjugated() const {
        return {-x, -y, -z, w};
    }
    constexpr QuaternionT& invert() {
        const float magSquared = magnitudeSquared();
        if (std::abs(magSquared) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to invert QuaternionT with zero magnitude");
            return *this;
        }

        conjugate() /= magSquared;
        return *this;
    }
    [[nodiscard]] constexpr QuaternionT inverse() const {
        const float magSquared = magnitudeSquared();
        if (std::abs(magSquared) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to inverse QuaternionT with zero magnitude");
            return *this;
        }

        return conjugated() / magSquared;
    }

    [[nodiscard]] constexpr float magnitude() const {
        return std::sqrt(x * x + y * y + z * z + w * w);
    }
    [[nodiscard]] constexpr float magnitudeSquared() const {
        return x * x + y * y + z * z + w * w;
    }

    [[nodiscard]] constexpr Vector3 toEuler() const {
        const Vector3 xColumn = *this * Vector3::right;
        const Vector3 yColumn = *this * Vector3::up;
        const Vector3 zColumn = *this * -Vector3::forward;

        const float yaw = std::asin(std::clamp(zColumn.x, -1.0f, 1.0f));
        if (1.0f - std::abs(zColumn.x) < VELOCITY_MATH_EPSILON) {
            float pitch = std::atan2(xColumn.y, yColumn.y);

           if (zColumn.x < 0.0f)
               pitch = -pitch;

            return {pitch, std::copysign(Angles::PI / 2.0f, zColumn.x), 0.0f};
        }

        const float pitch = std::atan2(-zColumn.y / std::cos(yaw), zColumn.z / std::cos(yaw));
        const float roll = std::atan2(-yColumn.x / std::cos(yaw), xColumn.x / std::cos(yaw));

        return {pitch, yaw, roll};
    }
    [[nodiscard]] constexpr Vector4 toAxis() const {
        const float angle = std::acos(std::clamp(w, -1.0f, 1.0f));
        const float divisor = std::sin(angle);

        if (std::abs(divisor) < VELOCITY_MATH_EPSILON) {
            return {Vector3::right, 0.0f};
        }

        const Vector3 vector = xyz() / divisor;
        return {vector, angle * 2};
    }

    // Static methods
    static constexpr float dot(const QuaternionT& a, const QuaternionT& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    }
    // QuaternionT must be normalized
    static constexpr QuaternionT pow(const QuaternionT& quaternion, const float power) {
        const float angle = std::acos(std::clamp(quaternion.w, -1.0f, 1.0f));
        const float divisor = std::sin(angle);

        if (std::abs(divisor) < VELOCITY_MATH_EPSILON) {
            return identity;
        }

        const Vector3 vector = quaternion.xyz() / divisor;
        const float vectorScalar = std::sin(angle * 2.0f * power / 2.0f);
        const float real = std::cos(angle * 2.0f * power / 2.0f);

        return {vector * vectorScalar, real};
    }

    static constexpr QuaternionT fromEuler(const float pitch, const float yaw, const float roll) {
        const QuaternionT qx = {std::sin(pitch * 0.5f), 0.0f, 0.0f, std::cos(pitch * 0.5f)};
        const QuaternionT qy = {0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f)};
        const QuaternionT qz = {0.0f, 0.0f, std::sin(roll * 0.5f), std::cos(roll * 0.5f)};

        return qx * qy * qz;
    }
    static constexpr QuaternionT fromEuler(const Vector3& rotation) {
        const QuaternionT qx = {std::sin(rotation.x * 0.5f), 0.0f, 0.0f, std::cos(rotation.x * 0.5f)};
        const QuaternionT qy = {0.0f, std::sin(rotation.y * 0.5f), 0.0f, std::cos(rotation.y * 0.5f)};
        const QuaternionT qz = {0.0f, 0.0f, std::sin(rotation.z * 0.5f), std::cos(rotation.z * 0.5f)};

        return qx * qy * qz;
    }
    static constexpr QuaternionT fromEulerZYX(const float pitch, const float yaw, const float roll) {
        const QuaternionT qx = {std::sin(pitch * 0.5f), 0.0f, 0.0f, std::cos(pitch * 0.5f)};
        const QuaternionT qy = {0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f)};
        const QuaternionT qz = {0.0f, 0.0f, std::sin(roll * 0.5f), std::cos(roll * 0.5f)};

        return qz * qy * qx;
    }
    static constexpr QuaternionT fromEulerZYX(const Vector3& rotation) {
        const QuaternionT qx = {std::sin(rotation.x * 0.5f), 0.0f, 0.0f, std::cos(rotation.x * 0.5f)};
        const QuaternionT qy = {0.0f, std::sin(rotation.y * 0.5f), 0.0f, std::cos(rotation.y * 0.5f)};
        const QuaternionT qz = {0.0f, 0.0f, std::sin(rotation.z * 0.5f), std::cos(rotation.z * 0.5f)};

        return qz * qy * qx;
    }
    static constexpr QuaternionT fromAxis(const float x, const float y, const float z, const float angle) {
        const float real = std::cos(angle * 0.5f);
        const float scalar = std::sin(angle * 0.5f);
        const Vector3 vec = Vector3(x, y, z) * scalar;

        return {vec, real};
    }
    static constexpr QuaternionT fromAxis(const Vector3& vector, const float angle) {
        const float real = std::cos(angle * 0.5f);
        const float scalar = std::sin(angle * 0.5f);
        const Vector3 vec = vector * scalar;

        return {vec, real};
    }
    static constexpr QuaternionT fromMatrix(const Mat3& matrix) {
        const float firstDiagonalPair = matrix[0][0] + matrix[1][1];
        const float lastDiagonalPair = matrix[1][1] + matrix[2][2];
        const float firstAndLastDiagonalPair = matrix[0][0] + matrix[2][2];
        const float diagonal = matrix[0][0] + matrix[1][1] + matrix[2][2];

        const float xy = matrix[0][1] + matrix[1][0];
        const float xz = matrix[0][2] + matrix[2][0];
        const float yz = matrix[1][2] + matrix[2][1];

        const float wz = matrix[0][1] - matrix[1][0];
        const float wy = matrix[0][2] - matrix[2][0];
        const float wx = matrix[1][2] - matrix[2][1];

        float xComponent;
        float yComponent;
        float zComponent;
        float wComponent = std::sqrt(diagonal / 4.0f + 0.25f);

        if (wComponent < VELOCITY_MATH_EPSILON) {
            const float xSquare = lastDiagonalPair / -2.0f;
            const float ySquare = firstAndLastDiagonalPair / -2.0f;
            const float zSquare = firstDiagonalPair / -2.0f;

            if (xSquare > ySquare && xSquare > zSquare) {
                xComponent = std::sqrt(xSquare);
                yComponent = xy / (4.0f * xComponent);
                zComponent = xz / (4.0f * xComponent);
            } else if (ySquare > zSquare) {
                yComponent = std::sqrt(ySquare);
                xComponent = xy / (4.0f * yComponent);
                zComponent = yz / (4.0f * yComponent);
            } else {
                zComponent = std::sqrt(zSquare);
                xComponent = xz / (4.0f * zComponent);
                yComponent = yz / (4.0f * zComponent);
            }
        } else {
            xComponent = wx / wComponent / 4.0f;
            yComponent = -wy / wComponent / 4.0f;
            zComponent = wz / wComponent / 4.0f;
        }

        return {
            xComponent,
            yComponent,
            zComponent,
            wComponent
        };
    }

    static constexpr QuaternionT lerp(const QuaternionT& a, const QuaternionT& b, const float t) {
        const float angle = dot(a, b);
        if (angle < 0.0f) {
            return (a + t * (-b - a)).normalize();
        }

        return (a + t * (b - a)).normalize();
    }
    static constexpr QuaternionT slerp(const QuaternionT& a, const QuaternionT& b, const float t) {
        const float angle = dot(a, b);
        if (angle < 0.0f) {
            return pow(-b * a.inverse(), t) * a;
        }

        return pow(b * a.inverse(), t) * a;
    }
};

using Quaternion = QuaternionT<float>;
using Quaterniond = Vector4T<double>;
using Quaternioni = Vector4T<int>;
using Quaternionu = Vector4T<unsigned int>;

template <typename T>
constexpr QuaternionT<T> QuaternionT<T>::zero = QuaternionT(0.0f, 0.0f, 0.0f, 0.0f);
template <typename T>
constexpr QuaternionT<T> QuaternionT<T>::identity = QuaternionT(0.0f, 0.0f, 0.0f, 1.0f);
}
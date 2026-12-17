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
#include "math/quaternion.hpp"
#include "math/vectors/vector3.hpp"
#include "math/vectors/vector4.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ostream>
#include <utility>

namespace Velocity::Math {
template <typename T>
struct Mat4T {
  private:
    T m[4][4]; // Column major [column][row]

  public:
    // Constructors
    constexpr Mat4T() : m({1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}) {}
    constexpr Mat4T(const T scale) : m({scale, 0, 0, 0}, {0, scale, 0, 0}, {0, 0, scale, 0}, {0, 0, 0, scale}) {}
    constexpr Mat4T(const T values[16]) : m() {
        for (size_t col = 0; col < 4; col++) {
            for (size_t row = 0; row < 4; row++) {
                m[col][row] = values[col * 4 + row];
            }
        }
    }
    constexpr Mat4T(const Vector4& column0, const Vector4& column1, const Vector4& column2, const Vector4& column3) : m(
        {column0.x, column0.y, column0.z, column0.w},
        {column1.x, column1.y, column1.z, column1.w},
        {column2.x, column2.y, column2.z, column2.w},
        {column3.x, column3.y, column3.z, column3.w}
    ) {}
    constexpr Mat4T(
        const T c0r0, const T c0r1, const T c0r2, const T c0r3,
        const T c1r0, const T c1r1, const T c1r2, const T c1r3,
        const T c2r0, const T c2r1, const T c2r2, const T c2r3,
        const T c3r0, const T c3r1, const T c3r2, const T c3r3
    ) : m({c0r0, c0r1, c0r2, c0r3}, {c1r0, c1r1, c1r2, c1r3}, {c2r0, c2r1, c2r2, c2r3}, {c3r0, c3r1, c3r2, c3r3}) {}

    // Static constants
    static const Mat4T zero;
    static const Mat4T identity;

    // Compound matrix assignment
    constexpr Mat4T& operator+=(const Mat4T& other) {
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                m[col][row] += other[col][row];
            }
        }

        return *this;
    }
    constexpr Mat4T& operator-=(const Mat4T& other) {
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                m[col][row] -= other[col][row];
            }
        }

        return *this;
    }
    constexpr Mat4T& operator*=(const Mat4T& other) {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                for (int k = 0; k < 4; k++) {
                    result[col][row] += other[col][k] * m[k][row];
                }
            }
        }

        *this = result;
        return *this;
    }

    // Arithmetic matrix operators
    constexpr Mat4T operator+(const Mat4T& other) const {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = m[col][row] + other[col][row];
            }
        }

        return result;
    }
    constexpr Mat4T operator-(const Mat4T& other) const {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = m[col][row] - other[col][row];
            }
        }

        return result;
    }
    constexpr Mat4T operator*(const Mat4T& other) const {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                for (int k = 0; k < 4; k++) {
                    result[col][row] += other[col][k] * m[k][row];
                }
            }
        }

        return result;
    }

    // Compound scalar assignment
    constexpr Mat4T& operator+=(const float scalar) {
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                m[col][row] += scalar;
            }
        }

        return *this;
    }
    constexpr Mat4T& operator-=(const float scalar) {
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                m[col][row] -= scalar;
            }
        }

        return *this;
    }
    constexpr Mat4T& operator*=(const float scalar) {
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                m[col][row] *= scalar;
            }
        }

        return *this;
    }
    constexpr Mat4T& operator/=(const float scalar) {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Mat4 by zero");
            return *this;
        }

        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                m[col][row] /= scalar;
            }
        }

        return *this;
    }

    // Arithmetic scalar operators
    constexpr Mat4T operator+(const float scalar) const {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = m[col][row] + scalar;
            }
        }

        return result;
    }
    constexpr Mat4T operator-(const float scalar) const {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = m[col][row] - scalar;
            }
        }

        return result;
    }
    constexpr Mat4T operator*(const float scalar) const {
        Mat4T mat = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                mat[col][row] = m[col][row] * scalar;
            }
        }

        return mat;
    }
    constexpr Mat4T operator/(const float scalar) const {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Mat4 by zero");
            return *this;
        }

        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = m[col][row] / scalar;
            }
        }

        return result;
    }

    // Miscellaneous operators
    friend Vector4 operator*(const Mat4T& mat, const Vector4& vector) {
        Vector4 result = Vector4::zero;
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) {
                result[row] += vector[col] * mat[col][row];
            }
        }

        return result;
    }
    friend Mat4T operator*(const float scalar, const Mat4T& mat) {
        return mat * scalar;
    }
    constexpr Mat4T operator-() const {
        return *this * -1.0f;
    }
    constexpr float* operator[](const size_t column) {
        if (column >= 4 || column < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat4");
            return m[0];
        }

        return m[column];
    }
    constexpr const float* operator[](const size_t column) const {
        if (column >= 4 || column < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat4");
            return m[0];
        }

        return m[column];
    }
    constexpr bool operator==(const Mat4T& other) const {
        Mat4T diff = abs(*this - other);
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                if (diff[col][row] > VELOCITY_MATH_EPSILON)
                    return false;
            }
        }

        return true;
    }
    constexpr bool operator!=(const Mat4T& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& os, const Mat4T& mat) {
        for (int row = 0; row < 4; row++) {
            os << '[';
            for (int col = 0; col < 4; col++) {
                os << (std::abs(mat[col][row]) > VELOCITY_MATH_EPSILON ? mat[col][row] : 0.0f);

                if (col != 3) {
                    os << ", ";
                }
            }
            os << "]\n";
        }

        return os;
    }

    // Member methods
    [[nodiscard]] constexpr Vector4 column(const size_t index) const {
        if (index >= 4 || index < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat4");
            return {
                m[0][0],
                m[0][1],
                m[0][2],
                m[0][3]
            };
        }

        return {
            m[index][0],
            m[index][1],
            m[index][2],
            m[index][3]
        };
    }
    [[nodiscard]] constexpr Vector4 row(const size_t index) const {
        if (index >= 4 || index < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat4");
            return {
                m[0][0],
                m[0][1],
                m[0][2],
                m[0][3]
            };
        }

        return {
            m[0][index],
            m[1][index],
            m[2][index],
            m[3][index]
        };
    }
    [[nodiscard]] constexpr float determinant() const {
        return m[0][0] * determinant3x3(m[1][1], m[1][2], m[1][3], m[2][1], m[2][2], m[2][3], m[3][1], m[3][2], m[3][3]) -
               m[1][0] * determinant3x3(m[0][1], m[0][2], m[0][3], m[2][1], m[2][2], m[2][3], m[3][1], m[3][2], m[3][3]) +
               m[2][0] * determinant3x3(m[0][1], m[0][2], m[0][3], m[1][1], m[1][2], m[1][3], m[3][1], m[3][2], m[3][3]) -
               m[3][0] * determinant3x3(m[0][1], m[0][2], m[0][3], m[1][1], m[1][2], m[1][3], m[2][1], m[2][2], m[2][3]);
    }
    constexpr Mat4T& transpose() {
        std::swap(m[0][1], m[1][0]);
        std::swap(m[0][2], m[2][0]);
        std::swap(m[0][3], m[3][0]);
        std::swap(m[1][2], m[2][1]);
        std::swap(m[1][3], m[3][1]);
        std::swap(m[2][3], m[3][2]);
        return *this;
    }
    [[nodiscard]] constexpr Mat4T transposed() const {
        return {
            m[0][0],
            m[1][0],
            m[2][0],
            m[3][0],

            m[0][1],
            m[1][1],
            m[2][1],
            m[3][1],

            m[0][2],
            m[1][2],
            m[2][2],
            m[3][2],

            m[0][3],
            m[1][3],
            m[2][3],
            m[3][3],
        };
    }
    constexpr Mat4T& invert() {
        *this = inverse();
        return *this;
    }
    [[nodiscard]] constexpr Mat4T inverse() const {
        const float det = determinant();
        if (std::abs(det) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to get inverse of a matrix where the determinant is zero");
            return *this;
        }

        const float invDet = 1 / det;
        Mat4T result{
            determinant3x3(m[1][1], m[1][2], m[1][3], m[2][1], m[2][2], m[2][3], m[3][1], m[3][2], m[3][3]) * invDet,
            -determinant3x3(m[1][0], m[1][2], m[1][3], m[2][0], m[2][2], m[2][3], m[3][0], m[3][2], m[3][3]) * invDet,
            determinant3x3(m[1][0], m[1][1], m[1][3], m[2][0], m[2][1], m[2][3], m[3][0], m[3][1], m[3][3]) * invDet,
            -determinant3x3(m[1][0], m[1][1], m[1][2], m[2][0], m[2][1], m[2][2], m[3][0], m[3][1], m[3][2]) * invDet,

            -determinant3x3(m[0][1], m[0][2], m[0][3], m[2][1], m[2][2], m[2][3], m[3][1], m[3][2], m[3][3]) * invDet,
            determinant3x3(m[0][0], m[0][2], m[0][3], m[2][0], m[2][2], m[2][3], m[3][0], m[3][2], m[3][3]) * invDet,
            -determinant3x3(m[0][0], m[0][1], m[0][3], m[2][0], m[2][1], m[2][3], m[3][0], m[3][1], m[3][3]) * invDet,
            determinant3x3(m[0][0], m[0][1], m[0][2], m[2][0], m[2][1], m[2][2], m[3][0], m[3][1], m[3][2]) * invDet,

            determinant3x3(m[0][1], m[0][2], m[0][3], m[1][1], m[1][2], m[1][3], m[3][1], m[3][2], m[3][3]) * invDet,
            -determinant3x3(m[0][0], m[0][2], m[0][3], m[1][0], m[1][2], m[1][3], m[3][0], m[3][2], m[3][3]) * invDet,
            determinant3x3(m[0][0], m[0][1], m[0][3], m[1][0], m[1][1], m[1][3], m[3][0], m[3][1], m[3][3]) * invDet,
            -determinant3x3(m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], m[3][0], m[3][1], m[3][2]) * invDet,

            -determinant3x3(m[0][1], m[0][2], m[0][3], m[1][1], m[1][2], m[1][3], m[2][1], m[2][2], m[2][3]) * invDet,
            determinant3x3(m[0][0], m[0][2], m[0][3], m[1][0], m[1][2], m[1][3], m[2][0], m[2][2], m[2][3]) * invDet,
            -determinant3x3(m[0][0], m[0][1], m[0][3], m[1][0], m[1][1], m[1][3], m[2][0], m[2][1], m[2][3]) * invDet,
            determinant3x3(m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], m[2][0], m[2][1], m[2][2]) * invDet
        };

        std::swap(result[0][1], result[1][0]);
        std::swap(result[0][2], result[2][0]);
        std::swap(result[0][3], result[3][0]);
        std::swap(result[1][2], result[2][1]);
        std::swap(result[1][3], result[3][1]);
        std::swap(result[2][3], result[3][2]);

        return result;
    }

    // Static methods
    static constexpr Mat4T abs(const Mat4T& mat) {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = std::abs(mat[col][row]);
            }
        }

        return result;
    }
    static constexpr Mat4T clamp(const Mat4T& mat, const Mat4T& min, const Mat4T& max) {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = std::clamp(mat[col][row], min[col][row], max[col][row]);
            }
        }

        return result;
    }
    static constexpr Mat4T min(const Mat4T& a, const Mat4T& b) {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = std::min(a[col][row], b[col][row]);
            }
        }

        return result;
    }
    static constexpr Mat4T max(const Mat4T& a, const Mat4T& b) {
        Mat4T result = zero;
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                result[col][row] = std::max(a[col][row], b[col][row]);
            }
        }

        return result;
    }

    static constexpr Mat4T scale(const float x, const float y, const float z) {
        Mat4T m = identity;
        m[0][0] = x;
        m[1][1] = y;
        m[2][2] = z;

        return m;
    }
    static constexpr Mat4T scale(const Vector3& scale) {
        Mat4T m = identity;
        m[0][0] = scale.x;
        m[1][1] = scale.y;
        m[2][2] = scale.z;

        return m;
    }
    static constexpr Mat4T translate(const float x, const float y, const float z) {
        Mat4T m = identity;
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;

        return m;
    }
    static constexpr Mat4T translate(const Vector3& position) {
        Mat4T m = identity;
        m[3][0] = position.x;
        m[3][1] = position.y;
        m[3][2] = position.z;

        return m;
    }
    static constexpr Mat4T rotate(const Quaternion& rotation) {
        const Vector3 right = rotation * Vector3::right;
        const Vector3 up = rotation * Vector3::up;
        const Vector3 forward = rotation * Vector3::forward;

        return {
            Vector4(right, 0.0f),
            Vector4(up, 0.0f),
            Vector4(-forward, 0.0f),
            Vector4(0.0f, 0.0f, 0.0f, 1.0f)
        };
    }

    // Right-handed -z forward perspective
    // FOV must be below 180° and above 0°
    static constexpr Mat4T perspective(const float FOV, const float aspectRatio, const float zNear, const float zFar) {
        if (std::abs(aspectRatio) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to make projection matrix with zero aspect ratio");
            return identity;
        }

        if (std::abs(zNear) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to make projection matrix with zero near clipping plane");
            return identity;
        }

        Mat4T m = zero;
        const float t = zNear * std::tan(FOV / 2);
        const float r = aspectRatio * t;

        m[0][0] = zNear / r;
        m[1][1] = zNear / t;
        m[2][2] = -(zFar + zNear) / (zFar - zNear);
        m[3][2] = -2 * zNear * zFar / (zFar - zNear);
        m[2][3] = -1;

        return m;
    }
    // Right-handed -z forward infinite far perspective
    // FOV must be below 180° and above 0°
    static constexpr Mat4T perspective(const float FOV, const float aspectRatio, const float zNear) {
        if (std::abs(aspectRatio) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to make projection matrix with zero aspect ratio");
            return identity;
        }

        if (std::abs(zNear) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to make projection matrix with zero near clipping plane");
            return identity;
        }

        Mat4T m = zero;
        const float t = zNear * std::tan(FOV / 2);
        const float r = aspectRatio * t;

        m[0][0] = zNear / r;
        m[1][1] = zNear / t;
        m[2][2] = -1;
        m[3][2] = -2 * zNear;
        m[2][3] = -1;

        return m;
    }
    // Right-handed -z forward
    static constexpr Mat4T orthographic(const float left, const float right, const float bottom, const float top, const float zNear, const float zFar) {
        if (std::abs(right - left) < VELOCITY_MATH_EPSILON || std::abs(top - bottom) < VELOCITY_MATH_EPSILON || std::abs(zFar - zNear) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to make orthographic projection matrix with zero denominator");
            return identity;
        }

        Mat4T m = zero;

        m[0][0] = 2 / (right - left);
        m[1][1] = 2 / (top - bottom);
        m[2][2] = -2 / (zFar - zNear);
        m[3][0] = -(right + left) / (right - left);
        m[3][1] = -(top + bottom) / (top - bottom);
        m[3][2] = -(zFar + zNear) / (zFar - zNear);
        m[3][3] = 1;

        return m;
    }
    // Right-handed -z forward
    static constexpr Mat4T lookAt(const Vector3& eye, const Vector3& target, const Vector3& worldUp) {
        if (Vector3::distanceSquared(eye, target) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("The distance between eye and target has to be larger than zero");
            return identity;
        }

        if (worldUp.lengthSquared() < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("WorldUp has to have a larger length than zero");
            return identity;
        }

        const Vector3 forward = (target - eye).normalize();
        const Vector3 right = Vector3::cross(forward, worldUp).normalize();
        const Vector3 up = Vector3::cross(right, forward);

        return {
            Vector4(right.x, up.x, -forward.x, 0),
            Vector4(right.y, up.y, -forward.y, 0),
            Vector4(right.z, up.z, -forward.z, 0),
            Vector4(Vector3::dot(right, -eye), Vector3::dot(up, -eye), Vector3::dot(forward, eye), 1)
        };
    }

  private:
    // Private utility methods
    static constexpr float determinant3x3(const float c0r0, const float c0r1, const float c0r2, const float c1r0, const float c1r1, const float c1r2, const float c2r0, const float c2r1, const float c2r2) {
        return c0r0 * (c1r1 * c2r2 - c2r1 * c1r2) -
               c1r0 * (c0r1 * c2r2 - c2r1 * c0r2) +
               c2r0 * (c0r1 * c1r2 - c1r1 * c0r2);
    }
};

using Mat4 = Mat4T<float>;
using Mat4d = Mat4T<double>;
using Mat4i = Mat4T<int>;
using Mat4u = Mat4T<unsigned int>;

template <typename T>
constexpr Mat4T<T> Mat4T<T>::zero = Mat4T(0.0f);
template <typename T>
constexpr Mat4T<T> Mat4T<T>::identity = Mat4T(1.0f);
}
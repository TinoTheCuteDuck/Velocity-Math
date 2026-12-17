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
#include <utility>

namespace Velocity::Math {
template <typename T>
struct Mat2T {
  private:
    T m[2][2]; // Column major [column][row]

  public:
    // Constructors
    constexpr Mat2T() : m({1, 0}, {0, 1}) {}
    constexpr Mat2T(const T scale) : m({scale, 0}, {0, scale}) {}
    constexpr Mat2T(const T values[4]) : m() {
        for (size_t col = 0; col < 2; col++) {
            for (size_t row = 0; row < 2; row++) {
                m[col][row] = values[col * 2 + row];
            }
        }
    }
    constexpr Mat2T(const Vector2& column0, const Vector2& column1) : m({column0.x, column0.y}, {column1.x, column1.y}) {}
    constexpr Mat2T(const T c0r0, const T c0r1, const T c1r0, const T c1r1) : m({c0r0, c0r1}, {c1r0, c1r1}) {}

    // Static constants
    static const Mat2T zero;
    static const Mat2T identity;

    // Compound matrix assignment
    constexpr Mat2T& operator+=(const Mat2T& other) {
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                m[col][row] += other[col][row];
            }
        }

        return *this;
    }
    constexpr Mat2T& operator-=(const Mat2T& other) {
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                m[col][row] -= other[col][row];
            }
        }

        return *this;
    }
    constexpr Mat2T& operator*=(const Mat2T& other) {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                for (int k = 0; k < 2; k++) {
                    result[col][row] += other[col][k] * m[k][row];
                }
            }
        }

        *this = result;
        return *this;
    }

    // Arithmetic matrix operators
    constexpr Mat2T operator+(const Mat2T& other) const {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = m[col][row] + other[col][row];
            }
        }

        return result;
    }
    constexpr Mat2T operator-(const Mat2T& other) const {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = m[col][row] - other[col][row];
            }
        }

        return result;
    }
    constexpr Mat2T operator*(const Mat2T& other) const {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                for (int k = 0; k < 2; k++) {
                    result[col][row] += other[col][k] * m[k][row];
                }
            }
        }

        return result;
    }

    // Compound scalar assignment
    constexpr Mat2T& operator+=(const float scalar) {
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                m[col][row] += scalar;
            }
        }

        return *this;
    }
    constexpr Mat2T& operator-=(const float scalar) {
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                m[col][row] -= scalar;
            }
        }

        return *this;
    }
    constexpr Mat2T& operator*=(const float scalar) {
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                m[col][row] *= scalar;
            }
        }

        return *this;
    }
    constexpr Mat2T& operator/=(const float scalar) {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Mat2 by zero");
            return *this;
        }

        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                m[col][row] /= scalar;
            }
        }

        return *this;
    }

    // Arithmetic scalar operators
    constexpr Mat2T operator+(const float scalar) const {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = m[col][row] + scalar;
            }
        }

        return result;
    }
    constexpr Mat2T operator-(const float scalar) const {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = m[col][row] - scalar;
            }
        }

        return result;
    }
    constexpr Mat2T operator*(const float scalar) const {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = m[col][row] * scalar;
            }
        }

        return result;
    }
    constexpr Mat2T operator/(const float scalar) const {
        if (std::abs(scalar) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to divide Mat2 by zero");
            return *this;
        }

        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = m[col][row] / scalar;
            }
        }

        return result;
    }

    // Miscellaneous operators
    friend Vector2 operator*(const Mat2T& mat, const Vector2& vector) {
        Vector2 result = Vector2::zero;
        for (int row = 0; row < 2; row++) {
            for (int col = 0; col < 2; col++) {
                result[row] += vector[col] * mat[col][row];
            }
        }

        return result;
    }
    friend Mat2T operator*(const float scalar, const Mat2T& mat) {
        return mat * scalar;
    }
    constexpr Mat2T operator-() const {
        return *this * -1.0f;
    }
    constexpr float* operator[](const size_t column) {
        if (column >= 2 || column < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat2");
            return m[0];
        }

        return m[column];
    }
    constexpr const float* operator[](const size_t column) const {
        if (column >= 2 || column < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat2");
            return m[0];
        }

        return m[column];
    }
    constexpr bool operator==(const Mat2T& other) const {
        Mat2T diff = abs(*this - other);
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                if (diff[col][row] > VELOCITY_MATH_EPSILON)
                    return false;
            }
        }

        return true;
    }
    constexpr bool operator!=(const Mat2T& other) const {
        return !(*this == other);
    }
    friend std::ostream& operator<<(std::ostream& os, const Mat2T& mat) {
        for (int row = 0; row < 2; row++) {
            os << '[';
            for (int col = 0; col < 2; col++) {
                os << (std::abs(mat[col][row]) > VELOCITY_MATH_EPSILON ? mat[col][row] : 0.0f);

                if (col != 1) {
                    os << ", ";
                }
            }
            os << "]\n";
        }

        return os;
    }

    // Member methods
    [[nodiscard]] constexpr Vector2 column(const size_t index) const {
        if (index >= 2 || index < 0) {
            VELOCITY_MATH_ERROR("Tried to access column index out of bounds on Mat2");
            return {
                m[0][0],
                m[0][1]
            };
        }

        return {
            m[index][0],
            m[index][1]
        };
    }
    [[nodiscard]] constexpr Vector2 row(const size_t index) const {
        if (index >= 2 || index < 0) {
            VELOCITY_MATH_ERROR("Tried to access row index out of bounds on Mat2");
            return {
                m[0][0],
                m[0][1]
            };
        }

        return {
            m[0][index],
            m[1][index]
        };
    }
    [[nodiscard]] constexpr float determinant() const {
        return m[0][0] * m[1][1] - m[1][0] * m[0][1];
    }
    constexpr Mat2T& transpose() {
        std::swap(m[0][1], m[1][0]);
        return *this;
    }
    [[nodiscard]] constexpr Mat2T transposed() const {
        return {
            m[0][0],
            m[1][0],
            m[0][1],
            m[1][1]
        };
    }
    constexpr Mat2T& invert() {
        *this = inverse();
        return *this;
    }
    [[nodiscard]] constexpr Mat2T inverse() const {
        const float det = determinant();
        if (std::abs(det) < VELOCITY_MATH_EPSILON) {
            VELOCITY_MATH_ERROR("Tried to get inverse of a matrix where the determinant is zero");
            return *this;
        }

        const float invDet = 1 / det;

        return {
            m[1][1] * invDet,
            -m[0][1] * invDet,
            -m[1][0] * invDet,
            m[0][0] * invDet
        };
    }

    // Static methods
    static constexpr Mat2T abs(const Mat2T& mat) {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = std::abs(mat[col][row]);
            }
        }

        return result;
    }
    static constexpr Mat2T clamp(const Mat2T& mat, const Mat2T& min, const Mat2T& max) {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = std::clamp(mat[col][row], min[col][row], max[col][row]);
            }
        }

        return result;
    }
    static constexpr Mat2T min(const Mat2T& a, const Mat2T& b) {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = std::min(a[col][row], b[col][row]);
            }
        }

        return result;
    }
    static constexpr Mat2T max(const Mat2T& a, const Mat2T& b) {
        Mat2T result = zero;
        for (int col = 0; col < 2; col++) {
            for (int row = 0; row < 2; row++) {
                result[col][row] = std::max(a[col][row], b[col][row]);
            }
        }

        return result;
    }
};

using Mat2 = Mat2T<float>;
using Mat2d = Mat2T<double>;
using Mat2i = Mat2T<int>;
using Mat2u = Mat2T<unsigned int>;

template <typename T>
constexpr Mat2T<T> Mat2T<T>::zero = Mat2T(0.0f);
template <typename T>
constexpr Mat2T<T> Mat2T<T>::identity = Mat2T(1.0f);
} // namespace Velocity::Math
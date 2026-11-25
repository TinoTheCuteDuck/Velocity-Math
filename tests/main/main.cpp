#include "math/matrices/mat2.hpp"
#include "math/matrices/mat3.hpp"
#include "math/matrices/mat4.hpp"

#include "math/vectors/vector2.hpp"
#include "math/vectors/vector3.hpp"
#include "math/vectors/vector4.hpp"

#include "math/quaternion.hpp"
#include "math/angles.hpp"

#include <iostream>

using namespace Velocity::Math;

int main() {
    Quaternion a = Quaternion::identity;
    Quaternion b = Quaternion::fromAxis(Vector3(0, 1, 0), 90 * Angles::degreesToRadians);
    float t = 0.0f;

    while (t <= 1.0f) {
        Quaternion lerped = Quaternion::slerp(a, b, t);
        Vector4 axis = lerped.toAxis();
        std::cout << Vector4(axis.xyz(), axis.w * Angles::radiansToDegrees) << std::endl;
        t += 0.01f;
    }
    return 0;
}
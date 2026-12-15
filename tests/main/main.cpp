#include "math/matrices/mat2.hpp"
#include "math/matrices/mat3.hpp"
#include "math/matrices/mat4.hpp"

#include "math/vectors/vector2.hpp"
#include "math/vectors/vector3.hpp"
#include "math/vectors/vector4.hpp"

#include "math/angles.hpp"
#include "math/quaternion.hpp"

#include <iostream>

using namespace Velocity::Math;

int main() {
    Quaternion quaternion = Quaternion(0.424264f, -0.565685f, 0.141421f, 0.692820f);
    Mat4 r = Mat4::rotate(quaternion);
    Mat3 rotation = Mat3(r[0][0], r[0][1], r[0][2], r[1][0], r[1][1], r[1][2], r[2][0], r[2][1], r[2][2]);
    Quaternion fromMatrix = Quaternion::fromMatrix(rotation);

    std::cout << fromMatrix << std::endl;
    std::cout << (fromMatrix == quaternion) << std::endl;
    return 0;
}
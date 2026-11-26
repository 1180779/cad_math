/*
 * Created by Radosław Głasek on 25.11.2026
 * radoslaw.glasek@theworldlooksback.dev
 */

#ifndef CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_TYPES_HXX
#define CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_TYPES_HXX

#include "Vec2.hxx"
#include "Vec3.hxx"
#include "Vec4.hxx"

#include "Mat2.hxx"
#include "Mat3.hxx"
#include "Mat4.hxx"

#include "Quaternion.hxx"

#include "Ray4.hxx"

namespace cadm::types {

using Ray4f = Ray4<float>;
using Ray4 = Ray4<double>;

using Vec2 = Vec<double, 2>;
using Vec2f = Vec<float, 2>;
using Vec2i = Vec<int, 2>;

using Vec3 = Vec<double, 3>;
using Vec3f = Vec<float, 3>;

using Vec4 = Vec<double, 4>;
using Vec4f = Vec<float, 4>;

using Mat3 = Mat<double, 3, 3>;
using Mat3f = Mat<float, 3, 3>;

using Mat4 = Mat<double, 4, 4>;
using Mat4f = Mat<float, 4, 4>;

using Quat = Quaternion<double>;
using Quatf = Quaternion<float>;

} // namespace cadm::types

#endif // CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_TYPES_HXX

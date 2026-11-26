/*
 * Created by Radosław Głasek on 21.10.2026
 * radoslaw.glasek@theworldlooksback.dev
 */

#ifndef CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_HELPERS_HXX
#define CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_HELPERS_HXX

#include <optional>

#include "Mat3.hxx"
#include "Mat4.hxx"
#include "Ray4.hxx"
#include "Vec2.hxx"
#include "Vec3.hxx"
#include "Vec4.hxx"

namespace cadm {

/// @brief Projects a 3D world position to 2D screen coordinates.
/// Assumes OpenGL NDC convention: x and y in [-1, 1], z in [-1, 1].
/// Returns std::nullopt if the point is behind the camera (w <= 0).
/// Top left is the (0, 0) point
template <std::integral T, typename Y>
std::optional<Vec<T, 2>> projectToScreenGl(
    const Vec<Y, 3>& worldPos,
    const Mat<Y, 4, 4>& view,
    const Mat<Y, 4, 4>& projection,
    const T width,
    const T height
) {
    const auto clip = projection * view * Vec<Y, 4>(worldPos, Y{1});
    if (clip.w <= 0.0f) {
        return std::nullopt;
    }
    const Y ndcX = clip.x / clip.w;
    const Y ndcY = clip.y / clip.w;
    return Vec<T, 2>(
        static_cast<T>((ndcX + Y{1.0}) / Y{2.0} * static_cast<Y>(width)),
        static_cast<T>((Y{1.0} - ndcY) / Y{2.0} * static_cast<Y>(height))
    );
}

/// @brief Unprojects a 2D screen point at a specific NDC depth to a World Space position.
/// ndcZ: the clip-space Z to unproject at (e.g. pivot depth from VP * pivotPos).
/// Top left is the (0, 0) point
template <std::integral T, typename Y>
inline Vec<Y, 3> unprojectPoint(
    const Vec<T, 2> point,
    const Y ndcZ,
    const Mat<Y, 4, 4>& invVp,
    const int width,
    const int height
) {
    const Y halfWidth = static_cast<Y>(width / Y{2.0});
    const Y halfHeight = static_cast<Y>(height / Y{2.0});

    const Y ndcX = (static_cast<Y>(point.x) - halfWidth) / halfWidth;
    const Y ndcY = (halfHeight - static_cast<Y>(point.y)) / halfHeight;

    Vec<Y, 4> world = invVp * Vec<Y, 4>(ndcX, ndcY, ndcZ, Y{1});
    world /= world.w;
    return {world.x, world.y, world.z};
}

// @brief Unprojects a 2D screen point with a given NDC depth z to World Space ray.
// z should be the lower value (-1 for OpenGL or 1 for DirectX/Vulkan) depending on the projection matrix.
// Top left is the (0, 0) point
template <std::integral T, typename Y>
inline Ray4<Y> unprojectRay(
    const Vec<T, 2> point,
    const Y zNear,
    const Mat<Y, 4, 4>& invWorldPV,
    const T width,
    const T height
) {
    const Y halfWidth = static_cast<Y>(width / Y{2.0});
    const Y halfHeight = static_cast<Y>(height / Y{2.0});

    const Vec<Y, 2> ndcPoint(
        (static_cast<Y>(point.x) - halfWidth) / halfWidth,
        (halfHeight - static_cast<Y>(point.y)) / halfHeight
    );

    Vec<Y, 4> unprojectedNearPoint(ndcPoint.x, ndcPoint.y, zNear, Y{1.0});
    unprojectedNearPoint = invWorldPV * unprojectedNearPoint;
    unprojectedNearPoint /= unprojectedNearPoint.w;

    Vec<Y, 4> unprojectedFarPoint(ndcPoint.x, ndcPoint.y, Y{1.0}, Y{1.0});
    unprojectedFarPoint = invWorldPV * unprojectedFarPoint;
    unprojectedFarPoint /= unprojectedFarPoint.w;

    Vec<Y, 4> rayDir = (unprojectedFarPoint - unprojectedNearPoint).normalized();
    return {unprojectedNearPoint, rayDir};
}

// extracts ZYX Euler angles (rx, ry, rz) from rotation matrix M = Rz * Ry * Rx

template <typename T>
Vec<T, 3> eulerZYXFromRotMat(const Mat<T, 3, 3>& m) {
    // https://en.wikipedia.org/wiki/Euler_angles
    const auto m20 = m.row(2)[0];
    const auto m00 = m.row(0)[0];
    const auto m10 = m.row(1)[0];
    const auto m21 = m.row(2)[1];
    const auto m22 = m.row(2)[2];

    const auto alpha = std::atan2(m10, m00);
    const auto beta = std::asin(-m20);
    const auto gamma = std::atan2(m21, m22);

    return {gamma, beta, alpha};
}

/// @brief Intersects a ray (origin + t*dir) with the infinite plane
/// dot(normal, p) = offset.
/// @returns the parameter t at the intersection point, or nullopt when the
/// ray is parallel to the plane. The hit position is: origin + dir * t
/// @pre @p dir and @p normal are unit length
template <typename T>
inline std::optional<T> intersectRayPlane(
    const Vec<T, 3>& origin,
    const Vec<T, 3>& dir,
    const Vec<T, 3>& normal,
    const T offset,
    const T parallelThreshold = precision::epsT<T>
) {
    const auto denom = normal.dot(dir);
    if (std::abs(denom) < parallelThreshold) {
        return std::nullopt;
    }
    return (offset - normal.dot(origin)) / denom;
}

/// @brief Intersects a ray (origin + t*dir) with the infinite plane with
/// normal @p normal and with point @p planePoint on it.
/// @returns the parameter t at the intersection point, or nullopt when the
/// ray is parallel to the plane. The hit position is: origin + dir * t
/// @pre @p dir and @p normal are unit length
template <typename T>
inline std::optional<T> intersectRayPlane(
    const Vec<T, 3>& origin,
    const Vec<T, 3>& dir,
    const Vec<T, 3>& normal,
    const Vec<T, 3>& planePoint,
    const T parallelThreshold = precision::epsT<T>
) {
    const auto denom = normal.dot(dir);
    if (std::abs(denom) < parallelThreshold) {
        return std::nullopt;
    }
    return (planePoint - origin).dot(normal) / denom;
}
}

#endif // CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_HELPERS_HXX

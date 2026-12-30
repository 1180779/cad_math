/*
 * Created by Radosław Głasek on 21.10.2026
 * radoslaw.glasek@theworldlooksback.dev
 */

#ifndef CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_VEC_BASE_HXX
#define CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_VEC_BASE_HXX

#include <cassert>
#include <cmath>
#include <type_traits>

#include "Precision.hxx"

namespace cadm {
template <typename T, std::size_t N>
struct Vec;

template <typename T, std::size_t N, typename Derived>
struct VecBase {
    using Vt = T;

    constexpr T& operator[](std::size_t i) noexcept {
        return static_cast<Derived*>(this)->data[i];
    }

    constexpr const T& operator[](std::size_t i) const noexcept {
        return static_cast<const Derived*>(this)->data[i];
    }

    T& at(std::size_t i) {
        assert(i < N);
        return (*this)[i];
    }

    friend constexpr Derived operator-(const Derived& v) noexcept {
        Derived res = static_cast<const Derived&>(v);
        for (int i = 0; i < N; ++i) {
            res[i] = -res[i];
        }
        return res;
    }

    // ===== vector-vector operators =====

    template <typename U>
    explicit constexpr operator Vec<U, N>() const {
        Vec<U, N> result{};

        for (std::size_t i = 0; i < N; ++i) {
            result[i] = static_cast<U>((*this)[i]);
        }
        return result;
    }


    static constexpr Derived elementWiseMin(const Derived& lhs, const Derived& rhs) noexcept {
        Derived result{};
        for (int i = 0; i < N; ++i) {
            result[i] = std::min(lhs[i], rhs[i]);
        }
        return result;
    }

    constexpr Derived elementWiseMin(const Derived& other) const noexcept {
        return elementWiseMin(static_cast<const Derived&>(*this), other);
    }

    static constexpr Derived elementWiseMax(const Derived& lhs, const Derived& rhs) noexcept {
        Derived result{};
        for (int i = 0; i < N; ++i) {
            result[i] = std::max(lhs[i], rhs[i]);
        }
        return result;
    }

    constexpr Derived elementWiseMax(const Derived& other) const noexcept {
        return elementWiseMax(static_cast<const Derived&>(*this), other);
    }

    friend constexpr bool operator==(const Derived& lhs, const Derived& rhs) noexcept {
        for (int i = 0; i < N; ++i) {
            if constexpr (std::is_floating_point_v<T>) {
                if (std::abs(lhs[i] - rhs[i]) > precision::epsT<T>) {
                    return false;
                }
            } else {
                if (lhs[i] != rhs[i]) {
                    return false;
                }
            }
        }
        return true;
    }

    friend constexpr bool operator!=(const Derived& lhs, const Derived& rhs) noexcept {
        return !(lhs == rhs);
    }

    constexpr Derived& operator+=(const Derived& rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] += rhs.data[i];
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator+(Derived lhs, const Derived& rhs) {
        lhs += rhs;
        return lhs;
    }

    constexpr Derived& operator-=(const Derived& rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] -= rhs.data[i];
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator-(Derived lhs, const Derived& rhs) {
        lhs -= rhs;
        return lhs;
    }

    constexpr Derived& operator*=(const Derived& rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] *= rhs.data[i];
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator*(Derived lhs, const Derived& rhs) {
        lhs *= rhs;
        return lhs;
    }

    constexpr Derived& operator/=(const Derived& rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] /= rhs.data[i];
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator/(T lhs, const Derived& rhs) {
        Derived res{};
        for (int i = 0; i < N; ++i) {
            res[i] = lhs / rhs[i];
        }
        return res;
    }

    friend constexpr Derived operator/(Derived lhs, const Derived& rhs) {
        lhs /= rhs;
        return lhs;
    }

    // ===== vector-scalar operators =====

    constexpr Derived& operator+=(const T rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] += rhs;
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator+(Derived lhs, const T s) {
        lhs += s;
        return lhs;
    }

    friend constexpr Derived operator+(const T lhs, Derived rhs) {
        return lhs + rhs;
    }

    constexpr Derived& operator-=(const T rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] -= rhs;
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator-(Derived lhs, const T s) {
        lhs -= s;
        return lhs;
    }

    constexpr Derived& operator*=(const T rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] *= rhs;
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator*(Derived lhs, const T s) {
        lhs *= s;
        return lhs;
    }

    friend constexpr Derived operator*(const T lhs, const Derived rhs) {
        return rhs * lhs;
    }

    constexpr Derived& operator/=(const T rhs) {
        for (int i = 0; i < N; ++i) {
            (*this)[i] /= rhs;
        }
        return static_cast<Derived&>(*this);
    }

    friend constexpr Derived operator/(Derived lhs, const T s) {
        lhs /= s;
        return lhs;
    }

    // ===== common methods =====

    /// @brief Linear interpolation
    [[nodiscard]] static Derived lerp(const Derived& a, const Derived& b, const T t) noexcept {
        return static_cast<Derived>(a + (b - a) * t);
    }

    /// @brief Linear interpolation
    [[nodiscard]] Derived lerp(const Derived& other, const T t) const noexcept {
        return VecBase::lerp(static_cast<const Derived&>(*this), other, t);
    }

    /// @brief Normalizes in-place
    ///
    /// @pre Length must not be zero or near-zero
    void normalize() noexcept {
        const auto lengthSq = lengthSquared();
        assert(lengthSq > precision::epsSqT<T> && "normalize() called on a zero or near-zero vector");
        if (std::abs(lengthSq - static_cast<T>(1)) < precision::epsT<T>) {
            return;
        }

        *this /= std::sqrt(lengthSq);
    }

    /// @brief Returns a normalized copy.
    ///
    /// @pre Length must not be zero or near-zero
    [[nodiscard]] Derived normalized() const noexcept {
        Derived res = static_cast<const Derived&>(*this);
        res.normalize();
        return res;
    }

    /// @brief Returns a normalized copy, or `fallback` if the vector length is <= eps
    [[nodiscard]] Derived safeNormalized(const Derived& fallback) const noexcept {
        const auto lengthSq = lengthSquared();
        if (lengthSq < precision::epsSqT<T>) {
            return fallback;
        }
        return static_cast<const Derived&>(*this) / std::sqrt(lengthSq);
    }

    constexpr T length() const noexcept {
        T res = lengthSquared();
        return std::sqrt(res);
    }

    constexpr T lengthSquared() const noexcept {
        T res{};
        for (int i = 0; i < N; ++i) {
            res += (*this)[i] * (*this)[i];
        }
        return res;
    }

    /// @brief Sum of absolute component values
    constexpr T absSum() const noexcept {
        T res{};
        for (int i = 0; i < N; ++i) {
            res += std::abs((*this)[i]);
        }
        return res;
    }

    constexpr T dot(const Derived& other) const noexcept {
        T res = 0;
        for (int i = 0; i < N; ++i) {
            res += other.data[i] * (*this)[i];
        }
        return res;
    }
};
}

#endif // CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_VEC_BASE_HXX

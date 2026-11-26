/*
 * Created by Radosław Głasek on 21.10.2026
 * radoslaw.glasek@theworldlooksback.dev
 */

#ifndef CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_COMMON_HXX
#define CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_COMMON_HXX

#include <type_traits>

namespace cadm::precision {

namespace impl {

constexpr float feps = 1e-6f;
constexpr float feps10 = feps * 10;
constexpr double deps = 1e-12;
constexpr double deps10 = deps * 10;

}

/// @brief Templated squared precision
template <typename T>
    requires (std::is_same_v<T, float> || std::is_same_v<T, double>)
extern const T epsSqT;

template <>
inline constexpr float epsSqT<float> = impl::feps * impl::feps;

template <>
inline constexpr float epsSqT<double> = impl::deps * impl::deps;

/// @brief Templated precision
template <typename T>
    requires (std::is_same_v<T, float> || std::is_same_v<T, double>)
extern const T epsT;

template <>
inline constexpr float epsT<float> = impl::feps;

template <>
inline constexpr double epsT<double> = impl::deps;

/// @brief Templated 10x precision
template <typename T>
    requires (std::is_same_v<T, float> || std::is_same_v<T, double>)
extern const T eps10T;

template <>
inline constexpr float eps10T<float> = impl::feps10;

template <>
inline constexpr double eps10T<double> = impl::deps10;

} // namespace cadm::precision


#endif // CAD_MATH_HEADER_SRC_INCLUDE_CAD_MATH_COMMON_HXX

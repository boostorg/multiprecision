///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2023 - 2025.
//  Distributed under the Boost Software License, Version 1.0.
//  (See accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef BOOST_MP_CPP_DF_QF_DETAIL_CCMATH_ISINF_2023_01_07_HPP
#define BOOST_MP_CPP_DF_QF_DETAIL_CCMATH_ISINF_2023_01_07_HPP

#include <boost/multiprecision/detail/number_base.hpp>
#include <boost/multiprecision/cpp_df_qf/cpp_df_qf_detail_ccmath_limits.hpp>
#include <cmath>
#include <type_traits>

namespace boost { namespace multiprecision { namespace backends { namespace cpp_df_qf_detail { namespace ccmath {

namespace detail {

template <typename FloatingPointType>
constexpr auto isinf_impl(FloatingPointType x) noexcept -> bool
{
   return (   ( x == cpp_df_qf_detail::ccmath::numeric_limits<FloatingPointType>::infinity())
           || (-x == cpp_df_qf_detail::ccmath::numeric_limits<FloatingPointType>::infinity()));
}

// The standard function where it exists: GCC turns the chains of comparisons above into branches on the sign.
template <typename FloatingPointType>
inline auto isinf_run_time(FloatingPointType x) noexcept -> typename std::enable_if<(std::is_same<FloatingPointType, float>::value || std::is_same<FloatingPointType, double>::value || std::is_same<FloatingPointType, long double>::value), bool>::type
{
   return std::isinf(x);
}

template <typename FloatingPointType>
inline auto isinf_run_time(FloatingPointType x) noexcept -> typename std::enable_if<!(std::is_same<FloatingPointType, float>::value || std::is_same<FloatingPointType, double>::value || std::is_same<FloatingPointType, long double>::value), bool>::type
{
   return isinf_impl(x);
}

} // namespace detail

template <typename FloatingPointType>
constexpr auto isinf(FloatingPointType x) noexcept -> bool
{
   #if defined(__GNUC__) && (__GNUC__ >= 9) && !defined(__clang__) && !defined(__INTEL_COMPILER) && !defined(BOOST_MP_NO_CONSTEXPR_DETECTION) && !defined(BOOST_NO_CXX14_CONSTEXPR)
   if (!BOOST_MP_IS_CONST_EVALUATED(x))
   {
      return detail::isinf_run_time(x);
   }
   #endif

   return detail::isinf_impl(x);
}

} } } } } // namespace boost::multiprecision::backends::cpp_df_qf_detail::ccmath

#endif // BOOST_MP_CPP_DF_QF_DETAIL_CCMATH_ISINF_2023_01_07_HPP

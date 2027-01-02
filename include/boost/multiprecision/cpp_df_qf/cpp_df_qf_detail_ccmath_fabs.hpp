///////////////////////////////////////////////////////////////////////////////
//  Copyright Christopher Kormanyos 2023 - 2025.
//  Distributed under the Boost Software License, Version 1.0.
//  (See accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)
//

#ifndef BOOST_MP_CPP_DF_QF_DETAIL_CCMATH_FABS_2023_01_07_HPP
#define BOOST_MP_CPP_DF_QF_DETAIL_CCMATH_FABS_2023_01_07_HPP

#include <boost/multiprecision/detail/number_base.hpp>
#include <boost/multiprecision/cpp_df_qf/cpp_df_qf_detail_ccmath_isnan.hpp>
#include <boost/multiprecision/cpp_df_qf/cpp_df_qf_detail_ccmath_limits.hpp>
#include <cmath>
#include <type_traits>

namespace boost { namespace multiprecision { namespace backends { namespace cpp_df_qf_detail { namespace ccmath {

namespace detail {

template <class Real>
constexpr auto fabs_impl(Real x) noexcept -> Real
{
   return   (cpp_df_qf_detail::ccmath::isnan(x)) ? cpp_df_qf_detail::ccmath::numeric_limits<Real>::quiet_NaN()
          : (x == static_cast<Real>(-0))         ? static_cast<Real>(0)
          : (x >= 0)                             ? x
          : -x;
}

// The standard function where it exists: GCC turns the chains of comparisons above into branches on the sign.
template <typename Real>
inline auto fabs_run_time(Real x) noexcept -> typename std::enable_if<(std::is_same<Real, float>::value || std::is_same<Real, double>::value || std::is_same<Real, long double>::value), Real>::type
{
   return std::fabs(x);
}

template <typename Real>
inline auto fabs_run_time(Real x) noexcept -> typename std::enable_if<!(std::is_same<Real, float>::value || std::is_same<Real, double>::value || std::is_same<Real, long double>::value), Real>::type
{
   return fabs_impl(x);
}

} // namespace detail

template <typename Real>
constexpr auto fabs(Real x) noexcept -> Real
{
   #if defined(__GNUC__) && (__GNUC__ >= 9) && !defined(__clang__) && !defined(__INTEL_COMPILER) && !defined(BOOST_MP_NO_CONSTEXPR_DETECTION) && !defined(BOOST_NO_CXX14_CONSTEXPR)
   if (!BOOST_MP_IS_CONST_EVALUATED(x))
   {
      return detail::fabs_run_time(x);
   }
   #endif

   return detail::fabs_impl(x);
}

} } } } } // namespace boost::multiprecision::backends::cpp_df_qf_detail::ccmath

#endif // BOOST_MP_CPP_DF_QF_DETAIL_CCMATH_FABS_2023_01_07_HPP

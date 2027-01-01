///////////////////////////////////////////////////////////////////////////////
//  Copyright Salvatore Pennacchio 2027.
//  Distributed under the Boost Software License, Version 1.0.
//  (See accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)

// Conversion of cpp_double_fp_backend to a floating-point type with a smaller
// exponent range: rounding at max() and lowest(), and overflow to infinity.

#include <boost/core/lightweight_test.hpp>
#include <boost/multiprecision/cpp_double_fp.hpp>

#include <cmath>
#include <limits>

namespace local
{
   template <typename FloatType, typename OtherType>
   auto test() -> void
   {
      using double_type = boost::multiprecision::number<boost::multiprecision::cpp_double_fp_backend<FloatType>, boost::multiprecision::et_off>;

      using std::ldexp;

      const OtherType max_value { (std::numeric_limits<OtherType>::max)() };
      const OtherType inf_value { std::numeric_limits<OtherType>::infinity() };

      const FloatType half_ulp { ldexp(FloatType { 1 }, std::numeric_limits<OtherType>::max_exponent - std::numeric_limits<OtherType>::digits - 1) };

      const double_type top  { static_cast<FloatType>(max_value) };
      const double_type edge { top + double_type(half_ulp) };
      const double_type one  { 1 };

      for (int sign = 0; sign < 2; ++sign)
      {
         const auto signed_value = [sign](const OtherType& v) { return (sign == 0) ? v : -v; };
         const auto convert = [sign](const double_type& v) { return static_cast<OtherType>((sign == 0) ? v : double_type(-v)); };

         BOOST_TEST_EQ(convert(top), signed_value(max_value));
         BOOST_TEST_EQ(convert(top + one), signed_value(max_value));
         BOOST_TEST_EQ(convert(top + double_type(half_ulp / 2)), signed_value(max_value));
         BOOST_TEST_EQ(convert(edge - one), signed_value(max_value));
         BOOST_TEST_EQ(convert(edge), signed_value(inf_value));
         BOOST_TEST_EQ(convert(edge + one), signed_value(inf_value));
         BOOST_TEST_EQ(convert(top + double_type(half_ulp * 4)), signed_value(inf_value));
         BOOST_TEST_EQ(convert(top * 16), signed_value(inf_value));
         BOOST_TEST_EQ(convert((std::numeric_limits<double_type>::max)()), signed_value(inf_value));
      }
   }
}

auto main() -> int
{
   local::test<double, float>();
   local::test<long double, float>();

   BOOST_IF_CONSTEXPR(std::numeric_limits<long double>::max_exponent > std::numeric_limits<double>::max_exponent)
   {
      local::test<long double, double>();
   }

   return boost::report_errors();
}

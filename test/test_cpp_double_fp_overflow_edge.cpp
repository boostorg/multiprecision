///////////////////////////////////////////////////////////////////////////////
//  Copyright 2026 Salvatore Pennacchio.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <boost/core/lightweight_test.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <boost/multiprecision/cpp_double_fp.hpp>

#include <cmath>
#include <limits>

namespace mp = boost::multiprecision;

template <typename float_type>
void test_top_of_range()
{
   using dd_type  = mp::number<mp::cpp_double_fp_backend<float_type>, mp::et_off>;
   using ref_type = mp::number<mp::cpp_bin_float<100>, mp::et_off>;
   using limits   = std::numeric_limits<float_type>;

   const auto exact = [](const dd_type& x) { return ref_type(x.backend().crep().first) + ref_type(x.backend().crep().second); };

   const ref_type   u2  = ref_type(limits::epsilon()) * ref_type(limits::epsilon()) / 4;
   const float_type big = (limits::max)();

   const auto close = [&](const dd_type& value, const ref_type& expected) {
      BOOST_TEST(abs(exact(value) - expected) <= 8 * u2 * abs(expected));
   };

   // Arguments at the top of the range, with and without a low part.

   for (int k = 0; k <= limits::digits; ++k)
   {
      const float_type near = big * (float_type(1) - std::ldexp(float_type(1), -k));
      const float_type top  = (k == 0) ? big : near;

      for (int low = 0; low < 2; ++low)
      {
         const dd_type x = low ? dd_type(top) - dd_type(static_cast<float_type>(top * limits::epsilon() / 4)) : dd_type(top);

         for (const float_type s : { float_type(1), float_type(-1), float_type(0.5F), float_type(0.75F) })
         {
            const dd_type  y(s);
            const ref_type product = exact(x) * ref_type(s);

            close(x * y, product);
            close(y * x, product);
         }

         for (const float_type s : { float_type(1), float_type(-1), float_type(2), float_type(3) })
         {
            close(x / dd_type(s), exact(x) / ref_type(s));
         }

         close(x / x, ref_type(1));
         close(dd_type(top / 2) / x, ref_type(float_type(top / 2)) / exact(x));

         dd_type a = x;
         dd_type b = x;

         a *= dd_type(float_type(0.5F));
         b /= x;

         close(a, exact(x) / 2);
         close(b, ref_type(1));

         // Results above the range are infinite, not NaN.

         const dd_type over = x * dd_type(float_type(3));

         BOOST_TEST((boost::multiprecision::isinf)(over));
         BOOST_TEST((boost::multiprecision::isinf)(dd_type(x / dd_type(float_type(0.25F)))));
      }
   }
}

int main()
{
   test_top_of_range<float>();
   test_top_of_range<double>();

   return boost::report_errors();
}

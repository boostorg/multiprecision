///////////////////////////////////////////////////////////////////////////////
//  Copyright 2026 Salvatore Pennacchio.
//  Distributed under the Boost Software License,
//  Version 1.0. (See accompanying file LICENSE_1_0.txt
//  or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include <boost/core/lightweight_test.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <boost/multiprecision/cpp_double_fp.hpp>
#if defined(BOOST_HAS_FLOAT128)
#include <boost/multiprecision/float128.hpp>
#endif

#include <cmath>
#include <limits>
#include <random>
#include <vector>

namespace mp = boost::multiprecision;

template <typename float_type>
void test_single_limb()
{
   using dd_type  = mp::number<mp::cpp_double_fp_backend<float_type>, mp::et_off>;
   using ref_type = mp::number<mp::cpp_bin_float<100>, mp::et_off>;
   using limits   = std::numeric_limits<float_type>;

   const auto exact = [](const dd_type& x) { return ref_type(x.backend().crep().first) + ref_type(x.backend().crep().second); };

   const auto same = [](float_type a, float_type b) {
      return (std::isnan(a) && std::isnan(b)) || ((a == b) && (std::signbit(a) == std::signbit(b)));
   };

   std::mt19937_64                        rng(1);
   std::uniform_real_distribution<double> mantissa(1.0, 2.0);
   std::uniform_int_distribution<int>     power(-30, 30);

   const auto draw = [&]() {
      return static_cast<float_type>(std::ldexp((rng() & 1U) ? -mantissa(rng) : mantissa(rng), power(rng)));
   };

   const ref_type u2 = ref_type(limits::epsilon()) * ref_type(limits::epsilon()) / 4;

   for (int i = 0; i < 20000; ++i)
   {
      const float_type hi = draw();
      dd_type          x  = dd_type(hi) + dd_type(static_cast<float_type>(hi * limits::epsilon() * static_cast<float_type>(mantissa(rng) - 1.5)));

      const float_type y = (i % 4 == 0) ? static_cast<float_type>(-hi * (1 + 16 * limits::epsilon())) : draw();

      const ref_type product = exact(x) * ref_type(y);
      const ref_type sum     = exact(x) + ref_type(y);

      BOOST_TEST(abs(exact(dd_type(x * y)) - product) <= 3 * u2 * abs(product));
      BOOST_TEST(abs(exact(dd_type(x + y)) - sum) <= 3 * u2 * abs(sum));
      BOOST_TEST(dd_type(y * x) == dd_type(x * y));
      BOOST_TEST(dd_type(y + x) == dd_type(x + y));

      dd_type a = x;
      dd_type b = x;
      a *= y;
      b += y;

      BOOST_TEST(a == dd_type(x * y));
      BOOST_TEST(b == dd_type(x + y));
   }

   const float_type big  = (limits::max)();
   const float_type tiny = (limits::min)();

   const std::vector<float_type> edges {
      float_type(0), -float_type(0), float_type(1), float_type(-1), float_type(3),
      limits::infinity(), -limits::infinity(), limits::quiet_NaN(),
      big, -big, big / 2, tiny, -tiny, limits::denorm_min(),
      std::sqrt(big), std::sqrt(tiny), tiny / limits::epsilon() };

   for (const float_type& h : edges)
   {
      const dd_type x(h);

      for (const float_type& y : edges)
      {
         dd_type product = x;
         dd_type sum     = x;

         product *= dd_type(y);
         sum += dd_type(y);

         const dd_type values[4] = { dd_type(x * y), product, dd_type(x + y), sum };

         for (int k = 0; k < 4; k += 2)
         {
            const float_type one = values[k].backend().crep().first;
            const float_type two = values[k + 1].backend().crep().first;

            if (std::isnan(two) && std::isfinite(h) && std::isfinite(y))
            {
               // The path with two limbs gives NaN for some finite arguments.
               const ref_type exact_value = (k == 0) ? ref_type(h) * ref_type(y) : ref_type(h) + ref_type(y);

               if (std::isfinite(one))
               {
                  BOOST_TEST(abs(exact(values[k]) - exact_value) <= 3 * u2 * abs(exact_value));
               }
            }
            else
            {
               BOOST_TEST(same(one, two));
            }
         }
      }
   }
}

#if (BOOST_CXX_VERSION >= 202002L) && !defined(BOOST_MP_NO_CONSTEXPR_DETECTION)
template <typename float_type>
constexpr bool test_constexpr_limb()
{
   mp::cpp_double_fp_backend<float_type> x(float_type(3));

   eval_multiply(x, float_type(0.5F));
   eval_add(x, float_type(2));

   return (x.crep().first == float_type(3.5F)) && (x.crep().second == float_type(0));
}

static_assert(test_constexpr_limb<float>(), "constexpr single limb, float");
static_assert(test_constexpr_limb<double>(), "constexpr single limb, double");
#endif

#if defined(BOOST_HAS_FLOAT128)
void test_single_limb_float128()
{
   using float_type = boost::float128_type;
   using dd_type    = mp::number<mp::cpp_double_fp_backend<float_type>, mp::et_off>;
   using ref_type   = mp::number<mp::cpp_bin_float<100>, mp::et_off>;

   const auto widen = [](float_type v) { return ref_type(mp::float128(v)); };
   const auto exact = [&widen](const dd_type& x) { return ref_type(widen(x.backend().crep().first) + widen(x.backend().crep().second)); };

   std::mt19937_64                        rng(1);
   std::uniform_real_distribution<double> mantissa(1.0, 2.0);
   std::uniform_int_distribution<int>     power(-30, 30);

   const auto draw = [&]() {
      return static_cast<float_type>(std::ldexp((rng() & 1U) ? -mantissa(rng) : mantissa(rng), power(rng))) / 3;
   };

   const ref_type u2 = ldexp(ref_type(1), -226);

   for (int i = 0; i < 2000; ++i)
   {
      const float_type hi = draw();
      const dd_type    x  = dd_type(hi) + dd_type(static_cast<float_type>(hi * std::ldexp(mantissa(rng) - 1.5, -112)));
      const float_type y  = (i % 4 == 0) ? static_cast<float_type>(-hi * (1 + static_cast<float_type>(std::ldexp(1.0, -100)))) : draw();

      dd_type product = x;

      product *= dd_type(y);

      BOOST_TEST(dd_type(x * y) == product);
      BOOST_TEST(dd_type(y * x) == product);

      const ref_type sum = exact(x) + widen(y);

      BOOST_TEST(abs(exact(dd_type(x + y)) - sum) <= 3 * u2 * abs(sum));
      BOOST_TEST(dd_type(y + x) == dd_type(x + y));
   }
}
#endif

int main()
{
#if defined(BOOST_HAS_FLOAT128)
   test_single_limb_float128();
#endif

   test_single_limb<float>();
   test_single_limb<double>();
   test_single_limb<long double>();

   return boost::report_errors();
}

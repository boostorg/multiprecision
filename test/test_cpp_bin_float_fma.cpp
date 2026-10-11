///////////////////////////////////////////////////////////////
//  Copyright 2026 Nick Thompson.
//  Distributed under the Boost
//  Software License, Version 1.0. (See accompanying file
//  LICENSE_1_0.txt or copy at https://www.boost.org/LICENSE_1_0.txt
//
// Tests that fma(a, b, c) for cpp_bin_float rounds only once.
//
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <boost/core/lightweight_test.hpp>
#include <cmath>
#include <limits>
#include <random>

using namespace boost::multiprecision;

static std::mt19937_64 gen(12345);

// A random value with between 1 and 53 significant bits, in [1, 2):
static double random_significand()
{
   const int bits = std::uniform_int_distribution<int>(0, 52)(gen);
   return 1 + std::ldexp(std::floor(std::ldexp(std::uniform_real_distribution<double>(0, 1)(gen), bits)), -bits);
}

// (1 + eps)^2 - (1 + 2 eps) = eps^2: zero if the product is rounded before the addition.
template <class T>
void test_issue_case()
{
   const T eps = std::numeric_limits<T>::epsilon();
   const T x = 1 + eps, z = 1 + 2 * eps;
   BOOST_TEST_EQ(fma(x, x, -z), eps * eps);
   BOOST_TEST_EQ(fma(-x, x, z), -eps * eps);
   // No sign of a zero result, or of a zero argument, is lost:
   BOOST_TEST(!signbit(fma(x, z, -x * z)));
   BOOST_TEST(signbit(fma(-T(0), x, -T(0))));
   BOOST_TEST(!signbit(fma(T(0), x, -T(0))));
   BOOST_TEST_EQ(fma(x, T(0), z), z);
}

// Infinities, and products outside the range of the type when the result is not:
template <class T>
void test_range()
{
   const T max = (std::numeric_limits<T>::max)(), min = (std::numeric_limits<T>::min)(), inf = std::numeric_limits<T>::infinity();
   BOOST_TEST_EQ(fma(max, T(2), -max), max);
   BOOST_TEST_EQ(fma(min, T(0.5), min), min * T(1.5));
   BOOST_TEST_EQ(fma(max, T(2), -inf), -inf);
   BOOST_TEST_EQ(fma(max, max, T(1)), inf);
   BOOST_TEST_EQ(fma(-max, max, max), -inf);
   BOOST_TEST_EQ(fma(min, min, T(0)), T(0));
   BOOST_TEST((isnan)(fma(inf, T(1), -inf)));
   BOOST_TEST((isnan)(fma(inf, T(0), T(1))));
}

// Against the hardware fma.  The significands are often short, so that ties are frequent, and c is
// anywhere from far below the last bit of the product to far above its first.
template <class Hw, class Bf>
void test_against_hardware(int count)
{
   const int p = std::numeric_limits<Hw>::digits;
   for (int i = 0; i < count; ++i)
   {
      const Hw a = static_cast<Hw>(random_significand()), b = static_cast<Hw>(-random_significand());
      const Hw c = std::ldexp(static_cast<Hw>(random_significand()), std::uniform_int_distribution<int>(-3 * p, 2 * p)(gen)) * ((i & 1) ? 1 : -1);
      BOOST_TEST_EQ(fma(Bf(a), Bf(b), Bf(c)), Bf(std::fma(a, b, c)));
   }
}

// Against a type wide enough for a * b + c to be exact:
template <class T>
void test_against_wide(int count)
{
   using wide_type = number<backends::cpp_bin_float<6 * std::numeric_limits<T>::digits, backends::digit_base_2>, et_off>;
   const int p = std::numeric_limits<T>::digits;
   for (int i = 0; i < count; ++i)
   {
      T a = random_significand(), b = random_significand(), c = random_significand();
      a += ldexp(T(random_significand()), -p + 1);
      b -= ldexp(T(random_significand()), -p / 2);
      c = ldexp(c, std::uniform_int_distribution<int>(-2 * p, 2 * p)(gen)) * ((i & 1) ? 1 : -1);
      const wide_type exact = wide_type(a) * wide_type(b) + wide_type(c);
      BOOST_TEST_EQ(fma(a, b, c), static_cast<T>(exact));
   }
}

int main()
{
   using f24  = number<backends::cpp_bin_float<24, backends::digit_base_2, void, std::int16_t, -126, 127>, et_off>;
   using f53  = number<backends::cpp_bin_float<53, backends::digit_base_2, void, std::int32_t, -1022, 1023>, et_off>;
   using f200 = number<backends::cpp_bin_float<200, backends::digit_base_2, std::allocator<void> >, et_off>;

   test_issue_case<cpp_bin_float_quad>();
   test_issue_case<cpp_bin_float_50>();
   test_issue_case<f24>();
   test_issue_case<f200>();
   test_range<cpp_bin_float_quad>();
   test_range<cpp_bin_float_50>();
   test_range<f24>();
   test_range<f53>();
   test_against_hardware<float, f24>(50000);
   test_against_hardware<double, f53>(50000);
   test_against_wide<cpp_bin_float_quad>(2000);
   test_against_wide<cpp_bin_float_50>(2000);
   test_against_wide<f200>(500);

   // With expression templates a * b + c, a * b - c, t += a * b and t -= a * b are fused too:
   using et_type = number<backends::cpp_bin_float<113, backends::digit_base_2>, et_on>;
   const et_type eps = std::numeric_limits<et_type>::epsilon(), x = 1 + eps, z = 1 + 2 * eps, minus_z = -z;
   et_type       t = x * x - z;
   BOOST_TEST_EQ(t, eps * eps);
   t = x * x + minus_z;
   BOOST_TEST_EQ(t, eps * eps);
   t = minus_z;
   t += x * x;
   BOOST_TEST_EQ(t, eps * eps);
   t = z;
   t -= x * x;
   BOOST_TEST_EQ(t, -eps * eps);

   return boost::report_errors();
}

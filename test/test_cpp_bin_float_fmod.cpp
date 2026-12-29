///////////////////////////////////////////////////////////////
//  Copyright 2026 Kareemhousami. Distributed under the Boost
//  Software License, Version 1.0. (See accompanying file
//  LICENSE_1_0.txt or copy at https://www.boost.org/LICENSE_1_0.txt
//
// fmod is exact, also when the quotient has more digits than the type.

#ifdef _MSC_VER
#define _SCL_SECURE_NO_WARNINGS
#endif

#include "test.hpp"
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <boost/multiprecision/cpp_int.hpp>
#include <random>

using boost::multiprecision::cpp_int;

cpp_int random_int(std::mt19937& gen, int bits)
{
   cpp_int result = 1;
   for (int i = 1; i < bits; ++i)
      result = (result << 1) | (gen() & 1u);
   return result;
}

template <class T>
void test()
{
   constexpr int digits = std::numeric_limits<T>::digits;
   // Keep the random values inside of the exponent range:
   constexpr int offset = static_cast<int>((std::min<long long>)(300, -(std::numeric_limits<T>::min_exponent / 2)));
   constexpr int range  = static_cast<int>((std::min<long long>)(900 - offset, std::numeric_limits<T>::max_exponent - digits - 1)) + offset;

   // Compare with integer arithmetic:
   std::mt19937 gen;
   for (int i = 0; i < 2000; ++i)
   {
      const int     shift_a = static_cast<int>(gen() % ((i & 1) ? static_cast<unsigned>(range) : 20u));
      const int     shift_b = static_cast<int>(gen() % 20u);
      const cpp_int ia      = random_int(gen, 1 + static_cast<int>(gen() % static_cast<unsigned>(digits)));
      const cpp_int ib      = random_int(gen, 1 + static_cast<int>(gen() % static_cast<unsigned>(digits)));
      const T       a       = ldexp(T(ia), shift_a - offset);
      const T       b       = ldexp(T(ib), shift_b - offset);
      const T       r       = ldexp(T(cpp_int((ia << shift_a) % (ib << shift_b))), -offset);

      BOOST_CHECK_EQUAL(T(fmod(a, b)), r);
      BOOST_CHECK_EQUAL(T(fmod(T(-a), b)), T(-r));
      BOOST_CHECK_EQUAL(T(fmod(a, T(-b))), r);
      BOOST_CHECK_EQUAL(T(fmod(T(-a), T(-b))), T(-r));
   }

   // The largest and the smallest exponents, 2^3 = 1 mod 7:
   constexpr int max_e = static_cast<int>((std::min<long long>)(std::numeric_limits<T>::max_exponent - 1, 2000000000LL));
   constexpr int min_e = static_cast<int>((std::max<long long>)(std::numeric_limits<T>::min_exponent + 8, -2000000000LL));
   BOOST_CHECK_EQUAL(T(fmod(ldexp(T(1), max_e), T(7))), T(1 << (max_e % 3)));
   const int d = static_cast<int>((static_cast<long long>(max_e) - min_e) % 3);
   BOOST_CHECK_EQUAL(T(fmod(ldexp(T(1), max_e), ldexp(T(7), min_e))), ldexp(T(1), min_e + d));

   // Special values, see C99 Annex F:
   const T inf = std::numeric_limits<T>::infinity();
   BOOST_CHECK_EQUAL(T(fmod(T(2), inf)), T(2));
   BOOST_CHECK_EQUAL(T(fmod(T(-2), T(-inf))), T(-2));
   BOOST_CHECK((boost::multiprecision::isnan)(T(fmod(inf, T(2)))));
   BOOST_CHECK((boost::multiprecision::isnan)(T(fmod(T(2), T(0)))));
   BOOST_CHECK((boost::multiprecision::isnan)(T(fmod(T(0), T(0)))));
   BOOST_CHECK((boost::multiprecision::signbit)(T(fmod(T(-6), T(3)))));
   BOOST_CHECK(!(boost::multiprecision::signbit)(T(fmod(T(6), T(-3)))));
}

int main()
{
   using namespace boost::multiprecision;

   test<cpp_bin_float_single>();
   test<cpp_bin_float_double>();
   test<cpp_bin_float_double_extended>();
   test<cpp_bin_float_quad>();
   test<cpp_bin_float_oct>();
   test<cpp_bin_float_50>();
   test<cpp_bin_float_100>();
   test<number<cpp_bin_float<35, digit_base_10, std::allocator<char>, long long> > >();

   return boost::report_errors();
}

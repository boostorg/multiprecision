///////////////////////////////////////////////////////////////
//  Copyright 2026 Kareemhousami. Distributed under the Boost
//  Software License, Version 1.0. (See accompanying file
//  LICENSE_1_0.txt or copy at https://www.boost.org/LICENSE_1_0.txt
//
// The intermediate products of Lehmer's algorithm don't fit in a
// fixed precision type, even though the result of gcd always does.

#ifdef _MSC_VER
#define _SCL_SECURE_NO_WARNINGS
#endif

#include "test.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <algorithm>
#include <random>

using boost::multiprecision::cpp_int;

cpp_int gcd_euclid(cpp_int u, cpp_int v)
{
   while (v != 0)
   {
      cpp_int t(v);
      v = u % v;
      u = t;
   }
   return u;
}

// Long runs of equal bits give the largest multipliers in Lehmer's algorithm:
cpp_int random_runs(std::mt19937& gen, unsigned bits, unsigned max_run)
{
   cpp_int  result = 1;
   unsigned left   = bits - 1;
   while (left)
   {
      const unsigned run = (std::min)(left, static_cast<unsigned>(gen() % max_run) + 1u);
      result <<= run;
      if (gen() & 1u)
         result |= (cpp_int(1) << run) - 1;
      left -= run;
   }
   return result;
}

template <class T>
void test(unsigned bits)
{
   // These need more bits than the type has for the products:
   {
      const T a("0x20000000000000000000000000000001fff");
      const T b("0x4000000000000000fffffffffffffffff");
      BOOST_CHECK_EQUAL(gcd(a, b), T(1));
   }
   {
      const T a("0x3fffffffffffffffffffffffffffffffffff");
      const T b("0xfffffffffffffff800000000000007fff");
      BOOST_CHECK_EQUAL(gcd(a, b), T(3));
   }

   std::mt19937 gen;
   for (unsigned i = 0; i < 4000; ++i)
   {
      const unsigned max_run = (i & 1u) ? 1u : 130u;
      const cpp_int  a       = random_runs(gen, bits - static_cast<unsigned>(gen() % 70u), max_run);
      const cpp_int  b       = random_runs(gen, bits - static_cast<unsigned>(gen() % 70u), max_run);
      const T        r       = gcd(static_cast<T>(a), static_cast<T>(b));
      BOOST_CHECK_EQUAL(static_cast<cpp_int>(r), gcd_euclid(a, b));
   }
}

int main()
{
   using namespace boost::multiprecision;

   test<number<cpp_int_backend<192, 192, signed_magnitude, unchecked, void> > >(192);
   test<number<cpp_int_backend<200, 200, signed_magnitude, unchecked, void> > >(200);
   test<uint256_t>(256);
   test<int256_t>(256);
   test<int1024_t>(1024);
   test<checked_uint256_t>(256);
   test<checked_int256_t>(256);
   test<checked_int1024_t>(1024);
   test<number<cpp_int_backend<0, 256, signed_magnitude, checked> > >(256);

   return boost::report_errors();
}

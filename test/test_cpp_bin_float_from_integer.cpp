// Distributed under the Boost Software License, Version 1.0.
// (See accompanying file LICENSE_1_0.txt or copy at
// https://www.boost.org/LICENSE_1_0.txt)

#include <boost/core/lightweight_test.hpp>
#include <boost/multiprecision/cpp_bin_float.hpp>
#include <cstdint>
#include <limits>

int main()
{
   using namespace boost::multiprecision;

   // At 2^54 the spacing is four. Check both tie directions and a carry.
   const std::int64_t base = std::int64_t(1) << 54;
   BOOST_TEST(cpp_int(cpp_bin_float_double(base + 1)) == base);
   BOOST_TEST(cpp_int(cpp_bin_float_double(base + 2)) == base);
   BOOST_TEST(cpp_int(cpp_bin_float_double(base + 3)) == base + 4);
   BOOST_TEST(cpp_int(cpp_bin_float_double(base + 6)) == base + 8);
   BOOST_TEST(cpp_int(cpp_bin_float_double(-base - 3)) == -base - 4);
   BOOST_TEST(cpp_int(cpp_bin_float_double((std::numeric_limits<std::uint64_t>::max)())) == (cpp_int(1) << 64));

   // Regression cases for https://github.com/boostorg/multiprecision/issues/775
   const uint128_t input("8824422037211767488904697598367797768");
   BOOST_TEST(cpp_int(cpp_bin_float_quad(input)) == cpp_int("8824422037211767488904697598367798272"));

   // The bottom limb decides whether the top bits represent a tie.
   const cpp_int large = cpp_int(1) << 200;
   const cpp_int step  = cpp_int(1) << 148;
   const cpp_int tie   = large + (step >> 1);
   const cpp_int above = tie + 1;
   BOOST_TEST(cpp_int(cpp_bin_float_double(tie)) == large);
   BOOST_TEST(cpp_int(cpp_bin_float_double(above)) == large + step);
   BOOST_TEST(cpp_int(cpp_bin_float_double(cpp_int(-above))) == -(large + step));
   BOOST_TEST(cpp_bin_float_double(cpp_int(0)) == 0);
   BOOST_TEST(isinf(cpp_bin_float_double(cpp_int(1) << 1024)));
   BOOST_TEST(isinf(cpp_bin_float_double((cpp_int(1) << 1024) - 1)));
   return boost::report_errors();
}

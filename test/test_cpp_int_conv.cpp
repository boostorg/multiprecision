///////////////////////////////////////////////////////////////
//  Copyright 2012 John Maddock. Distributed under the Boost
//  Software License, Version 1.0. (See accompanying file
//  LICENSE_1_0.txt or copy at https://www.boost.org/LICENSE_1_0.txt
//

#ifdef _MSC_VER
#define _SCL_SECURE_NO_WARNINGS
#endif

#include <boost/detail/lightweight_test.hpp>
#include <array>
#include "test.hpp"

#include <boost/multiprecision/cpp_int.hpp>

template <class T, class F>
void test_truncate_to_zero()
{
   // Zero is always unsigned, also when it comes from a negative fraction:
   T i(static_cast<F>(-0.5));
   BOOST_TEST(i == 0);
   BOOST_TEST(i == T(0));
   BOOST_TEST(!(i < 0));
   BOOST_TEST_EQ(i.sign(), 0);
   BOOST_TEST_EQ(i.str(), "0");
   BOOST_TEST_EQ(hash_value(i), hash_value(T(0)));

   BOOST_TEST_EQ(T(static_cast<F>(-1.5)), T(-1));
   BOOST_TEST_EQ(T(static_cast<F>(0.5)), T(0));
}

template <class T>
void test_truncate_to_zero()
{
   test_truncate_to_zero<T, float>();
   test_truncate_to_zero<T, double>();
   test_truncate_to_zero<T, long double>();
}

int main()
{
   using namespace boost::multiprecision;
   //
   // Test interconversions between different precisions:
   //
   cpp_int                                                           i1(2);
   int128_t                                                          i2(3);
   int256_t                                                          i3(4);
   number<cpp_int_backend<32, 32, signed_magnitude, checked, void> > i4(5);

   i1 = i3;
   BOOST_TEST(i1 == 4);
   i1 = i4;
   BOOST_TEST(i1 == 5);

   i3 = -1234567;
   i4 = -5677334;
   i1 = i3;
   BOOST_TEST(i1 == -1234567);
   i1 = i4;
   BOOST_TEST(i1 == -5677334);

   i3 = i2;
   BOOST_TEST(i3 == 3);

   i3 = -1234567;

   uint128_t i5(i3);
   BOOST_TEST(i5 == -1234567);

   int128_t i6(i4);
   BOOST_TEST(i6 == -5677334);

   number<cpp_int_backend<32, 32, signed_magnitude, unchecked, void>, et_off> i7(i3);
   BOOST_TEST(i7 == -1234567);

   int256_t i8(i6);
   BOOST_TEST(i8 == -5677334);

   i7.assign(4.0);
   BOOST_TEST(i7 == 4);

   number<cpp_int_backend<30, 30, signed_magnitude, checked, void>, et_off> i9(-5677334);
   i7 = i9;
   BOOST_TEST(i7 == -5677334);
   i7 = number<cpp_int_backend<32, 32, signed_magnitude, checked, void>, et_off>(i9);
   BOOST_TEST(i7 == -5677334);

   i9 = static_cast<number<cpp_int_backend<30, 30, signed_magnitude, checked, void>, et_off> >(i7);
   BOOST_TEST(i9 == -5677334);

   ++i9;
   i7 = i9;
   BOOST_TEST(i7 == 1 - 5677334);

   test_truncate_to_zero<number<cpp_int_backend<32, 32, signed_magnitude, unchecked, void> > >();
   test_truncate_to_zero<number<cpp_int_backend<32, 32, signed_magnitude, checked, void> > >();
   test_truncate_to_zero<number<cpp_int_backend<64, 64, signed_magnitude, unchecked, void> > >();
   test_truncate_to_zero<int128_t>();
   test_truncate_to_zero<checked_int128_t>();
   test_truncate_to_zero<int256_t>();
   test_truncate_to_zero<cpp_int>();

   // An unchecked conversion that keeps only zero bits:
   number<cpp_int_backend<8, 8, signed_magnitude, unchecked, void> > i10(-256);
   BOOST_TEST(i10 == 0);
   BOOST_TEST_EQ(i10.sign(), 0);

   // The same for assignment, conversion and arithmetic, in a type
   // with fewer bits than the integer that stores it:
   using int48_type = number<cpp_int_backend<48, 48, signed_magnitude, unchecked, void> >;
   const std::int64_t two_48 = std::int64_t(1) << 48;
   int48_type i11;
   i11 = -two_48;
   BOOST_TEST(i11 == 0);
   BOOST_TEST_EQ(i11.sign(), 0);
   int48_type i12(static_cast<int128_t>(-two_48));
   BOOST_TEST(i12 == 0);
   BOOST_TEST_EQ(i12.sign(), 0);
   int48_type i13(-1);
   i13 <<= 48;
   BOOST_TEST(i13 == 0);
   BOOST_TEST_EQ(i13.sign(), 0);
   int48_type i14(-two_48 / 2);
   i14 *= 2;
   BOOST_TEST(i14 == 0);
   BOOST_TEST_EQ(i14.sign(), 0);
   int48_type i15(-two_48 / 2);
   i15 += i15;
   BOOST_TEST(i15 == 0);
   BOOST_TEST_EQ(i15.sign(), 0);
   int48_type i16(1 - two_48);
   --i16;
   BOOST_TEST(i16 == 0);
   BOOST_TEST_EQ(i16.sign(), 0);

   return boost::report_errors();
}

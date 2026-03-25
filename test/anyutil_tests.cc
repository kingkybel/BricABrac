/*
 * File:		anyutil_tests.cc
 * Description: Unit tests for any utilities.
 *
 * Copyright (C) 2023 Dieter J Kybelksties <github@kybelksties.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * @date: 2023-08-28
 * @author: Dieter J Kybelksties
 */
#include "anyutil.h"
#include "dateutil.h"

#include <algorithm>
#include <dkyb/stringutil.h>
#include <gtest/gtest.h>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;
using namespace util;
using namespace util::datescan;

class AnyUtilTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        // Just in case
    }

    void TearDown() override
    {
        // Just in case
    }
};

TEST_F(AnyUtilTest, util_any_test)
{
    bool bYes = scanAs<bool>("t");
    ASSERT_EQ(bYes, true);
    bYes = scanAs<bool>("TrUe");
    ASSERT_EQ(bYes, true);
    bYes = scanAs<bool>("yEs");
    ASSERT_EQ(bYes, true);
    bYes = scanAs<bool>("oN");
    ASSERT_EQ(bYes, true);
    ASSERT_EQ(bYes, true);

    bool bNo = scanAs<bool>("F");
    ASSERT_EQ(bNo, false);
    bNo = scanAs<bool>("F");
    ASSERT_EQ(bNo, false);
    bNo = scanAs<bool>("fAlSe");
    ASSERT_EQ(bNo, false);
    bNo = scanAs<bool>("ofF");
    ASSERT_EQ(bNo, false);
    bNo = scanAs<bool>("NO");
    ASSERT_EQ(bNo, false);

    VarInt i = scanAs<VarInt>("1234");
    ASSERT_EQ(i, VarInt(1'234));
    i = scanAs<VarInt>("-666");
    ASSERT_EQ(i, VarInt(-666));
    VarUInt ui = scanAs<VarUInt>("1234");
    ASSERT_EQ(ui, VarUInt(1'234));

    VarFloat f = scanAs<VarFloat>("-1234.3456");
    ASSERT_DOUBLE_EQ(f, -1234.3456L);
    f = scanAs<VarFloat>("1234.34e-31");
    ASSERT_DOUBLE_EQ(f, 1234.34e-31L);

    Var anAny(string("a T_"));
    ASSERT_TRUE(isA<string>(anAny));
    anAny = (VarInt)5L;
    ASSERT_TRUE(isA<VarInt>(anAny));

    initDateFormats();
    anAny = scanAsVar<VarDate>("1/11/2012 12:45:21");
    ASSERT_TRUE(anAny == VarDate(toDate(2'012, 11, 1, 12, 45, 21)));

    Var a1(VarUInt(1'234UL));
    Var a2(VarUInt(1'235UL));
    Var a3(string("A"));
    Var a4(string("B"));
    Var a5(false);
    Var a6(true);

    ASSERT_LT(a1, a2);
    ASSERT_LT(a3, a4);
    ASSERT_LT(a5, a6);
    ASSERT_LE(a1, a2);
    ASSERT_LE(a3, a4);
    ASSERT_LE(a5, a6);
    ASSERT_LE(a1, a2);
    ASSERT_LE(a3, a4);
    ASSERT_LE(a5, a6);
    ASSERT_GE(a2, a1);
    ASSERT_GE(a4, a3);
    ASSERT_GE(a6, a5);
    ASSERT_GE(a2, a1);
    ASSERT_GE(a4, a3);

    Var v1 = VarUInt(1'234UL);
    Var v2 = VarUInt(1'235UL);
    ASSERT_LT(v1, v2);

    auto itv_0L_1L = Interval<VarFloat>{0.0L, 1.0L};
    ASSERT_TRUE(itv_0L_1L.contains(0.5));
    auto itv_minus1_2 = Interval<VarFloat>{-1.0L, 2.0L};
    ASSERT_TRUE(itv_0L_1L.isSubIntervalOf(itv_minus1_2));

    VarUIntInterval itv_minus_oo_oo;
    ASSERT_TRUE(itv_minus_oo_oo.contains(VarUInt(8)));
    ASSERT_TRUE(VarUIntInterval(2, {infiniteMax}).isSubIntervalOf(itv_minus_oo_oo));
    ASSERT_TRUE(VarUIntInterval(2, {infiniteMin}).isSubIntervalOf(itv_minus_oo_oo));
    ASSERT_TRUE(VarUIntInterval(4ULL, 12'344ULL).isSubIntervalOf(itv_minus_oo_oo));
    VarFloatInterval itv_5_oo(5.0L, {infiniteMax});
    ASSERT_TRUE(!itv_5_oo.contains(VarFloat(4.0)));
    ASSERT_TRUE(!VarFloatInterval(2.234, {infiniteMax}).isSubIntervalOf(itv_5_oo));
    ASSERT_TRUE(!VarFloatInterval(2.234, {infiniteMin}).isSubIntervalOf(itv_5_oo));

    // [c, +oo]
    auto itv_c_oo = VarCharInterval(VarChar('c'));
    ASSERT_TRUE(itv_c_oo.contains(VarChar('z')));
    ASSERT_FALSE(VarCharInterval('f', {infiniteMin}).isSubIntervalOf(itv_c_oo));
    ASSERT_FALSE(VarCharInterval('a', {infiniteMax}).isSubIntervalOf(itv_c_oo));
}

template <typename T_> void util_any_interval_testT(T_ i, T_ j)
{
    using IntervalType = Interval<T_>;

    ASSERT_EQ(IntervalType(), IntervalType());
    ASSERT_FALSE(IntervalType() < IntervalType());
    set<IntervalType> s;
    ASSERT_TRUE(s.empty());
    s.insert(IntervalType());
    ASSERT_FALSE(s.empty());
    ASSERT_EQ(s.size(), 1UL);
    ASSERT_TRUE(s.find(IntervalType()) != s.end());
    typename set<IntervalType>::iterator found = s.find(IntervalType());
    ASSERT_EQ(*found, IntervalType());
    s.insert(IntervalType(i, j));
    ASSERT_FALSE(s.empty());
    ASSERT_EQ(s.size(), 2UL);
    ASSERT_TRUE(s.find(IntervalType(i, j)) != s.end());
    found = s.find(IntervalType(i, j));
    ASSERT_EQ(*found, IntervalType(i, j));
}

TEST_F(AnyUtilTest, util_any_interval_test)
{
    util_any_interval_testT<VarChar>('a', 'z');
    util_any_interval_testT<VarInt>(-5, 10);
    util_any_interval_testT<VarUInt>(5, 10);
    util_any_interval_testT<VarFloat>(5.0L, 10.0L);
    util_any_interval_testT<VarDate>(toDate(2'014, 1, 24), toDate(2'015, 12, 3));
}

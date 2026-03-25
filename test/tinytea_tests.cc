/*
 * File:		tiny_tea_tests.cc
 * Description: Unit tests for tiny tea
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

#include "tinytea.h"

#include <cmath>
#include <cstdlib>
#include <dkyb/stringutil.h>
#include <gtest/gtest.h>
#include <iostream>
#include <string>

using namespace std;
using namespace util;

struct Big128
{
    uint64_t low;
    uint64_t high;
};

class TinyteaTest : public ::testing::Test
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

TEST_F(TinyteaTest, encryption_test)
{
    vector<uint64_t> keys = {1'701ULL, 666ULL, 4'711ULL, 42ULL, 1'011ULL};
    for (uint64_t val = 0ULL; val < 10'000ULL; val += 131ULL)
    {
        for (auto key1: keys)
        {
            for (auto key2: keys)
            {
                uint64_t enc = tinyTea<>::encrypt(val, key1, key2);
                uint64_t dec = tinyTea<>::decrypt(enc, key1, key2);
                ASSERT_EQ(val, dec) << "decrypt the encrypted value should result in the original value";
            }
        }
    }
}

TEST_F(TinyteaTest, tinytea_accessor_wraparound)
{
    tinyTea<> payload(0x01234567'89ABCDEFULL);
    auto  baseline = uint64_t(payload);

    payload[0] = 0xFEEDBEEF;
    payload[2] = 0xCAFEBABE;
    payload[1] = 0xDEADCAFE;
    payload[3] = 0xDEADCAFE;

    ASSERT_EQ(payload[0], payload[2]);
    ASSERT_EQ(payload[1], payload[3]);
    ASSERT_NE(payload[0], payload[1]);
    uint64_t combined = uint64_t(payload[0]) | (uint64_t(payload[1]) << 32);
    ASSERT_EQ(uint64_t(payload), combined);
    EXPECT_NE(uint64_t(payload), baseline);
}

TEST_F(TinyteaTest, multitea_round_trip_big_value)
{
    tinyTea<> key1(0x0A0A0A0AU, 0x0B0B0B0BU);
    tinyTea<> key2(0xC0C0C0C0U, 0xD0D0D0D0U);
    Big128    source{0x11223344'55667788ULL, 0x99AABBCC'DDEEFF00ULL};

    using big_multi = multiTea<Big128>;
    auto encrypted  = big_multi::encrypt(source, key1, key2);
    auto decrypted  = big_multi::decrypt(encrypted, key1, key2);

    Big128 recovered = decrypted;
    EXPECT_EQ(source.low, recovered.low);
    EXPECT_EQ(source.high, recovered.high);
}

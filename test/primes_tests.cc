/*
 * File:		primes_tests.cc
 * Description: Unit tests for primes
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

#include "primes.h"

#include <complex>
#include <gtest/gtest.h>
#include <initializer_list>
#include <ios>
#include <iostream>
#include <vector>

using namespace std;
using namespace util;

class PrimesTest : public ::testing::Test
{
    protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST_F(PrimesTest, testPrimesConstruction)
{
}

TEST_F(PrimesTest, divisibleByAny_detectsDivisors)
{
    prime_checker checker;
    vector<unsigned long long> divisors = {2ULL, 3ULL, 5ULL, 7ULL};

    EXPECT_TRUE(checker.divisibleByAny(15ULL, divisors));
    EXPECT_FALSE(checker.divisibleByAny(7ULL, divisors));
    EXPECT_FALSE(checker.divisibleByAny(11ULL, divisors));
    EXPECT_TRUE(checker.divisibleByAny(49ULL, divisors));
}

TEST_F(PrimesTest, makePartialSieve_primesMarked)
{
    prime_checker checker;

    ASSERT_TRUE(checker.makePartialSieve());
    EXPECT_TRUE(checker.sieve[2]);
    EXPECT_TRUE(checker.sieve[13]);
    EXPECT_FALSE(checker.sieve[4]);
    EXPECT_GT(checker.partialSieveSize, 1LLU);
}

TEST_F(PrimesTest, isPrime_smallAndLarge)
{
    prime_checker checker;
    checker.makePartialSieve();

    EXPECT_TRUE(checker.isPrime(2ULL));
    EXPECT_TRUE(checker.isPrime(3ULL));
    EXPECT_FALSE(checker.isPrime(4ULL));
    EXPECT_TRUE(checker.isPrime(13ULL));
    EXPECT_FALSE(checker.isPrime(15ULL));

    auto largeComposite = prime_checker::SIZE_ULL + 8ULL;
    EXPECT_FALSE(checker.isPrime(largeComposite));
}

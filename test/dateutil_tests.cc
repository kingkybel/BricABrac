/*
 * File:		dateutil_tests.cc
 * Description:         Unit tests for date utilities.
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
#include "csvutil.h"
#include "dateutil.h"

#include <boost/assign/std/vector.hpp>
#include <boost/bind.hpp>
#include <cmath>
#include <cstdlib>
#include <dkyb/stringutil.h>
#include <dkyb/to_string.h>
#include <gtest/gtest.h>
#include <iostream>
#include <source_location>
#include <string>

using namespace std;
using namespace util;
using namespace util::datescan;
using namespace boost::posix_time;
using namespace boost::gregorian;
using namespace boost::assign;

string const filename = "/tmp/test.csv";

class DateUtilTest : public ::testing::Test
{
  protected:
    void SetUp() override
    {
        // Just in case
    }

    void TearDown() override
    {
        resetDateFormats();
        initDateFormats(DateFormatPreference::USA);
    }
};

struct DateTestRecord
{
    DateTestRecord(string const &param, string const &result, size_t line)
        : param_(param)
        , result_(result)
        , line_(line)
    {
    }

    bool correctResult()
    {
        bool reval = (result_ == util::toString(datescan::scanDate(param_)));
        if (!reval)
        {
            cout << " Line " << line_ << ": " << quoted(result_)
                 << " != " << quoted(toString(util::datescan::scanDate(param_))) << " " << ends;
        }
        return reval;
    }

    string param_;
    string result_;
    size_t line_;
};

TEST_F(DateUtilTest, util_date_european_test)
{
    resetDateFormats();
    initDateFormats(DateFormatPreference::European);
    // clang-format off
   
    vector<DateTestRecord> scanResults = {
        // test all declinated formats
        DateTestRecord("1967-November-10 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()), // "%Y-%B-%d %H:%M:%S"
        DateTestRecord("1967-Nov-10 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()),      // "%Y-%b-%d %H:%M:%S"
        DateTestRecord("67-November-10 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),   // "%y-%B-%d %H:%M:%S"
        DateTestRecord("67-Nov-10 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),        // "%y-%b-%d %H:%M:%S"

        DateTestRecord("November 10 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()), // American Format"%B %d %Y %H:%M:%S"
        DateTestRecord("Nov 10 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()),      // American Format"%b %d %Y %H:%M:%S"
        DateTestRecord("November 10 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),   // American Format"%B %d %y %H:%M:%S"
        DateTestRecord("Nov 10 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),        // American Format"%b %d %y %H:%M:%S"

        DateTestRecord("10 November 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()), // "%d %B %Y %H:%M:%S"
        DateTestRecord("10 Nov 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()),      // "%d %b %Y %H:%M:%S"
        DateTestRecord("10 November 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),   // "%d %B %y %H:%M:%S"
        DateTestRecord("10 Nov 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),        // "%d %b %y %H:%M:%S"

        DateTestRecord("Friday 10 November, 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()), // "%A %d %B, %Y %H:%M:%S"
        DateTestRecord("Fri 10 November, 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()), // "%a %d %B, %Y %H:%M:%S"
        DateTestRecord("Friday 10 Nov, 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()),  // "%A %d %b, %Y %H:%M:%S"
        DateTestRecord("Fri 10 Nov, 1967 12:34:56", "1967-Nov-10 12:34:56", std::source_location::current().line()), // "%a %d %b, %Y %H:%M:%S"
        DateTestRecord("Friday 10 November, 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()), // "%A %d %B, %y %H:%M:%S"
        DateTestRecord("Fri 10 November, 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()), // "%a %d %B, %y %H:%M:%S"
        DateTestRecord("Friday 10 Nov, 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()), // "%A %d %b, %y %H:%M:%S"
        DateTestRecord("Fri 10 Nov, 67 12:34:56", "2067-Nov-10 12:34:56", std::source_location::current().line()),    // "%a %d %b, %y %H:%M:%S"

        DateTestRecord("10/28/1967 12:34:56", "1967-Oct-28 12:34:56", std::source_location::current().line()), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord("10/28/67 12:34:56", "2067-Oct-28 12:34:56", std::source_location::current().line()),   //  American Format"%m/%d/%y %H:%M:%S"

        DateTestRecord("28/11/1967 12:34:56", "1967-Nov-28 12:34:56", std::source_location::current().line()), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord("28/11/67 12:34:56", "2067-Nov-28 12:34:56", std::source_location::current().line()),   // "%d/%m/%y %H:%M:%S"

        DateTestRecord("28.11.1967 12:34:56", "1967-Nov-28 12:34:56", std::source_location::current().line()), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord("28.11.67 12:34:56", "2067-Nov-28 12:34:56", std::source_location::current().line()),   // "%d.%m.%y %H:%M:%S"

        DateTestRecord("28-11-1967 12:34:56", "1967-Nov-28 12:34:56", std::source_location::current().line()), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord("28-11-67 12:34:56", "2067-Nov-28 12:34:56", std::source_location::current().line()),   // "%d-%m-%y %H:%M:%S"

        DateTestRecord("19671110_123456", "1967-Nov-10 12:34:56", std::source_location::current().line()), // "%Y%m%d_%H%M%S"
        DateTestRecord("671110_123456", "2067-Nov-10 12:34:56", std::source_location::current().line()),   // "%y%m%d_%H%M%S"

        DateTestRecord("November 10 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()), // "%B %d %Y" American Format
        DateTestRecord("Nov 10 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()),      // "%b %d %Y" American Format
        DateTestRecord("November 10 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),   // "%B %d %y" American Format
        DateTestRecord("Nov 10 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),        // "%b %d %y" American Format

        DateTestRecord("10 November 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()), // "%d %B %Y"
        DateTestRecord("10 Nov 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()),      // "%d %b %Y"
        DateTestRecord("10 November 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),   // "%d %B %y"
        DateTestRecord("10 Nov 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),        // "%d %b %y"

        DateTestRecord("Friday 10 November, 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()), // "%A %d %B, %Y"
        DateTestRecord("Fri 10 November, 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()),    // "%a %d %B, %Y"
        DateTestRecord("Friday 10 Nov, 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()),      // "%A %d %b, %Y"
        DateTestRecord("Fri 10 Nov, 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()),         // "%a %d %b, %Y"
        DateTestRecord("Friday 10 November, 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),   // "%A %d %B, %y"
        DateTestRecord("Fri 10 November, 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),      // "%a %d %B, %y"
        DateTestRecord("Friday 10 Nov, 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),        // "%A %d %b, %y"
        DateTestRecord("Fri 10 Nov, 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),           // "%a %d %b, %y"

        DateTestRecord("10/28/1967", "1967-Oct-28 00:00:00", std::source_location::current().line()), // "%m/%d/%Y" American Format
        DateTestRecord("10/28/19", "2019-Oct-28 00:00:00", std::source_location::current().line()),   // "%m/%d/%y" American Format
        DateTestRecord("28/11/1967", "1967-Nov-28 00:00:00", std::source_location::current().line()), // "%d/%m/%Y"
        DateTestRecord("28/11/67", "2067-Nov-28 00:00:00", std::source_location::current().line()),   // "%d/%m/%y"
        DateTestRecord("28.11.1967", "1967-Nov-28 00:00:00", std::source_location::current().line()), // "%d.%m.%Y"
        DateTestRecord("28.11.67", "2067-Nov-28 00:00:00", std::source_location::current().line()),   // "%d.%m.%y"
        DateTestRecord("28-11-1967", "1967-Nov-28 00:00:00", std::source_location::current().line()), // "%d-%m-%Y"
        DateTestRecord("28-11-67", "2067-Nov-28 00:00:00", std::source_location::current().line()),   // "%d-%m-%y"
        DateTestRecord("19671110", "1967-Nov-10 00:00:00", std::source_location::current().line()),   // "%Y%m%d"
        DateTestRecord("671110", "6711-Oct-01 00:00:00", std::source_location::current().line()),     // "%y%m%d"

        // test formats that might require leading zeros
        DateTestRecord("November 3 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // American Format"%B %d %Y %H:%M:%S"
        DateTestRecord("Nov 3 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()),      // American Format"%b %d %Y %H:%M:%S"
        DateTestRecord("November 3 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),   // American Format"%B %d %y %H:%M:%S"
        DateTestRecord("Nov 3 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),        // American Format"%b %d %y %H:%M:%S"

        DateTestRecord("3 November 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%d %B %Y %H:%M:%S"
        DateTestRecord("3 Nov 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()),      // "%d %b %Y %H:%M:%S"
        DateTestRecord("3 November 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),   // "%d %B %y %H:%M:%S"
        DateTestRecord("3 Nov 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),        // "%d %b %y %H:%M:%S"

        DateTestRecord("Friday 3 November, 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%A %d %B, %Y %H:%M:%S"
        DateTestRecord("Fri 3 November, 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%a %d %B, %Y %H:%M:%S"
        DateTestRecord("Friday 3 Nov, 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%A %d %b, %Y %H:%M:%S"
        DateTestRecord("Fri 3 Nov, 1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()),    // "%a %d %b, %Y %H:%M:%S"
        DateTestRecord("Friday 3 November, 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()), // "%A %d %B, %y %H:%M:%S"
        DateTestRecord("Fri 3 November, 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()), // "%a %d %B, %y %H:%M:%S"
        DateTestRecord("Friday 3 Nov, 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),   // "%A %d %b, %y %H:%M:%S"
        DateTestRecord("Fri 3 Nov, 67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),      // "%a %d %b, %y %H:%M:%S"

        DateTestRecord("3/28/1967 12:34:56", "1967-Mar-28 12:34:56", std::source_location::current().line()), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord("3/28/67 12:34:56", "2067-Mar-28 12:34:56", std::source_location::current().line()),   //  American Format"%m/%d/%y %H:%M:%S"
        DateTestRecord("10/3/1967 12:34:56", "1967-Mar-10 12:34:56", std::source_location::current().line()), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord("10/3/67 12:34:56", "2067-Mar-10 12:34:56", std::source_location::current().line()),   //  American Format"%m/%d/%y %H:%M:%S"
        DateTestRecord("9/3/1967 12:34:56", "1967-Mar-09 12:34:56", std::source_location::current().line()),  //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord("9/3/67 12:34:56", "2067-Mar-09 12:34:56", std::source_location::current().line()),    //  American Format"%m/%d/%y %H:%M:%S"

        DateTestRecord("3/11/1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord("3/11/67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),   // "%d/%m/%y %H:%M:%S"
        DateTestRecord("28/3/1967 12:34:56", "1967-Mar-28 12:34:56", std::source_location::current().line()), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord("28/3/67 12:34:56", "2067-Mar-28 12:34:56", std::source_location::current().line()),   // "%d/%m/%y %H:%M:%S"
        DateTestRecord("9/3/1967 12:34:56", "1967-Mar-09 12:34:56", std::source_location::current().line()),  // "%d/%m/%Y %H:%M:%S"
        DateTestRecord("9/3/67 12:34:56", "2067-Mar-09 12:34:56", std::source_location::current().line()),    // "%d/%m/%y %H:%M:%S"

        DateTestRecord("3.11.1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord("3.11.67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),   // "%d.%m.%y %H:%M:%S"
        DateTestRecord("28.3.1967 12:34:56", "1967-Mar-28 12:34:56", std::source_location::current().line()), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord("28.3.67 12:34:56", "2067-Mar-28 12:34:56", std::source_location::current().line()),   // "%d.%m.%y %H:%M:%S"
        DateTestRecord("9.3.1967 12:34:56", "1967-Mar-09 12:34:56", std::source_location::current().line()),  // "%d.%m.%Y %H:%M:%S"
        DateTestRecord("9.3.67 12:34:56", "2067-Mar-09 12:34:56", std::source_location::current().line()),    // "%d.%m.%y %H:%M:%S"

        DateTestRecord("3-11-1967 12:34:56", "1967-Nov-03 12:34:56", std::source_location::current().line()), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord("3-11-67 12:34:56", "2067-Nov-03 12:34:56", std::source_location::current().line()),   // "%d-%m-%y %H:%M:%S"
        DateTestRecord("28-3-1967 12:34:56", "1967-Mar-28 12:34:56", std::source_location::current().line()), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord("28-3-67 12:34:56", "2067-Mar-28 12:34:56", std::source_location::current().line()),   // "%d-%m-%y %H:%M:%S"
        DateTestRecord("9-3-1967 12:34:56", "1967-Mar-09 12:34:56", std::source_location::current().line()),  // "%d-%m-%Y %H:%M:%S"
        DateTestRecord("9-3-67 12:34:56", "2067-Mar-09 12:34:56", std::source_location::current().line()),    // "%d-%m-%y %H:%M:%S"
    };
    // clang-format on

    for (auto &result: scanResults)
    {
        ASSERT_TRUE(result.correctResult());
    }

    resetDateFormats();
    addDateFormat("%H:%M:%S");
    addDateFormat("%H:%M");
    ptime dt = scanDate("12:34:56");
    ASSERT_EQ(string("12:34:56"), toString(dt.time_of_day()));
    dt = scanDate("12:34");
    ASSERT_EQ(string("12:34:00"), toString(dt.time_of_day()));

    resetDateFormats();
    for (const auto & result: scanResults)
    {
        ASSERT_EQ(string("not-a-date-time"), toString(scanDate(result.param_)));
    }
    addDateFormat("%H:%Y");
    ASSERT_EQ(string("2013-Jan-01 13:00:00"), toString(scanDate("13:2013")));
}

TEST_F(DateUtilTest, util_date_american_test)
{
    resetDateFormats();
    initDateFormats(DateFormatPreference::USA);
    // clang-format off
    vector<DateTestRecord> scanResults = {
        // test all declinated formats
        DateTestRecord(
            "1967-November-10 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%Y-%B-%d %H:%M:%S"
        DateTestRecord(
            "1967-Nov-10 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%Y-%b-%d %H:%M:%S"
        DateTestRecord(
            "67-November-10 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%y-%B-%d %H:%M:%S"
        DateTestRecord(
            "67-Nov-10 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%y-%b-%d %H:%M:%S"

        DateTestRecord(
            "November 10 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // American Format"%B %d %Y %H:%M:%S"
        DateTestRecord(
            "Nov 10 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // American Format"%b %d %Y %H:%M:%S"
        DateTestRecord(
            "November 10 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // American Format"%B %d %y %H:%M:%S"
        DateTestRecord(
            "Nov 10 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // American Format"%b %d %y %H:%M:%S"

        DateTestRecord(
            "10 November 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%d %B %Y %H:%M:%S"
        DateTestRecord(
            "10 Nov 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%d %b %Y %H:%M:%S"
        DateTestRecord(
            "10 November 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%d %B %y %H:%M:%S"
        DateTestRecord(
            "10 Nov 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%d %b %y %H:%M:%S"

        DateTestRecord(
            "Friday 10 November, 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %B, %Y %H:%M:%S"
        DateTestRecord(
            "Fri 10 November, 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %B, %Y %H:%M:%S"
        DateTestRecord(
            "Friday 10 Nov, 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %b, %Y %H:%M:%S"
        DateTestRecord(
            "Fri 10 Nov, 1967 12:34:56",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %b, %Y %H:%M:%S"
        DateTestRecord(
            "Friday 10 November, 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %B, %y %H:%M:%S"
        DateTestRecord(
            "Fri 10 November, 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %B, %y %H:%M:%S"
        DateTestRecord(
            "Friday 10 Nov, 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %b, %y %H:%M:%S"
        DateTestRecord(
            "Fri 10 Nov, 67 12:34:56",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %b, %y %H:%M:%S"

        DateTestRecord(
            "10/28/1967 12:34:56",
            "1967-Oct-28 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord(
            "10/28/67 12:34:56",
            "2067-Oct-28 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%y %H:%M:%S"

        DateTestRecord(
            "28/11/1967 12:34:56",
            "1967-Nov-28 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord(
            "28/11/67 12:34:56",
            "2067-Nov-28 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%y %H:%M:%S"

        DateTestRecord(
            "28.11.1967 12:34:56",
            "1967-Nov-28 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord(
            "28.11.67 12:34:56",
            "2067-Nov-28 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%y %H:%M:%S"

        DateTestRecord(
            "28-11-1967 12:34:56",
            "1967-Nov-28 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord(
            "28-11-67 12:34:56",
            "2067-Nov-28 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%y %H:%M:%S"

        DateTestRecord(
            "19671110_123456",
            "1967-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%Y%m%d_%H%M%S"
        DateTestRecord(
            "671110_123456",
            "2067-Nov-10 12:34:56",
            std::source_location::current().line()
        ), // "%y%m%d_%H%M%S"

        //        // time-only (USES CURRENT-DATE! Need to test separately.)
        //        DateTestRecord("12:34:56", "2014-Jan-27 12:34:56",std::source_location::current().line()), //
        //        "%H:%M:%S" time only
        //        DateTestRecord("12:34", "2014-Jan-27 12:34:00",std::source_location::current().line()), // "%H:%M"
        //        time only

        DateTestRecord(
            "November 10 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%B %d %Y" American Format
        DateTestRecord(
            "Nov 10 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%b %d %Y" American Format
        DateTestRecord(
            "November 10 67",
            "2067-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%B %d %y" American Format
        DateTestRecord(
            "Nov 10 67",
            "2067-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%b %d %y" American Format

        DateTestRecord(
            "10 November 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ),                                                                                                // "%d %B %Y"
        DateTestRecord("10 Nov 1967", "1967-Nov-10 00:00:00", std::source_location::current().line()),    // "%d %b %Y"
        DateTestRecord("10 November 67", "2067-Nov-10 00:00:00", std::source_location::current().line()), // "%d %B %y"
        DateTestRecord("10 Nov 67", "2067-Nov-10 00:00:00", std::source_location::current().line()),      // "%d %b %y"

        DateTestRecord(
            "Friday 10 November, 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%A %d %B, %Y"
        DateTestRecord(
            "Fri 10 November, 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%a %d %B, %Y"
        DateTestRecord(
            "Friday 10 Nov, 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%A %d %b, %Y"
        DateTestRecord(
            "Fri 10 Nov, 1967",
            "1967-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%a %d %b, %Y"
        DateTestRecord(
            "Friday 10 November, 67",
            "2067-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%A %d %B, %y"
        DateTestRecord(
            "Fri 10 November, 67",
            "2067-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%a %d %B, %y"
        DateTestRecord(
            "Friday 10 Nov, 67",
            "2067-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%A %d %b, %y"
        DateTestRecord(
            "Fri 10 Nov, 67",
            "2067-Nov-10 00:00:00",
            std::source_location::current().line()
        ), // "%a %d %b, %y"

        DateTestRecord(
            "10/28/1967",
            "1967-Oct-28 00:00:00",
            std::source_location::current().line()
        ), // "%m/%d/%Y" American Format
        DateTestRecord(
            "10/28/19",
            "2019-Oct-28 00:00:00",
            std::source_location::current().line()
        ), // "%m/%d/%y" American Format
        DateTestRecord("28/11/1967", "1967-Nov-28 00:00:00", std::source_location::current().line()), // "%d/%m/%Y"
        DateTestRecord("28/11/67", "2067-Nov-28 00:00:00", std::source_location::current().line()),   // "%d/%m/%y"
        DateTestRecord("28.11.1967", "1967-Nov-28 00:00:00", std::source_location::current().line()), // "%d.%m.%Y"
        DateTestRecord("28.11.67", "2067-Nov-28 00:00:00", std::source_location::current().line()),   // "%d.%m.%y"
        DateTestRecord("28-11-1967", "1967-Nov-28 00:00:00", std::source_location::current().line()), // "%d-%m-%Y"
        DateTestRecord("28-11-67", "2067-Nov-28 00:00:00", std::source_location::current().line()),   // "%d-%m-%y"
        DateTestRecord("19671110", "1967-Nov-10 00:00:00", std::source_location::current().line()),   // "%Y%m%d"
        DateTestRecord("671110", "6711-Oct-01 00:00:00", std::source_location::current().line()),     // "%y%m%d"

        // test formats that might require leading zeros
        DateTestRecord(
            "November 3 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // American Format"%B %d %Y %H:%M:%S"
        DateTestRecord(
            "Nov 3 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // American Format"%b %d %Y %H:%M:%S"
        DateTestRecord(
            "November 3 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // American Format"%B %d %y %H:%M:%S"
        DateTestRecord(
            "Nov 3 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // American Format"%b %d %y %H:%M:%S"

        DateTestRecord(
            "3 November 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%d %B %Y %H:%M:%S"
        DateTestRecord(
            "3 Nov 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%d %b %Y %H:%M:%S"
        DateTestRecord(
            "3 November 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%d %B %y %H:%M:%S"
        DateTestRecord(
            "3 Nov 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%d %b %y %H:%M:%S"

        DateTestRecord(
            "Friday 3 November, 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %B, %Y %H:%M:%S"
        DateTestRecord(
            "Fri 3 November, 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %B, %Y %H:%M:%S"
        DateTestRecord(
            "Friday 3 Nov, 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %b, %Y %H:%M:%S"
        DateTestRecord(
            "Fri 3 Nov, 1967 12:34:56",
            "1967-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %b, %Y %H:%M:%S"
        DateTestRecord(
            "Friday 3 November, 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %B, %y %H:%M:%S"
        DateTestRecord(
            "Fri 3 November, 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %B, %y %H:%M:%S"
        DateTestRecord(
            "Friday 3 Nov, 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%A %d %b, %y %H:%M:%S"
        DateTestRecord(
            "Fri 3 Nov, 67 12:34:56",
            "2067-Nov-03 12:34:56",
            std::source_location::current().line()
        ), // "%a %d %b, %y %H:%M:%S"

        DateTestRecord(
            "3/28/1967 12:34:56",
            "1967-Mar-28 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord(
            "3/28/67 12:34:56",
            "2067-Mar-28 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%y %H:%M:%S"
        DateTestRecord(
            "10/3/1967 12:34:56",
            "1967-Oct-03 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord(
            "10/3/67 12:34:56",
            "2067-Oct-03 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%y %H:%M:%S"
        DateTestRecord(
            "9/3/1967 12:34:56",
            "1967-Sep-03 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%Y %H:%M:%S"
        DateTestRecord(
            "9/3/67 12:34:56",
            "2067-Sep-03 12:34:56",
            std::source_location::current().line()
        ), //  American Format"%m/%d/%y %H:%M:%S"

        DateTestRecord(
            "3/11/1967 12:34:56",
            "1967-Mar-11 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord(
            "3/11/67 12:34:56",
            "2067-Mar-11 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%y %H:%M:%S"
        DateTestRecord(
            "28/3/1967 12:34:56",
            "1967-Mar-28 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord(
            "28/3/67 12:34:56",
            "2067-Mar-28 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%y %H:%M:%S"
        DateTestRecord(
            "9/3/1967 12:34:56",
            "1967-Sep-03 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%Y %H:%M:%S"
        DateTestRecord(
            "9/3/67 12:34:56",
            "2067-Sep-03 12:34:56",
            std::source_location::current().line()
        ), // "%d/%m/%y %H:%M:%S"

        DateTestRecord(
            "3.11.1967 12:34:56",
            "1967-Mar-11 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord(
            "3.11.67 12:34:56",
            "2067-Mar-11 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%y %H:%M:%S"
        DateTestRecord(
            "28.3.1967 12:34:56",
            "1967-Mar-28 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord(
            "28.3.67 12:34:56",
            "2067-Mar-28 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%y %H:%M:%S"
        DateTestRecord(
            "9.3.1967 12:34:56",
            "1967-Sep-03 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%Y %H:%M:%S"
        DateTestRecord(
            "9.3.67 12:34:56",
            "2067-Sep-03 12:34:56",
            std::source_location::current().line()
        ), // "%d.%m.%y %H:%M:%S"

        DateTestRecord(
            "3-11-1967 12:34:56",
            "1967-Mar-11 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord(
            "3-11-67 12:34:56",
            "2067-Mar-11 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%y %H:%M:%S"
        DateTestRecord(
            "28-3-1967 12:34:56",
            "1967-Mar-28 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord(
            "28-3-67 12:34:56",
            "2067-Mar-28 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%y %H:%M:%S"
        DateTestRecord(
            "9-3-1967 12:34:56",
            "1967-Sep-03 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%Y %H:%M:%S"
        DateTestRecord(
            "9-3-67 12:34:56",
            "2067-Sep-03 12:34:56",
            std::source_location::current().line()
        ), // "%d-%m-%y %H:%M:%S"
    };
    // clang-format off
    for (auto & result: scanResults)
    {
        ASSERT_TRUE(result.correctResult());
    }
}

/*
 * File Name:   anyutil.cc
 * Description: std::any utility functions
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

// #define DO_TRACE_
#include <compare>
#include <dkyb/stringutil.h>
#include <dkyb/traceutil.h>

using namespace util;

namespace util
{
using namespace std;
int const Var::xalloc_index = ios_base::xalloc();

namespace detail
{
template <typename T_>
bool tryCompareVar(Var const &lhs, Var const &rhs, std::strong_ordering &order)
{
    if (!isA<T_>(lhs))
    {
        return false;
    }

    try
    {
        auto const &l = lhs.get<T_>();
        auto const &r = rhs.get<T_>();

        if (l < r)
        {
            order = std::strong_ordering::less;
        }
        else if (l > r)
        {
            order = std::strong_ordering::greater;
        }
        else
        {
            order = std::strong_ordering::equal;
        }

        return true;
    }
    catch (cast_error const &)
    {
        return false;
    }
}
} // namespace detail

Var::Var()
    : value_(std::any())
{
}

Var::Var(VarBool const &v)
    : value_(v)
{
}

Var::Var(VarChar const &v)
    : value_(v)
{
}

Var::Var(VarInt const &v)
    : value_(v)
{
}

Var::Var(VarUInt const &v)
    : value_(v)
{
}

Var::Var(VarFloat const &v)
    : value_(v)
{
}

Var::Var(VarDate const &v)
    : value_(v)
{
}

Var::Var(VarString const &v)
    : value_(v)
{
}

Var::Var(Var &&rhs) noexcept
    : value_(std::move(rhs.value_))
{
}

Var &Var::operator=(Var &&rhs) noexcept
{
    value_ = std::move(rhs.value_);

    return (*this);
}

type_info const &Var::type() const
{
    return (value_.type());
}

bool Var::empty() const
{
    return (!value_.has_value());
}

Var &Var::swap(Var &rhs)
{
    value_.swap(rhs.value_);

    return (*this);
}

std::any Var::value() const
{
    return (value_);
}

bool Var::contains(Var const &val) const
{
    bool reval =
        (containsT<VarChar>(*this, val) || containsT<VarInt>(*this, val) || containsT<VarUInt>(*this, val) ||
         containsT<VarFloat>(*this, val) || containsT<VarDate>(*this, val) || (*this == val));

    return (reval);
}

std::strong_ordering operator<=>(Var const &lhs, Var const &rhs)
{
    std::strong_ordering order = std::strong_ordering::equal;

    using detail::tryCompareVar;

    if (tryCompareVar<VarBool>(lhs, rhs, order)) return order;
    if (tryCompareVar<VarChar>(lhs, rhs, order)) return order;
    if (tryCompareVar<VarInt>(lhs, rhs, order)) return order;
    if (tryCompareVar<VarUInt>(lhs, rhs, order)) return order;
    if (tryCompareVar<VarFloat>(lhs, rhs, order)) return order;
    if (tryCompareVar<VarDate>(lhs, rhs, order)) return order;
    if (tryCompareVar<VarString>(lhs, rhs, order)) return order;

    if (isA<VAR_BOOL_INTERVAL>(lhs))
    {
        if (equalT<VAR_BOOL_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::equal;
        }
        if (lessT<VAR_BOOL_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::less;
        }
        if (greaterT<VAR_BOOL_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::greater;
        }
    }
    if (isA<VarCharInterval>(lhs))
    {
        if (equalT<VarCharInterval>(lhs, rhs))
        {
            return std::strong_ordering::equal;
        }
        if (lessT<VarCharInterval>(lhs, rhs))
        {
            return std::strong_ordering::less;
        }
        if (greaterT<VarCharInterval>(lhs, rhs))
        {
            return std::strong_ordering::greater;
        }
    }
    if (isA<VAR_INT_INTERVAL>(lhs))
    {
        if (equalT<VAR_INT_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::equal;
        }
        if (lessT<VAR_INT_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::less;
        }
        if (greaterT<VAR_INT_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::greater;
        }
    }
    if (isA<VarUIntInterval>(lhs))
    {
        if (equalT<VarUIntInterval>(lhs, rhs))
        {
            return std::strong_ordering::equal;
        }
        if (lessT<VarUIntInterval>(lhs, rhs))
        {
            return std::strong_ordering::less;
        }
        if (greaterT<VarUIntInterval>(lhs, rhs))
        {
            return std::strong_ordering::greater;
        }
    }
    if (isA<VAR_DATE_INTERVAL>(lhs))
    {
        if (equalT<VAR_DATE_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::equal;
        }
        if (lessT<VAR_DATE_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::less;
        }
        if (greaterT<VAR_DATE_INTERVAL>(lhs, rhs))
        {
            return std::strong_ordering::greater;
        }
    }
    if (isA<VarFloatInterval>(lhs))
    {
        if (equalT<VarFloatInterval>(lhs, rhs))
        {
            return std::strong_ordering::equal;
        }
        if (lessT<VarFloatInterval>(lhs, rhs))
        {
            return std::strong_ordering::less;
        }
        if (greaterT<VarFloatInterval>(lhs, rhs))
        {
            return std::strong_ordering::greater;
        }
    }

    return (toString(lhs) <=> toString(rhs));
}

bool operator==(Var const &lhs, Var const &rhs)
{
    return (lhs <=> rhs) == 0;
}

bool Less::leftMatchesRight(Var const &lhs, Var const &rhs) const
{
    return (lhs <=> rhs) < 0;
}

string Less::desc(Var const &v) const
{
    stringstream ss;

    ss << "<" << v;

    return (ss.str());
}

bool Equals::leftMatchesRight(Var const &lhs, Var const &rhs) const
{
    return (lhs == rhs);
}

string Equals::desc(Var const &v) const
{
    stringstream ss;

    ss << "==" << v;

    return (ss.str());
}

bool LessEqual::leftMatchesRight(Var const &lhs, Var const &rhs) const
{
    return (lhs <=> rhs) <= 0;
}

string LessEqual::desc(Var const &v) const
{
    stringstream ss;

    ss << "<=" << v;

    return (ss.str());
}

bool Greater::leftMatchesRight(Var const &lhs, Var const &rhs) const
{
    return (lhs <=> rhs) > 0;
}

string Greater::desc(Var const &v) const
{
    stringstream ss;

    ss << ">" << v;

    return (ss.str());
}

bool GreaterEqual::leftMatchesRight(Var const &lhs, Var const &rhs) const
{
    return (lhs <=> rhs) >= 0;
}

string GreaterEqual::desc(Var const &v) const
{
    stringstream ss;

    ss << ">=" << v;

    return (ss.str());
}

bool IsElementOf::leftMatchesRight(Var const &elem, Var const &itvl) const
{
    return (itvl.contains(elem));
}

string IsElementOf::desc(Var const &itvl) const
{
    stringstream ss;

    ss << " in " << itvl;

    return (ss.str());
}

bool PlaceHolderOp::leftMatchesRight(Var const &elem, Var const &itvl) const
{
    return (false);
}

string PlaceHolderOp::desc(Var const &itvl) const
{
    stringstream ss;

    ss << " <<NO_MATCH>> " << itvl;

    return (ss.str());
}
}; // namespace util

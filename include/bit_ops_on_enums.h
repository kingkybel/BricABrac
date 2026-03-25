
/*
 * File Name:   bit_ops_on_enums.h
 * Description: Bit operations on enums
 *
 * Copyright (C) 2026 Dieter J Kybelksties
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
 * @date: 2026-03-25
 * @author: Dieter J Kybelksties
 */

#ifndef NS_UTIL_BIT_CONVERTER_H_INCLUDED
#define NS_UTIL_BIT_CONVERTER_H_INCLUDED

#include <concepts>
#include <type_traits>
#include <utility>

namespace util
{
namespace detail
{
template <typename T> constexpr auto to_integral(T value) noexcept
{
    if constexpr (std::is_enum_v<T>)
    {
        return std::to_underlying(value);
    }
    else
    {
        return value;
    }
}
} // namespace detail

template <typename T1_, typename T2_ = T1_> inline bool bitIsSet(T1_ const &v, T2_ const &flag)
{
    auto value = detail::to_integral(v);
    auto bits  = detail::to_integral(flag);
    static_assert(std::integral<decltype(value)>);
    static_assert(std::integral<decltype(bits)>);
    return (value & bits) == bits;
}

template <typename T1_, typename T2_ = T1_>
inline void setBits(T1_ &v, T2_ const &flag)
requires std::integral<T1_>
{
    auto bits = detail::to_integral(flag);
    static_assert(std::integral<decltype(bits)>);
    v |= static_cast<T1_>(bits);
}

template <typename T1_, typename T2_ = T1_>
inline void setComplementBits(T1_ &v, T2_ const &flag)
requires std::integral<T1_>
{
    auto bits = detail::to_integral(flag);
    static_assert(std::integral<decltype(bits)>);
    v &= static_cast<T1_>(bits);
}

} // namespace util

#endif // NS_UTIL_BIT_CONVERTER_H_INCLUDED

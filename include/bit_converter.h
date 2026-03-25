/*
 * File Name:   bit_converter.h
 * Description: Utility to access bits and bytes of arbitrary objects.
 *
 * Copyright (C) 2023 Dieter J Kybelksties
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

#ifndef NS_UTIL_BIT_CONVERTER_H_INCLUDED
#define NS_UTIL_BIT_CONVERTER_H_INCLUDED

#include <algorithm>
#include <bitset>
#include <cstdint>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <limits.h>
#include <utility>

namespace util
{
/**
 * @brief a struct to convert any binary object into its bit-pattern
 *
 * @tparam T_ type of the object to convert
 */
template <typename T_> union bit_converter
{
    using DataType                           = T_;
    static constexpr long long BYTES_IN_DATA = (sizeof(DataType) / sizeof(std::byte));
    static constexpr long long BITS_IN_DATA  = BYTES_IN_DATA << 3;

    DataType                             data_;
    std::array<std::byte, BYTES_IN_DATA> bytes{};

    /**
     * @brief Construct a new bit converter object.
     * If T_ does not have a default constructor then parameter data has to be provided.
     *
     * @param data object to convert
     */
    bit_converter(DataType data = T_{}) // NOSONAR S1709: want to allow implicit conversion
        : data_(data)
    {
    }

    /**
     * @brief Convert from a homogenous initializer list of type ElType_. If the total memory of all objects in the
     * initList exceeds the total memory of the bit converter, then throw a std::length_error
     *
     * @tparam ElType_ type of elements of the  initializer list
     * @param initList the initializer list. all elements need to be of type ElType_
     * @return bit_converter the converter object
     * @throw std::length_error
     */
    template <typename ElType_> static bit_converter from(std::initializer_list<ElType_> initList)
    {
        bit_converter reval;
        size_t const  numOfBytes = initList.size() * sizeof(ElType_);
        if (numOfBytes > BYTES_IN_DATA)
        {
            throw std::length_error("Total size of bytes of given arguments exceeeds actual size of bit_converter");
        }

        union BytesOfEl
        {
            ElType_                                el;
            std::array<std::byte, sizeof(ElType_)> bytes{};
        };

        size_t i{0UL};
        size_t byteNum{0UL};
        for (auto v: initList)
        {
            BytesOfEl b{v};
            for (size_t j = 0UL; j < sizeof(ElType_); j++)
            {
                byteNum        = i * sizeof(ElType_) + j;
                reval[byteNum] = (byteNum < numOfBytes) ? b.bytes[j] : std::byte{0};
            }
            i++;
        }

        while (byteNum < BYTES_IN_DATA)
        {
            reval[byteNum++] = std::byte{0};
        }

        return reval;
    }

    /**
     * @brief cast operator to the DataType
     *
     * @return DataType this cast to the DataType
     */
    operator DataType() // NOSONAR S1709: want to allow implicit conversion
    {
        return data_;
    }

    /**
     * @brief convert to a bitset
     *
     * @tparam NumberOfBits_ number of bits of the object
     * @param StartBit_ bit where to start the conversion
     * @return std::bitset<NumberOfBits_> the bitset
     */
    template <long long NumberOfBits_ = BITS_IN_DATA>
    std::bitset<NumberOfBits_> asBitset(long long StartBit_ = 0LL) const
    {
        static_assert(NumberOfBits_ > 0, "Number of requested bits needs to be greater than 0.");
        std::bitset<BITS_IN_DATA> allbits(0ULL);

        for (size_t ullCount = BYTES_IN_DATA; ullCount > 0; ullCount--)
        {
            allbits <<= CHAR_BIT;
            allbits |= std::bitset<BITS_IN_DATA>(std::to_underlying(bytes[ullCount - 1]));
        }

        std::bitset<NumberOfBits_> reval;

        for (long long i = 0; i < NumberOfBits_; i++)
        {
            long long allIdx = (i + StartBit_);
            if (allIdx >= 0LL && allIdx < BITS_IN_DATA)
            {
                reval[i] = allbits[allIdx];
            }
        }

        return reval;
    }

    /**
     * @brief Rotate the bits of the object
     *
     * @param bitsToShift number of positions to shift, negative numbers mean shift to left
     */
    void rotate(long long bitsToShift)
    {
        if (bitsToShift != 0LL)
        {
            std::bitset<BITS_IN_DATA> allBits = asBitset();
            bool                      toLeft  = (bitsToShift < 0);

            bitsToShift %= BITS_IN_DATA;

            for (long long shiftCount = 0; shiftCount < std::abs(bitsToShift); shiftCount++)
            {
                bool extremeIsSet = toLeft ? allBits[BITS_IN_DATA - 1] : allBits[0];
                if (toLeft)
                {
                    allBits <<= 1;
                    allBits.set(0, extremeIsSet);
                }
                else
                {
                    allBits >>= 1;
                    allBits.set(BITS_IN_DATA - 1, extremeIsSet);
                }
            }

            static constexpr std::bitset<BITS_IN_DATA> mask = (static_cast<unsigned long long>(-1));

            for (size_t ullCount = 0; ullCount < BITS_IN_DATA; ullCount++)
            {
                setBit(ullCount, allBits[ullCount]);
            }
        }
    }

    /**
     * @brief Get a byte from the object.
     * Subscripts raise a supscript error.
     *
     * @param n number of the byte
     * @return uint8_t& the byte
     */
    std::byte& operator[](long long n)
    {
        if (n >= 0LL && n < BYTES_IN_DATA)
        {
            return (bytes[n]);
        }
        if (n < 0LL)
        {
            throw std::underflow_error(
                std::format("subscript error in bit_converter::operator []): negative subscript {}", n)
            );
        }

        throw std::overflow_error(
            std::format("subscript error in bit_converter::operator []): subscript out of bounds {}", n)
        );
    }

    /**
     * @brief Get a byte from the object
     *
     * @param n number of the byte
     * @return uint8_t the byte
     */
    std::byte getByte(long long n) const
    {
        return ((n >= 0LL && n < BYTES_IN_DATA) ? bytes[n] : std::byte{0});
    }

    /**
     * @brief Set a byte in the object
     * Subscripts raise a supscript error.
     *
     * @param n number of the byte
     * @param val the new byte for position n
     */
    void setByte(long long n, std::byte val)
    {
        if (n >= 0LL && n < BYTES_IN_DATA)
        {
            bytes[n] = val;
        }
    }

    /**
     * @brief Get the bit value at bitIndex
     *
     * @param bitIndex index of the bit
     * @return true, if bit at the index is set, false otherwise
     */
    bool getBit(long long bitIndex) const
    {
        long long byteIdx = bitIndex / 8;

        auto mask = std::byte{1 << (bitIndex % 8)};

        return ((bytes[byteIdx] & mask) == mask);
    }

    /**
     * @brief Set the bit at bitIntex
     *
     * @param bitIndex index of the bit
     * @param b new bit value
     */
    void setBit(long long bitIndex, bool b = true)
    {
        long long byteIdx = bitIndex >> 3;
        auto      mask    = std::byte{1 << (bitIndex % 8)};

        if (b == true)
        {
            bytes[byteIdx] |= mask;
        }
        else
        {
            bytes[byteIdx] &= ~mask;
        }
    }
};
}; // namespace util

#endif // NS_UTIL_BIT_CONVERTER_H_INCLUDED

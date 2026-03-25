/*
 * File Name:   csvutil.cc
 * Description: comma separated value utility functions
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

#include "csvutil.h"

#include "bit_ops_on_enums.h"

#include <cctype>
#include <functional>
#include <dkyb/ci_string.h>
#include <ranges>
#include <utility>

using namespace std;
using namespace boost;
using namespace posix_time;
using namespace gregorian;

namespace util
{
int const CSVAnalyzer::xalloc_index = ios_base::xalloc();

std::string const CSV_COLUMN_TYPE_BOOL        = "bool";
std::string const CSV_COLUMN_TYPE_CHAR        = "char";
std::string const CSV_COLUMN_TYPE_INT         = "int";
std::string const CSV_COLUMN_TYPE_UINT        = "uint";
std::string const CSV_COLUMN_TYPE_FLOAT       = "float";
std::string const CSV_COLUMN_TYPE_STRING      = "string";
std::string const CSV_COLUMN_TYPE_DATE        = "date";
std::string const CSV_COLUMN_TYPE_GAUSSIAN    = "gaussian";
std::string const CSV_COLUMN_TYPE_EXPONENTIAL = "exponential";

using ci_alias_map_t =
    std::unordered_map<ci_string, std::string, std::hash<ci_string>, std::equal_to<>>;

ci_alias_map_t typeAliases()
{
    ci_alias_map_t reval;
    reval["b"] = reval["bool"] = reval["boolean"] = reval["truefalse"] = reval[typeid(VarBool).name()] = "bool";
    reval["c"] = reval["char"] = reval["character"] = reval["letter"] = reval[typeid(VarChar).name()] = "char";
    reval["i"] = reval["int"] = reval["integer"] = reval[typeid(VarInt).name()] = "int";
    reval["u"] = reval["uint"] = reval["unsigned"] = reval["unsigned int"] = reval["ordinal"] =
        reval[typeid(VarUInt).name()]                                      = "uint";
    reval["f"] = reval["float"] = reval["floating point"] = reval["real"] = reval[typeid(VarFloat).name()] = "float";
    reval["d"] = reval["date"] = reval[typeid(VarDate).name()] = "date";
    reval["s"] = reval["string"] = reval["text"] = reval[typeid(VarString).name()] = "string";
    reval["e"] = reval["exp"] = reval["exponential"] = "exponential";
    reval["g"] = reval["gauss"] = reval["gaussian"] = reval["normal"] = reval["bell"] = "gaussian";

    return reval;
}

ci_alias_map_t aliasMap = typeAliases();

CSVAnalyzer::CSVAnalyzer(string const &headerStr, string const &typeStr, string outSeparator)
    : outSeparator_(std::move(outSeparator))
{
    if (!headerStr.empty())
    {
        setHeaders(headerStr, false);
    }

    if (!typeStr.empty())
    {
        setTypes(typeStr);
    }
}

CSVAnalyzer &CSVAnalyzer::operator<<(rowInputType rowType)
{
    inpType_ = rowType;

    return *this;
}

bool CSVAnalyzer::splitLine(string const &str, vector<string> &result, string const &inSeparator)
{
    result = splitIntoVector(str, inSeparator);

    for (std::string &subStr: result)
    {
        util::trim(subStr, " \t\n\r");
    }

    return !result.empty();
}

bool CSVAnalyzer::setHeaders(string const &headerString, bool replaceHeaders, string const &inSeparator)
{
    vector<string> headers;

    if (!splitLine(headerString, headers, inSeparator))
    {
        cout << "error reading headers" << endl;
    }

    if (replaceHeaders)
    {
        data_.resize(0);
    }

    if (data_.size() == 0 || data_[0].size() < 2)
    {
        data_.resize(0);

        COLUMN_TYPE newColumn(1);

        std::ranges::for_each(std::views::iota(0UL, headers.size()), [&](size_t) { data_.emplace_back(newColumn); });
    }

    data_.resize(headers.size());

    for (size_t i = 0; i < headers.size(); i++)
    {
        data_[i][0]              = headers[i];
        headerIndex_[headers[i]] = i;
    }

    return true;
}

bool CSVAnalyzer::resolveTypeAlias(string &type)
{
    auto found = aliasMap.find(ci_string(type.c_str()));
    bool reval = false;

    if (found != aliasMap.end())
    {
        type  = found->second;
        reval = true;
    }

    return reval;
}

bool CSVAnalyzer::setTypes(string const &typeString, string const &inSeparator)
{
    vector<string> types;

    if (!splitLine(typeString, types, inSeparator))
    {
        cout << "error reading headers" << endl;
    }

    for (auto &type: types)
    {
        resolveTypeAlias(type);
    }

    if (!typesPresent())
    {
        for (size_t i = 0; i < columns(); i++)
        {
            data_[i].resize(2);
        }
    }

    if (types.size() > data_.size())
    {
        COLUMN_TYPE newColumn(min(data_[0].size(), 2UL));

        while (types.size() > data_.size())
        {
            newColumn[0] = scanAs<string>("Column" + toString(data_.size() + 1));
            data_.push_back(newColumn);
        }
    }

    for (size_t i = 0; i < types.size(); i++)
    {
        string originalType = toString(data_[i][1]);

        if (originalType != types[i])
        {
            data_[i][1] = types[i];

            for (size_t row = 0; row < lines(); row++)
            {
                convert(i, row, types[i]);
            }
        }
    }

    return true;
}

string CSVAnalyzer::guessType(string const &stringVal)
{
    if (stringVal == "0" || stringVal == "1")
    {
        return CSV_COLUMN_TYPE_INT;
    }

    if (stringVal.size() == 1 && !std::isdigit(static_cast<unsigned char>(stringVal[0])))
    {
        return CSV_COLUMN_TYPE_CHAR;
    }

    if (stringVal.empty())
    {
        return CSV_COLUMN_TYPE_STRING;
    }

    util::NumberClass const numClass = classifyNumberString(stringVal);
    if (numClass == util::NumberClass::NONE && valid(scanAs<VarDate>(stringVal)))
    {
        return CSV_COLUMN_TYPE_DATE;
    }

    using enum util::NumberClass;
    switch (numClass)
    {
        case INT:
            return CSV_COLUMN_TYPE_INT;
        case UINT:
            return CSV_COLUMN_TYPE_UINT;
        case FLOAT:
            return CSV_COLUMN_TYPE_FLOAT;
        default:
            break;
    }

    if (bool dummy; scanBoolString(stringVal, dummy))
    {
        return CSV_COLUMN_TYPE_BOOL;
    }

    return stringVal.size() == 1 ? CSV_COLUMN_TYPE_CHAR : CSV_COLUMN_TYPE_STRING;
}

bool CSVAnalyzer::createDefaultHeader(vector<string> const &values)
{
    string header = "";

    for (size_t i = 0; i < values.size(); i++)
    {
        header += "Column" + toString(i) + (i == values.size() - 1 ? "" : ",");
    }

    return setHeaders(header);
}

bool CSVAnalyzer::createTypesFromValues(vector<string> const &values)
{
    string types = "";

    for (size_t i = 0; i < values.size(); i++)
    {
        types += guessType(values[i]) + (i == values.size() - 1 ? "" : ",");
    }

    return setTypes(types);
}

bool CSVAnalyzer::setValues(string const &valueString, bool preserveRows, string const &inSeparator)
{
    vector<string> values;

    if (!splitLine(valueString, values, inSeparator))
    {
        cout << "error reading values" << endl;
    }

    // if we read in the first row without having a header or type row
    // create a default set
    if (!headerPresent())
    {
        createDefaultHeader(values);
    }

    if (!typesPresent())
    {
        createTypesFromValues(values);
    }

    if (!preserveRows)
    {
        // resize all columns to just the headers and types
        for (size_t i = 0; i < columns(); i++)
        {
            data_[i].resize(2);
        }
    }

    if (values.size() < data_.size())
    {
        COLUMN_TYPE newColumn(min(data_[0].size(), 2UL));

        newColumn[1] = scanAs<string>(scanAs<string>(CSV_COLUMN_TYPE_STRING));

        while (values.size() > data_.size())
        {
            newColumn[0] = scanAs<string>("Column" + toString(data_.size() + 1));
            data_.push_back(newColumn);
        }
    }

    for (size_t i = 0; i < values.size(); i++)
    {
        string tp = toString(data_[i][1]);
        if (tp == CSV_COLUMN_TYPE_BOOL)
        {
            data_[i].push_back(scanAs<VarBool>(values[i]));
        }
        else if (tp == CSV_COLUMN_TYPE_CHAR)
        {
            data_[i].push_back(scanAs<VarChar>(values[i]));
        }
        else if (tp == CSV_COLUMN_TYPE_INT)
        {
            data_[i].push_back(scanAs<VarInt>(values[i]));
        }
        else if (tp == CSV_COLUMN_TYPE_UINT)
        {
            data_[i].push_back(scanAs<VarUInt>(values[i]));
        }
        else if (tp == CSV_COLUMN_TYPE_FLOAT || tp == CSV_COLUMN_TYPE_GAUSSIAN || tp == CSV_COLUMN_TYPE_EXPONENTIAL)
        {
            data_[i].push_back(scanAs<VarFloat>(values[i]));
        }
        else if (tp == CSV_COLUMN_TYPE_STRING)
        {
            data_[i].push_back(scanAs<VarString>(values[i]));
        }
        else if (tp == CSV_COLUMN_TYPE_DATE)
        {
            data_[i].push_back(scanAs<VarDate>(values[i]));
        }
    }

    return true;
}

bool CSVAnalyzer::headerPresent() const
{
    return (data_.size() > 0) && (data_[0].size() > 0);
}

bool CSVAnalyzer::typesPresent() const
{
    return (data_.size() > 0) && (data_[0].size() > 1);
}

size_t CSVAnalyzer::columns() const
{
    return data_.size();
}

size_t CSVAnalyzer::lines() const
{
    if (0 == columns())
    {
        return 0;
    }
    return data_[0].size() > 2 ? data_[0].size() - 2 : 0;
}

string CSVAnalyzer::header(size_t col) const
{
    return headerPresent() ? toString(data_[col][0]) : "";
}

string CSVAnalyzer::type(size_t col) const
{
    return typesPresent() ? toString(data_[col][1]) : "";
}

void CSVAnalyzer::appendColumn(string const &header, string const &tp, Var const &defaultValue)
{
    COLUMN_TYPE col;

    col.resize(columns() > 0 ? data_[0].size() : 2, defaultValue);
    col[0] = header;

    string ltp = tp;

    resolveTypeAlias(ltp);
    col[1] = ltp;
    data_.push_back(col);
}

Var CSVAnalyzer::getVar(size_t column, size_t index) const
{
    if (column >= columns())
    {
        throw index_error(index_error::idx_type::col, column, columns() - 1);
    }

    if (index >= lines())
    {
        throw index_error(index_error::idx_type::row, index, lines() - 1);
    }

    return data_[column][index + 2];
}

Var CSVAnalyzer::getVar(string const &header, size_t index) const
{
    auto found = headerIndex_.find(header);

    if (found == headerIndex_.end())
    {
        throw index_error(header);
    }

    size_t column = found->second;

    return getVar(column, index);
}

vector<VarFloat> CSVAnalyzer::getFloatVector(size_t column) const
{
    vector<VarFloat> reval;

    if (lines() == 0)
    {
        return reval;
    }

    if (type(column) != CSV_COLUMN_TYPE_FLOAT)
    {
        throw column_type_error(column, CSV_COLUMN_TYPE_FLOAT, type(column));
    }

    for (size_t i = 2; i < data_[column].size(); i++)
    {
        reval.push_back(toNative<VarFloat>(data_[column][i]));
    }

    return reval;
}

vector<VarFloat> CSVAnalyzer::getFloatVector(std::string const &header) const
{
    auto found = headerIndex_.find(header);

    if (found == headerIndex_.end())
    {
        throw index_error(header);
    }

    return getFloatVector(found->second);
}

CSVAnalyzer::COLUMN_RANGE CSVAnalyzer::getRange(size_t column) const
{
    COLUMN_RANGE reval;

    if (column < columns())
    {
        for (size_t i = 0; i < lines(); i++)
        {
            reval.insert(data_[column][i]);
        }
    }

    return reval;
}

CSVAnalyzer::COLUMN_TYPE_ITER CSVAnalyzer::begin(size_t column)
{
    if (column >= columns())
    {
        throw index_error(index_error::idx_type::col, column, columns() - 1);
    }

    return data_[column].begin();
}

CSVAnalyzer::COLUMN_TYPE_ITER CSVAnalyzer::end(size_t column)
{
    if (column >= columns())
    {
        throw index_error(index_error::idx_type::col, column, columns() - 1);
    }

    return data_[column].end();
}

CSVAnalyzer::COLUMN_TYPE_ITER CSVAnalyzer::begin(string const &header)
{
    auto found = headerIndex_.find(header);

    if (found == headerIndex_.end())
    {
        throw index_error(header);
    }

    return begin(found->second);
}

CSVAnalyzer::COLUMN_TYPE_ITER CSVAnalyzer::end(string const &header)
{
    auto found = headerIndex_.find(header);

    if (found == headerIndex_.end())
    {
        throw index_error(header);
    }

    return end(found->second);
}

CSVAnalyzer CSVAnalyzer::getSub(vector<string> const &headers) const
{
    CSVAnalyzer reval;
    size_t      index = 0;

    for (auto const &header: headers)
    {
        auto found = headerIndex_.find(header);

        if (found != headerIndex_.end())
        {
            reval.data_.push_back(data_[found->second]);
            reval.headerIndex_[header] = index++;
        }
    }

    return reval;
}

CSVAnalyzer CSVAnalyzer::getSub(std::initializer_list<string> iniList) const
{
    vector<string> v;

    for (auto const &header: iniList)
    {
        v.emplace_back(header);
    }

    return getSub(v);
}

CSVAnalyzer CSVAnalyzer::getSub(vector<size_t> const &columns) const
{
    CSVAnalyzer reval;
    size_t      index = 0;
    for (auto const &col: columns)
    {
        reval.data_.emplace_back(data_[col]);
        reval.headerIndex_[header(col)] = index++;
    }

    return reval;
}

CSVAnalyzer CSVAnalyzer::getSub(std::initializer_list<size_t> iniList) const
{
    vector<size_t> v;

    for (auto col: iniList)
    {
        v.emplace_back(col);
    }

    return getSub(v);
}

bool CSVAnalyzer::write(string const &filename, string const &outDelimiter, fileFormatType tp)
{
    bool     reval = false;
    ofstream ofs(filename.c_str());

    if (!ofs.is_open())
    {
        throw fileopen_error(filename);
    }

    string str;

    if (bitIsSet(tp, fileFormatType::hasHeader))
    {
        for (size_t i = 0; i < columns(); i++)
        {
            ofs << toString(data_[i][0]) << (i == columns() - 1 ? "" : outDelimiter);
        }
        ofs << endl;
    }

    if (bitIsSet(tp, fileFormatType::hasType))
    {
        for (size_t i = 0; i < columns(); i++)
        {
            ofs << toString(data_[i][1]) << (i == columns() - 1 ? "" : outDelimiter);
        }
        ofs << endl;
    }

    for (size_t row = 2; row < data_[0].size(); row++)
    {
        for (size_t i = 0; i < columns(); i++)
        {
            ofs << toString(data_[i][row]) << (i == columns() - 1 ? "" : outDelimiter);
        }
        ofs << endl;
    }

    return reval;
}

bool CSVAnalyzer::read(string const &filename, string const &inDelimiter, fileFormatType tp)
{
    bool reval = false;

    data_.resize(0);

    ifstream ifs(filename.c_str());

    if (!ifs.is_open())
    {
        throw fileopen_error(filename);
    }

    string str;

    if (bitIsSet(tp, fileFormatType::hasHeader))
    {
        getline(ifs, str);
        setHeaders(str, true, inDelimiter);
    }

    if (bitIsSet(tp, fileFormatType::hasType))
    {
        getline(ifs, str);
        setTypes(str, inDelimiter);
    }

    while (getline(ifs, str) && !str.empty())
    {
        setValues(str, true, inDelimiter);
    }

    return reval;
}

bool CSVAnalyzer::empty() const
{
    return lines() == 0;
}

CSVAnalyzer &CSVAnalyzer::operator<<(string const &row)
{
    using enum rowInputType;
    if (inpType_ == initial)
    {
        inpType_ = newData;
    }

    if (inpType_ == newData)
    {
        setValues(row, false);
        inpType_ = appendData;
    }
    else if (inpType_ == appendData)
    {
        setValues(row, true);
    }
    else if (inpType_ == newHeader)
    {
        setHeaders(row, true);
    }
    else if (inpType_ == replaceHeader)
    {
        setHeaders(row, false);
    }
    else if (inpType_ == newType)
    {
        setTypes(row);
    }

    return (*this);
}

void CSVAnalyzer::convert(size_t col, size_t row, string const &tp)
{
    string value = toString(getVar(col, row));

    if (tp == CSV_COLUMN_TYPE_BOOL)
    {
        data_[col][row + 2] = scanAs<VarBool>(value);
    }
    else if (tp == CSV_COLUMN_TYPE_CHAR)
    {
        data_[col][row + 2] = scanAs<VarChar>(value);
    }
    else if (tp == CSV_COLUMN_TYPE_INT)
    {
        data_[col][row + 2] = scanAs<VarInt>(value);
    }
    else if (tp == CSV_COLUMN_TYPE_UINT)
    {
        data_[col][row + 2] = scanAs<VarUInt>(value);
    }
    else if (tp == CSV_COLUMN_TYPE_FLOAT || tp == CSV_COLUMN_TYPE_GAUSSIAN || tp == CSV_COLUMN_TYPE_EXPONENTIAL)
    {
        data_[col][row + 2] = scanAs<VarFloat>(value);
    }
    else if (tp == CSV_COLUMN_TYPE_STRING)
    {
        data_[col][row + 2] = scanAs<VarString>(value);
    }
    else if (tp == CSV_COLUMN_TYPE_DATE)
    {
        data_[col][row + 2] = scanAs<VarDate>(value);
    }
}

bool CSVAnalyzer::eraseColumn(size_t col)
{
    if (col >= columns())
    {
        return false;
    }

    data_.erase(data_.begin() + col);

    return true;
}

bool CSVAnalyzer::eraseColumn(string const &header)
{
    auto found = headerIndex_.find(header);

    if (found == headerIndex_.end())
    {
        return false;
    }

    return eraseColumn(found->second);
}

ostream &operator<<(ostream &os, CSVAnalyzer::verbosityType vt)
{
    os.iword(CSVAnalyzer::xalloc_index) = std::to_underlying(vt);

    return os;
}

ostream &operator<<(ostream &os, CSVAnalyzer const &csv)
{
    auto vt = static_cast<CSVAnalyzer::verbosityType>(os.iword(CSVAnalyzer::xalloc_index));

    using enum CSVAnalyzer::verbosityType;
    if (vt == displayNone)
    {
        return os;
    }

    if (bitIsSet(vt, displayType))
    {
        for (size_t i = 0; i < csv.columns(); i++)
        {
            os << util::toString(csv.data_[i][0]) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
        }

        os << endl;
    }

    vector<string> types;

    if (bitIsSet(vt, displayType))
    {
        for (size_t i = 0; i < csv.columns(); i++)
        {
            types.push_back(util::toString(csv.data_[i][1]));
            os << types[i] << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
        }

        os << endl;
    }

    if (bitIsSet(vt, displayData))
    {
        for (size_t j = 0; j < csv.lines(); j++)
        {
            for (size_t i = 0; i < csv.columns(); i++)
            {
                if (types[i] == CSV_COLUMN_TYPE_BOOL)
                {
                    os << toNative<VarBool>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
                else if (types[i] == CSV_COLUMN_TYPE_CHAR)
                {
                    os << toNative<VarChar>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
                else if (types[i] == CSV_COLUMN_TYPE_INT)
                {
                    os << toNative<VarInt>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
                else if (types[i] == CSV_COLUMN_TYPE_UINT)
                {
                    os << toNative<VarUInt>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
                else if (types[i] == CSV_COLUMN_TYPE_FLOAT || types[i] == CSV_COLUMN_TYPE_GAUSSIAN ||
                         types[i] == CSV_COLUMN_TYPE_EXPONENTIAL)
                {
                    os << toNative<VarFloat>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
                else if (types[i] == CSV_COLUMN_TYPE_DATE)
                {
                    os << toNative<VarDate>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
                else if (types[i] == CSV_COLUMN_TYPE_STRING)
                {
                    os << toNative<VarString>(csv.getVar(i, j)) << (i < csv.columns() - 1 ? csv.outSeparator_ : "");
                }
            }

            os << endl;
        }
    }

    return os;
}
}; // namespace util

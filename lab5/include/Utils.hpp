#pragma once

#include "MyString.h"
#include <format>
#include <iostream>
#include <limits>
#include <cmath>

struct TaxPayment
{
    String date;
    double amount = 0.0;

    bool operator==(const TaxPayment& other) const
    {
        return date == other.date && std::abs(amount - other.amount) < 1e-6;
    }

    bool operator!=(const TaxPayment& other) const
    {
        return !(*this == other);
    }
};

struct BorderCrossing
{
    String date;
    String country;

    bool operator==(const BorderCrossing& other) const
    {
        return date == other.date && country == other.country;
    }

    bool operator!=(const BorderCrossing& other) const
    {
        return !(*this == other);
    }
};

inline void clear_input_buffer(std::istream& is)
{
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

inline int read_int(std::istream& is, const char* text)
{
    std::cout << text;
    int val = 0;
    is >> val;
    clear_input_buffer(is);
    return val;
}

inline double read_double(std::istream& is, const char* text)
{
    std::cout << text;
    double val = 0.0;
    is >> val;
    clear_input_buffer(is);
    return val;
}

inline std::string format_tax(const TaxPayment& tp)
{
    return std::format("{}: {:.2f}", tp.date.get_str(), tp.amount);
}

inline std::string format_crossing(const BorderCrossing& bc)
{
    return std::format("{} - {}", bc.date.get_str(), bc.country.get_str());
}
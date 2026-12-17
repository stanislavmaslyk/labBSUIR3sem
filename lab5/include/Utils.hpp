#pragma once

#include "MyString.h"
#include <format>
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

inline std::string format_tax(const TaxPayment& tp)
{
    return std::format("{}: {:.2f}", tp.date.get_str(), tp.amount);
}

inline std::string format_crossing(const BorderCrossing& bc)
{
    return std::format("{} - {}", bc.date.get_str(), bc.country.get_str());
}
#pragma once

#include "Human.hpp"
#include <vector>

class Turist : virtual public Human
{
protected:
    String passportData;
    std::vector<BorderCrossing> borderCrossings;

public:
    Turist() = default;
    Turist(const String& first, const String& last, const String& patron, int year,
           const String& passport,
           const std::vector<BorderCrossing>& crossings = {});

    ~Turist() override = default;
    Turist(const Turist& other);
    Turist& operator=(const Turist& other);
    bool operator==(const Turist& other) const;
    bool operator!=(const Turist& other) const;

    String getPassportData() const;
    std::vector<BorderCrossing> getBorderCrossings() const;

    void setPassportData(const String& passport);
    void setBorderCrossings(const std::vector<BorderCrossing>& crossings);
    void addBorderCrossing(const String& date, const String& country);

    static std::string getTuristHeaderOnly();
    std::string getTuristRowPart(size_t i) const;

    static void printTableHeader(std::ostream& os);
    void printTableRows(std::ostream& os) const;

    void inputTuristData(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Turist& t);
    friend std::istream& operator>>(std::istream& is, Turist& t);
};
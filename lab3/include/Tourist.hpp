#pragma once

#include "Human.hpp"
#include <vector>

class Tourist : virtual public Human
{
protected:
    String passportData;
    std::vector<BorderCrossing> borderCrossings;

public:
    Tourist() = default;
    Tourist(const String& first, const String& last, const String& patron, int year,
            const String& passport,
            const std::vector<BorderCrossing>& crossings = {});

    ~Tourist() override = default;
    Tourist(const Tourist& other);
    Tourist& operator=(const Tourist& other);

    String getPassportData() const;
    std::vector<BorderCrossing> getBorderCrossings() const;

    void setPassportData(const String& passport);
    void setBorderCrossings(const std::vector<BorderCrossing>& crossings);
    void addBorderCrossing(const String& date, const String& country);

    static std::string getTouristHeaderOnly();
    std::string getTouristRowPart(size_t i) const;
    void inputTouristData(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Tourist& t);
    friend std::istream& operator>>(std::istream& is, Tourist& t);
};
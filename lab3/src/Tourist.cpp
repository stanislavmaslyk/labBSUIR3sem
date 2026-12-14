#include "Tourist.hpp"

Tourist::Tourist(const String& first, const String& last, const String& patron, int year,
                 const String& passport,
                 const std::vector<BorderCrossing>& crossings)
    : Human(first, last, patron, year)
    , passportData(passport)
    , borderCrossings(crossings)
{
}

Tourist::Tourist(const Tourist& other)
    : Human(other)
    , passportData(other.passportData)
    , borderCrossings(other.borderCrossings)
{
}

Tourist& Tourist::operator=(const Tourist& other)
{
    if (this != &other)
    {
        Human::operator=(static_cast<const Human&>(other));
        passportData = other.passportData;
        borderCrossings = other.borderCrossings;
    }
    return *this;
}

String Tourist::getPassportData() const
{
    return passportData;
}

std::vector<BorderCrossing> Tourist::getBorderCrossings() const
{
    return borderCrossings;
}

void Tourist::setPassportData(const String& passport)
{
    passportData = passport;
}

void Tourist::setBorderCrossings(const std::vector<BorderCrossing>& crossings)
{
    borderCrossings = crossings;
}

void Tourist::addBorderCrossing(const String& date, const String& country)
{
    borderCrossings.push_back({date, country});
}

std::string Tourist::getTouristHeaderOnly()
{
    return std::format("{:<18}{:<30}", "Данные паспорта", "Данные о пересечении границы");
}

std::string Tourist::getTouristRowPart(size_t i) const
{
    std::string pass = (i == 0) ? passportData.get_str() : "";
    std::string cross = (i < borderCrossings.size()) ? format_crossing(borderCrossings[i]) : (i == 0 ? "-" : "");
    return std::format("{:<18}{:<30}", pass, cross);
}

void Tourist::inputTouristData(std::istream& is)
{
    std::cout << "--- [Данные туриста] ---\n";
    std::cout << "Введите данные паспорта: ";
    is >> passportData;

    int count = read_int(is, "Введите количество пересечений границы: ");
    borderCrossings.clear();
    for (int i = 0; i < count; ++i)
    {
        String date, country;
        std::cout << std::format("  Пересечение #{} (дата): ", i + 1);
        is >> date;
        std::cout << std::format("  Пересечение #{} (страна): ", i + 1);
        is >> country;
        addBorderCrossing(date, country);
    }
}

std::ostream& operator<<(std::ostream& os, const Tourist& t)
{
    const auto& h = static_cast<const Human&>(t);
    os << "Турист\n" << Human::getHumanHeader() << Tourist::getTouristHeaderOnly() << "\n";
    size_t rows = t.borderCrossings.empty() ? 1 : t.borderCrossings.size();
    for (size_t i = 0; i < rows; ++i)
    {
        std::string humanPart = (i == 0) ? h.getHumanRow() : Human::getEmptyHumanRow();
        os << humanPart << t.getTouristRowPart(i) << "\n";
    }
    return os;
}

std::istream& operator>>(std::istream& is, Tourist& t)
{
    std::cout << "\n>>> [Тип объекта: Турист] <<<\n";
    is >> static_cast<Human&>(t);
    t.inputTouristData(is);
    return is;
}
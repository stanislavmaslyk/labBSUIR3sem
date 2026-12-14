#include "Turist.hpp"
#include "InputValidator.hpp"

Turist::Turist(const String& first, const String& last, const String& patron, int year,
               const String& passport,
               const std::vector<BorderCrossing>& crossings)
    : Human(first, last, patron, year)
    , passportData(passport)
    , borderCrossings(crossings)
{
}

Turist::Turist(const Turist& other)
    : Human(other)
    , passportData(other.passportData)
    , borderCrossings(other.borderCrossings)
{
}

Turist& Turist::operator=(const Turist& other)
{
    if (this != &other)
    {
        Human::operator=(static_cast<const Human&>(other));
        passportData = other.passportData;
        borderCrossings = other.borderCrossings;
    }
    return *this;
}

bool Turist::operator==(const Turist& other) const
{
    return Human::operator==(other) &&
           passportData == other.passportData &&
           borderCrossings == other.borderCrossings;
}

bool Turist::operator!=(const Turist& other) const
{
    return !(*this == other);
}

String Turist::getPassportData() const
{
    return passportData;
}

std::vector<BorderCrossing> Turist::getBorderCrossings() const
{
    return borderCrossings;
}

void Turist::setPassportData(const String& passport)
{
    passportData = passport;
}

void Turist::setBorderCrossings(const std::vector<BorderCrossing>& crossings)
{
    borderCrossings = crossings;
}

void Turist::addBorderCrossing(const String& date, const String& country)
{
    borderCrossings.push_back({date, country});
}

std::string Turist::getTuristHeaderOnly()
{
    return std::format("{:<18}{:<30}", "Данные паспорта", "Данные о пересечении границы");
}

std::string Turist::getTuristRowPart(size_t i) const
{
    std::string pass = (i == 0) ? passportData.get_str() : "";
    std::string cross = (i < borderCrossings.size()) ? format_crossing(borderCrossings[i]) : (i == 0 ? "-" : "");
    return std::format("{:<18}{:<30}", pass, cross);
}

void Turist::inputTuristData(std::istream& is)
{
    (void)is;
    std::cout << "--- [Данные туриста] ---\n";
    passportData = InputValidator::readNonEmptyLine("Введите данные паспорта: ").c_str();

    int count = InputValidator::readInt("Введите количество пересечений границы (0-50): ", 0, 50);
    borderCrossings.clear();
    for (int i = 0; i < count; ++i)
    {
        std::cout << std::format("  Пересечение #{}:\n", i + 1);
        String date(InputValidator::readDate("    Дата (ДД.ММ.ГГГГ): ").c_str());
        String country(InputValidator::readAlphaWord("    Страна: ").c_str());
        addBorderCrossing(date, country);   
    }
}

void Turist::printTableHeader(std::ostream& os)
{
    os << "Турист\n" << Human::getHumanHeader() << getTuristHeaderOnly() << "\n";
}

void Turist::printTableRows(std::ostream& os) const
{
    const auto& h = static_cast<const Human&>(*this);
    size_t rows = borderCrossings.empty() ? 1 : borderCrossings.size();
    for (size_t i = 0; i < rows; ++i)
    {
        std::string humanPart = (i == 0) ? h.getHumanRow() : Human::getEmptyHumanRow();
        os << humanPart << getTuristRowPart(i) << "\n";
    }
}

std::ostream& operator<<(std::ostream& os, const Turist& t)
{
    Turist::printTableHeader(os);
    t.printTableRows(os);
    return os;
}

std::istream& operator>>(std::istream& is, Turist& t)
{
    std::cout << "\n>>> [Тип объекта: Турист] <<<\n";
    is >> static_cast<Human&>(t);
    t.inputTuristData(is);
    return is;
}
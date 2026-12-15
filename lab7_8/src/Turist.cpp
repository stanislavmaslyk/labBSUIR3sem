#include "Turist.hpp"
#include "InputValidator.hpp"
#include "Serialization.hpp"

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

void Turist::writeTuristPartText(std::ostream& os) const
{
    ser::writeLine(os, passportData);
    ser::writeSize(os, borderCrossings.size());
    for (const BorderCrossing& crossing : borderCrossings)
    {
        ser::writeLine(os, crossing.date);
        ser::writeLine(os, crossing.country);
    }
}

bool Turist::readTuristPartText(std::istream& is)
{
    if (!ser::readLine(is, passportData)) return false;

    size_t count = 0;
    if (!ser::readSize(is, count)) return false;

    borderCrossings.clear();
    for (size_t i = 0; i < count; ++i)
    {
        BorderCrossing crossing;
        if (!ser::readLine(is, crossing.date)) return false;
        if (!ser::readLine(is, crossing.country)) return false;
        borderCrossings.push_back(crossing);
    }
    return true;
}

void Turist::writeTuristPartBinary(std::ostream& os) const
{
    ser::writeBinaryString(os, passportData);
    ser::writeU32(os, static_cast<uint32_t>(borderCrossings.size()));
    for (const BorderCrossing& crossing : borderCrossings)
    {
        ser::writeBinaryString(os, crossing.date);
        ser::writeBinaryString(os, crossing.country);
    }
}

bool Turist::readTuristPartBinary(std::istream& is)
{
    if (!ser::readBinaryString(is, passportData)) return false;

    uint32_t count = 0;
    if (!ser::readU32(is, count) || count > ser::MAX_ITEMS) return false;

    borderCrossings.clear();
    for (uint32_t i = 0; i < count; ++i)
    {
        BorderCrossing crossing;
        if (!ser::readBinaryString(is, crossing.date)) return false;
        if (!ser::readBinaryString(is, crossing.country)) return false;
        borderCrossings.push_back(crossing);
    }
    return true;
}

void Turist::writeText(std::ostream& os) const
{
    Human::writeText(os);
    writeTuristPartText(os);
}

bool Turist::readText(std::istream& is)
{
    return Human::readText(is) && readTuristPartText(is);
}

void Turist::writeBinary(std::ostream& os) const
{
    Human::writeBinary(os);
    writeTuristPartBinary(os);
}

bool Turist::readBinary(std::istream& is)
{
    return Human::readBinary(is) && readTuristPartBinary(is);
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
#include "Entrepreneur.hpp"
#include "InputValidator.hpp"
#include "Serialization.hpp"

Entrepreneur::Entrepreneur(const String& first, const String& last, const String& patron, int year,
                           const String& license, const String& address, const String& unnVal,
                           const std::vector<TaxPayment>& taxes)
    : Human(first, last, patron, year)
    , licenseNumber(license)
    , regAddress(address)
    , unn(unnVal)
    , taxPayments(taxes)
{
}

Entrepreneur::Entrepreneur(const Entrepreneur& other)
    : Human(other)
    , licenseNumber(other.licenseNumber)
    , regAddress(other.regAddress)
    , unn(other.unn)
    , taxPayments(other.taxPayments)
{
}

Entrepreneur& Entrepreneur::operator=(const Entrepreneur& other)
{
    if (this != &other)
    {
        Human::operator=(static_cast<const Human&>(other));
        licenseNumber = other.licenseNumber;
        regAddress = other.regAddress;
        unn = other.unn;
        taxPayments = other.taxPayments;
    }
    return *this;
}

bool Entrepreneur::operator==(const Entrepreneur& other) const
{
    return Human::operator==(other) &&
           licenseNumber == other.licenseNumber &&
           regAddress == other.regAddress &&
           unn == other.unn &&
           taxPayments == other.taxPayments;
}

bool Entrepreneur::operator!=(const Entrepreneur& other) const
{
    return !(*this == other);
}

String Entrepreneur::getLicenseNumber() const
{
    return licenseNumber;
}

String Entrepreneur::getRegAddress() const
{
    return regAddress;
}

String Entrepreneur::getUnn() const
{
    return unn;
}

std::vector<TaxPayment> Entrepreneur::getTaxPayments() const
{
    return taxPayments;
}

void Entrepreneur::setLicenseNumber(const String& license)
{
    licenseNumber = license;
}

void Entrepreneur::setRegAddress(const String& address)
{
    regAddress = address;
}

void Entrepreneur::setUnn(const String& unnVal)
{
    unn = unnVal;
}

void Entrepreneur::setTaxPayments(const std::vector<TaxPayment>& taxes)
{
    taxPayments = taxes;
}

void Entrepreneur::addTaxPayment(const String& date, double amount)
{
    taxPayments.push_back({date, amount});
}

std::string Entrepreneur::getEntrepreneurHeaderOnly()
{
    return std::format("{:<18}{:<22}{:<10}{:<30}", "Номер лицензии", "Адрес регистрации", "УНН", "Данные о налоговых платежах");
}

std::string Entrepreneur::getEntrepreneurRowPart(size_t i) const
{
    std::string humanPart = (i == 0) ? static_cast<const Human&>(*this).getHumanRow() : Human::getEmptyHumanRow();
    std::string tax = (i < taxPayments.size()) ? format_tax(taxPayments[i]) : (i == 0 ? "-" : "");

    if (i == 0)
    {
        return humanPart + std::format("{:<18}{:<22}{:<10}{:<30}",
                                       licenseNumber.get_str(), regAddress.get_str(), unn.get_str(), tax);
    }
    return humanPart + std::format("{:<18}{:<22}{:<10}{:<30}", "", "", "", tax);
}

void Entrepreneur::inputEntrepreneurData(std::istream& is)
{
    (void)is;
    std::cout << "--- [Данные предпринимателя] ---\n";
    licenseNumber = InputValidator::readNonEmptyLine("Введите номер лицензии: ").c_str();
    regAddress = InputValidator::readNonEmptyLine("Введите адрес регистрации: ").c_str();
    unn = InputValidator::readUNN("Введите УНН (9 цифр): ").c_str();

    int count = InputValidator::readInt("Введите количество налоговых платежей (0-50): ", 0, 50);
    taxPayments.clear();
    for (int i = 0; i < count; ++i)
    {
        std::cout << std::format("  Платеж #{}:\n", i + 1);
        String date(InputValidator::readDate("    Дата (ДД.ММ.ГГГГ): ").c_str());
        double amount = InputValidator::readDouble("    Сумма налога: ", 0.01, 1000000000.0);
        addTaxPayment(date, amount);
    }
}

void Entrepreneur::writeEntrepreneurPartText(std::ostream& os) const
{
    ser::writeLine(os, licenseNumber);
    ser::writeLine(os, regAddress);
    ser::writeLine(os, unn);
    ser::writeSize(os, taxPayments.size());
    for (const TaxPayment& payment : taxPayments)
    {
        ser::writeLine(os, payment.date);
        ser::writeDouble(os, payment.amount);
    }
}

bool Entrepreneur::readEntrepreneurPartText(std::istream& is)
{
    if (!ser::readLine(is, licenseNumber)) return false;
    if (!ser::readLine(is, regAddress)) return false;
    if (!ser::readLine(is, unn)) return false;

    size_t count = 0;
    if (!ser::readSize(is, count)) return false;

    taxPayments.clear();
    for (size_t i = 0; i < count; ++i)
    {
        TaxPayment payment;
        if (!ser::readLine(is, payment.date)) return false;
        if (!ser::readDouble(is, payment.amount)) return false;
        taxPayments.push_back(payment);
    }
    return true;
}

void Entrepreneur::writeEntrepreneurPartBinary(std::ostream& os) const
{
    ser::writeBinaryString(os, licenseNumber);
    ser::writeBinaryString(os, regAddress);
    ser::writeBinaryString(os, unn);
    ser::writeU32(os, static_cast<uint32_t>(taxPayments.size()));
    for (const TaxPayment& payment : taxPayments)
    {
        ser::writeBinaryString(os, payment.date);
        ser::writeDoubleBinary(os, payment.amount);
    }
}

bool Entrepreneur::readEntrepreneurPartBinary(std::istream& is)
{
    if (!ser::readBinaryString(is, licenseNumber)) return false;
    if (!ser::readBinaryString(is, regAddress)) return false;
    if (!ser::readBinaryString(is, unn)) return false;

    uint32_t count = 0;
    if (!ser::readU32(is, count) || count > ser::MAX_ITEMS) return false;

    taxPayments.clear();
    for (uint32_t i = 0; i < count; ++i)
    {
        TaxPayment payment;
        if (!ser::readBinaryString(is, payment.date)) return false;
        if (!ser::readDoubleBinary(is, payment.amount)) return false;
        taxPayments.push_back(payment);
    }
    return true;
}

void Entrepreneur::writeText(std::ostream& os) const
{
    Human::writeText(os);
    writeEntrepreneurPartText(os);
}

bool Entrepreneur::readText(std::istream& is)
{
    return Human::readText(is) && readEntrepreneurPartText(is);
}

void Entrepreneur::writeBinary(std::ostream& os) const
{
    Human::writeBinary(os);
    writeEntrepreneurPartBinary(os);
}

bool Entrepreneur::readBinary(std::istream& is)
{
    return Human::readBinary(is) && readEntrepreneurPartBinary(is);
}

void Entrepreneur::printTableHeader(std::ostream& os)
{
    os << "Предприниматель\n" << Human::getHumanHeader() << getEntrepreneurHeaderOnly() << "\n";
}

void Entrepreneur::printTableRows(std::ostream& os) const
{
    size_t rows = taxPayments.empty() ? 1 : taxPayments.size();
    for (size_t i = 0; i < rows; ++i)
    {
        os << getEntrepreneurRowPart(i) << "\n";
    }
}

std::ostream& operator<<(std::ostream& os, const Entrepreneur& e)
{
    Entrepreneur::printTableHeader(os);
    e.printTableRows(os);
    return os;
}

std::istream& operator>>(std::istream& is, Entrepreneur& e)
{
    std::cout << "\n>>> [Тип объекта: Предприниматель] <<<\n";
    is >> static_cast<Human&>(e);
    e.inputEntrepreneurData(is);
    return is;
}
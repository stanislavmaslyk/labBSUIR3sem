#include "Entrepreneur.hpp"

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
    std::cout << "--- [Данные предпринимателя] ---\n";
    std::cout << "Введите номер лицензии: ";
    is >> licenseNumber;
    std::cout << "Введите адрес регистрации: ";
    is >> regAddress;
    std::cout << "Введите УНН: ";
    is >> unn;

    int count = read_int(is, "Введите количество налоговых платежей: ");
    taxPayments.clear();
    for (int i = 0; i < count; ++i)
    {
        String date;
        std::cout << std::format("  Платеж #{} (дата): ", i + 1);
        is >> date;
        double amount = read_double(is, std::format("  Платеж #{} (сумма): ", i + 1).c_str());
        addTaxPayment(date, amount);
    }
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
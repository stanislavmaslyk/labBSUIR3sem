#include "Chelnok.hpp"
#include <algorithm>
#include "InputValidator.hpp"

Chelnok::Chelnok(const String& first, const String& last, const String& patron, int year,
                 const String& license, const String& address, const String& unnVal,
                 const std::vector<TaxPayment>& taxes,
                 const String& passport,
                 const std::vector<BorderCrossing>& crossings,
                 const std::vector<String>& buyAddresses)
    : Human(first, last, patron, year)
    , Entrepreneur(first, last, patron, year, license, address, unnVal, taxes)
    , Turist(first, last, patron, year, passport, crossings)
    , purchaseAddresses(buyAddresses)
{
}

Chelnok::Chelnok(const Chelnok& other)
    : Human(other)
    , Entrepreneur(other)
    , Turist(other)
    , purchaseAddresses(other.purchaseAddresses)
{
}

Chelnok& Chelnok::operator=(const Chelnok& other)
{
    if (this != &other)
    {
        Entrepreneur::operator=(static_cast<const Entrepreneur&>(other));
        Turist::operator=(static_cast<const Turist&>(other));
        purchaseAddresses = other.purchaseAddresses;
    }
    return *this;
}

bool Chelnok::operator==(const Chelnok& other) const
{
    return Entrepreneur::operator==(other) &&
           passportData == other.passportData &&
           borderCrossings == other.borderCrossings &&
           purchaseAddresses == other.purchaseAddresses;
}

bool Chelnok::operator!=(const Chelnok& other) const
{
    return !(*this == other);
}

std::vector<String> Chelnok::getPurchaseAddresses() const
{
    return purchaseAddresses;
}

void Chelnok::setPurchaseAddresses(const std::vector<String>& buyAddresses)
{
    purchaseAddresses = buyAddresses;
}

void Chelnok::addPurchaseAddress(const String& addr)
{
    purchaseAddresses.push_back(addr);
}

std::string Chelnok::getChelnokRowPart(size_t i) const
{
    std::string addr = (i < purchaseAddresses.size()) ? purchaseAddresses[i].get_str() : (i == 0 ? "-" : "");
    return std::format("{:<24}", addr);
}

void Chelnok::inputChelnokData(std::istream& is)
{
    (void)is;
    std::cout << "--- [Данные челнока] ---\n";
    int count = InputValidator::readInt("Введите количество адресов закупки (0-50): ", 0, 50);
    purchaseAddresses.clear();
    for (int i = 0; i < count; ++i)
    {
        String addr(InputValidator::readNonEmptyLine(std::format("  Адрес #{}: ", i + 1).c_str()).c_str());
        addPurchaseAddress(addr);
    }
}

// Вывод через static_cast: переиспользуем части предпринимателя и туриста
void Chelnok::printTableHeader(std::ostream& os)
{
    os << "Челнок\n";
    os << Human::getHumanHeader()
       << Entrepreneur::getEntrepreneurHeaderOnly()
       << Turist::getTuristHeaderOnly()
       << std::format("{:<24}\n", "Адреса закупок");
}

void Chelnok::printTableRows(std::ostream& os) const
{
    const auto& e = static_cast<const Entrepreneur&>(*this);
    const auto& t = static_cast<const Turist&>(*this);

    size_t rows = std::max({(size_t)1, e.getTaxPayments().size(), t.getBorderCrossings().size(), purchaseAddresses.size()});

    for (size_t i = 0; i < rows; ++i)
    {
        os << e.getEntrepreneurRowPart(i)
           << t.getTuristRowPart(i)
           << getChelnokRowPart(i)
           << "\n";
    }
}

std::ostream& operator<<(std::ostream& os, const Chelnok& c)
{
    Chelnok::printTableHeader(os);
    c.printTableRows(os);
    return os;
}

std::istream& operator>>(std::istream& is, Chelnok& c)
{
    std::cout << "\n>>> [Тип объекта: Челнок] <<<\n";
    is >> static_cast<Human&>(c);                            // 1. Ввод Человека
    static_cast<Entrepreneur&>(c).inputEntrepreneurData(is); // 2. Ввод Предпринимателя
    static_cast<Turist&>(c).inputTuristData(is);             // 3. Ввод Туриста
    c.inputChelnokData(is);                                  // 4. Ввод Челнока
    return is;
}
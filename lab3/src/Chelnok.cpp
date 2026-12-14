#include "Chelnok.hpp"
#include <algorithm>

Chelnok::Chelnok(const String& first, const String& last, const String& patron, int year,
                 const String& license, const String& address, const String& unnVal,
                 const std::vector<TaxPayment>& taxes,
                 const String& passport,
                 const std::vector<BorderCrossing>& crossings,
                 const std::vector<String>& buyAddresses)
    : Human(first, last, patron, year)
    , Entrepreneur(first, last, patron, year, license, address, unnVal, taxes)
    , Tourist(first, last, patron, year, passport, crossings)
    , purchaseAddresses(buyAddresses)
{
}

Chelnok::Chelnok(const Chelnok& other)
    : Human(other)
    , Entrepreneur(other)
    , Tourist(other)
    , purchaseAddresses(other.purchaseAddresses)
{
}

Chelnok& Chelnok::operator=(const Chelnok& other)
{
    if (this != &other)
    {
        Entrepreneur::operator=(static_cast<const Entrepreneur&>(other));
        Tourist::operator=(static_cast<const Tourist&>(other));
        purchaseAddresses = other.purchaseAddresses;
    }
    return *this;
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
    std::cout << "--- [Данные челнока] ---\n";
    int count = read_int(is, "Введите количество адресов закупки: ");
    purchaseAddresses.clear();
    for (int i = 0; i < count; ++i)
    {
        String addr;
        std::cout << std::format("  Адрес #{}: ", i + 1);
        is >> addr;
        addPurchaseAddress(addr);
    }
}

std::ostream& operator<<(std::ostream& os, const Chelnok& c)
{
    const auto& e = static_cast<const Entrepreneur&>(c);
    const auto& t = static_cast<const Tourist&>(c);

    os << "Челнок\n";
    os << Human::getHumanHeader()
       << Entrepreneur::getEntrepreneurHeaderOnly()
       << Tourist::getTouristHeaderOnly()
       << std::format("{:<24}\n", "Адреса закупок");

    size_t rows = std::max({(size_t)1, e.getTaxPayments().size(), t.getBorderCrossings().size(), c.purchaseAddresses.size()});

    for (size_t i = 0; i < rows; ++i)
    {
        os << e.getEntrepreneurRowPart(i)
           << t.getTouristRowPart(i)
           << c.getChelnokRowPart(i)
           << "\n";
    }
    return os;
}

std::istream& operator>>(std::istream& is, Chelnok& c)
{
    std::cout << "\n>>> [Тип объекта: Челнок] <<<\n";
    is >> static_cast<Human&>(c);                            // 1. Ввод Человека
    static_cast<Entrepreneur&>(c).inputEntrepreneurData(is); // 2. Ввод Предпринимателя
    static_cast<Tourist&>(c).inputTouristData(is);           // 3. Ввод Туриста
    c.inputChelnokData(is);                                  // 4. Ввод Челнока
    return is;
}
#pragma once

#include "Entrepreneur.hpp"
#include "Tourist.hpp"
#include <vector>

class Chelnok : public Entrepreneur, public Tourist
{
private:
    std::vector<String> purchaseAddresses;

public:
    Chelnok() = default;
    Chelnok(const String& first, const String& last, const String& patron, int year,
            const String& license, const String& address, const String& unnVal,
            const std::vector<TaxPayment>& taxes,
            const String& passport,
            const std::vector<BorderCrossing>& crossings,
            const std::vector<String>& buyAddresses = {});

    ~Chelnok() override = default;
    Chelnok(const Chelnok& other);
    Chelnok& operator=(const Chelnok& other);

    std::vector<String> getPurchaseAddresses() const;
    void setPurchaseAddresses(const std::vector<String>& buyAddresses);
    void addPurchaseAddress(const String& addr);

    std::string getChelnokRowPart(size_t i) const;
    void inputChelnokData(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Chelnok& c);
    friend std::istream& operator>>(std::istream& is, Chelnok& c);
};
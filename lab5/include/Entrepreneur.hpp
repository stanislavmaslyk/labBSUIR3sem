#pragma once

#include "Human.hpp"
#include <vector>

class Entrepreneur : virtual public Human
{
protected:
    String licenseNumber;
    String regAddress;
    String unn;
    std::vector<TaxPayment> taxPayments;

public:
    Entrepreneur() = default;
    Entrepreneur(const String& first, const String& last, const String& patron, int year,
                 const String& license, const String& address, const String& unnVal,
                 const std::vector<TaxPayment>& taxes = {});

    ~Entrepreneur() override = default;
    Entrepreneur(const Entrepreneur& other);
    Entrepreneur& operator=(const Entrepreneur& other);
    bool operator==(const Entrepreneur& other) const;
    bool operator!=(const Entrepreneur& other) const;
    
    String getLicenseNumber() const;
    String getRegAddress() const;
    String getUnn() const;
    std::vector<TaxPayment> getTaxPayments() const;

    void setLicenseNumber(const String& license);
    void setRegAddress(const String& address);
    void setUnn(const String& unnVal);
    void setTaxPayments(const std::vector<TaxPayment>& taxes);
    void addTaxPayment(const String& date, double amount);

    static std::string getEntrepreneurHeaderOnly();
    std::string getEntrepreneurRowPart(size_t i) const;

    static void printTableHeader(std::ostream& os);
    void printTableRows(std::ostream& os) const;

    void inputEntrepreneurData(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Entrepreneur& e);
    friend std::istream& operator>>(std::istream& is, Entrepreneur& e);
};
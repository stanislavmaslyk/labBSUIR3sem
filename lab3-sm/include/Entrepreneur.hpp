#pragma once
#include "Human.hpp"

struct TaxPayment
{
    String date;
    double sum = 0.0;
};

class Entrepreneur : virtual public Human
{
private:
    String number_of_license;
    String registred_address;
    String UNN;
    TaxPayment* Payments;
    int count_payments; 
public:
    Entrepreneur();
    Entrepreneur(const String& p_name,
        const String& p_surname,
        const String& p_patronymic,
        int p_year_of_birthday,
        const String& p_number_of_license,
        const String& p_registred_address,
        const String& p_UNN,
        const TaxPayment* p_Payments,
        int p_count_payments);
    Entrepreneur(const Entrepreneur& other);
    Entrepreneur& operator=(const Entrepreneur& other);
    ~Entrepreneur() override;

    void set_number_of_license(const String& str);
    void set_registred_address(const String& str);
    void set_UNN(const String& str);
    void add_tax_payment(const String& date, double sum);

    const String& get_number_of_license() const;
    const String& get_registred_address() const;
    const String& get_UNN() const;
    int get_count_payments() const;
    const TaxPayment* get_payments() const;

    friend std::ostream& operator<<(std::ostream& stream, const Entrepreneur& object);
    friend std::istream& operator>>(std::istream& stream, Entrepreneur& object);
};
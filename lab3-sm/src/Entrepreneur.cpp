#include "Entrepreneur.hpp"

Entrepreneur::Entrepreneur()
{
    count_payments = 0;
    Payments = nullptr;
}

Entrepreneur::Entrepreneur(const String& p_name,
        const String& p_surname,
        const String& p_patronymic,
        int p_year_of_birthday,
        const String& p_number_of_license,
        const String& p_registred_address,
        const String& p_UNN,
        const TaxPayment* p_Payments,
        int p_count_payments) : 
        Human(p_name, p_surname, p_patronymic, p_year_of_birthday),
        number_of_license(p_number_of_license),
        registred_address(p_registred_address),
        UNN(p_UNN),
        Payments(nullptr),
        count_payments(p_count_payments)
{
    if (p_count_payments > 0 && p_Payments != nullptr) 
    {
        count_payments = p_count_payments;
        Payments = new TaxPayment[count_payments];
        for (int i = 0; i < count_payments; i++) 
        {
            Payments[i] = p_Payments[i];
        }
    } 
    else 
    {
        Payments = nullptr;
        count_payments = 0;
    }
}

Entrepreneur::Entrepreneur(const Entrepreneur& other)
    : Human(other),
      number_of_license(other.number_of_license),
      registred_address(other.registred_address),
      UNN(other.UNN),
      Payments(nullptr),
      count_payments(0)
{
    if(other.count_payments > 0 && other.Payments != nullptr)
    {
        count_payments = other.count_payments;
        Payments = new TaxPayment[count_payments];
        for(int i = 0; i < count_payments; i++)
        {
            Payments[i] = other.Payments[i];
        }
    }
}

Entrepreneur& Entrepreneur::operator=(const Entrepreneur& other)
{
    if(this == &other)
        return *this;
    Human::operator=(other);
    number_of_license = other.number_of_license;
    registred_address = other.registred_address;
    UNN = other.UNN;
    delete [] Payments;
    count_payments = other.count_payments;
    Payments = new TaxPayment[count_payments];
    for(int i = 0; i < count_payments; i++)
    {
        Payments[i] = other.Payments[i];
    }
}

Entrepreneur::~Entrepreneur()
{
    delete[] Payments;
}

void Entrepreneur::set_number_of_license(const String& str)
{
    number_of_license = str;
}
void Entrepreneur::set_registred_address(const String& str)
{
    registred_address = str;
}
void Entrepreneur::set_UNN(const String& str)
{
    UNN = str;
}
void Entrepreneur::add_tax_payment(const String& date, double sum)
{
    TaxPayment* temp = new TaxPayment[count_payments + 1];
    for(int i = 0; i < count_payments; i++)
    {
        temp[i] = Payments[i];
    }
    count_payments++;
    temp[count_payments].date = date;
    temp[count_payments].sum = sum;
    delete [] Payments;
    Payments = temp;
}

const String& Entrepreneur::get_number_of_license() const
{
    return number_of_license;
}
const String& Entrepreneur::get_registred_address() const
{
    return registred_address;
}
const String& Entrepreneur::get_UNN() const
{
    return UNN;
}
int Entrepreneur::get_count_payments() const
{
    return count_payments;
}

const TaxPayment* Entrepreneur::get_payments() const
{
    return Payments;
}

std::ostream& operator<<(std::ostream& stream, const Entrepreneur& object)
{
    stream << static_cast<const Human&>(object) << 
}

std::istream& operator>>(std::istream& stream, Entrepreneur& object)
{
    stream >> static_cast<Human&>(object);

}






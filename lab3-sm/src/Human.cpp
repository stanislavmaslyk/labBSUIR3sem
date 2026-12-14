#include "Human.hpp"
#include <format>

constexpr const char* const FORMAT_FOR_HUMAN = "| {:<15} | {:<15} | {:<15} | {:>6} |";

Human::Human()
{
    year_of_birthday = 0;
}

Human::Human(const String& p_name,
            const String& p_surname,
            const String& p_patronymic,
            int p_year_of_birthday) 
    : name(p_name),
      surname(p_surname),
      patronymic(p_patronymic),
      year_of_birthday(p_year_of_birthday)
{
}

Human::Human(const Human& other)
    : name(other.name),
      surname(other.surname),
      patronymic(other.patronymic),
      year_of_birthday(other.year_of_birthday)
{
}

Human& Human::operator=(const Human& other)
{
    if (this == &other)
        return *this;
    name = other.get_name();
    surname = other.get_surname();
    patronymic = other.get_patronymic();
    year_of_birthday = other.get_year_of_birthday();
    return *this;
}

Human::~Human()
{
}

void Human::set_name(const String& str)
{
    name = str;
}
void Human::set_surname(const String& str)
{
    surname = str;
}
void Human::set_patronymic(const String& str)
{
    patronymic = str;
}
void Human::set_year_of_birthday(int number)
{
    year_of_birthday = number;
}

const String& Human::get_name() const
{
    return name;
}

const String& Human::get_surname() const
{
    return surname;
}

const String& Human::get_patronymic() const
{
    return patronymic;
}

int Human::get_year_of_birthday() const
{
    return year_of_birthday;
}


std::ostream& operator<<(std::ostream& stream, const Human& object)
{
    stream << std::format(FORMAT_FOR_HUMAN,
        object.name.get_str(),
        object.surname.get_str(),
        object.patronymic.get_str(),
        object.get_year_of_birthday());
    return stream;
}

std::istream& operator>>(std::istream& stream, Human& object)
{
    std::cout << "Введите имя: ";
    stream >> object.name;
    std::cout << "Введите фамилию: "; 
    stream >> object.surname;
    std::cout << "Введите отчество: "; 
    stream >> object.patronymic;
    std::cout << "Введите год рождения: "; 
    stream >> object.year_of_birthday;
    stream.get();
    return stream;
}

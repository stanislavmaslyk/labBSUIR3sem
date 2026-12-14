#include "Human.hpp"

Human::Human(const String& first, const String& last, const String& patron, int year)
    : firstName(first)
    , lastName(last)
    , patronymic(patron)
    , birthYear(year)
{
}

Human::Human(const Human& other)
    : firstName(other.firstName)
    , lastName(other.lastName)
    , patronymic(other.patronymic)
    , birthYear(other.birthYear)
{
}

Human& Human::operator=(const Human& other)
{
    if (this != &other)
    {
        firstName = other.firstName;
        lastName = other.lastName;
        patronymic = other.patronymic;
        birthYear = other.birthYear;
    }
    return *this;
}

bool Human::operator==(const Human& other) const
{
    return firstName == other.firstName &&
           lastName == other.lastName &&
           patronymic == other.patronymic &&
           birthYear == other.birthYear;
}

bool Human::operator!=(const Human& other) const
{
    return !(*this == other);
}

String Human::getFirstName() const
{
    return firstName;
}

String Human::getLastName() const
{
    return lastName;
}

String Human::getPatronymic() const
{
    return patronymic;
}

int Human::getBirthYear() const
{
    return birthYear;
}

void Human::setFirstName(const String& first)
{
    firstName = first;
}

void Human::setLastName(const String& last)
{
    lastName = last;
}

void Human::setPatronymic(const String& patron)
{
    patronymic = patron;
}

void Human::setBirthYear(int year)
{
    birthYear = year;
}

std::string Human::getHumanHeader()
{
    return std::format("{:<12}{:<14}{:<13}{:<14}", "Имя", "Фамилия", "Отчество", "Год рождения");
}

std::string Human::getHumanRow() const
{
    return std::format("{:<12}{:<14}{:<13}{:<14}", firstName.get_str(), lastName.get_str(), patronymic.get_str(), birthYear);
}

std::string Human::getEmptyHumanRow()
{
    return std::format("{:<12}{:<14}{:<13}{:<14}", "", "", "", "");
}

void Human::printTableHeader(std::ostream& os)
{
    os << "Человек\n" << getHumanHeader() << "\n";
}

void Human::printTableRows(std::ostream& os) const
{
    os << getHumanRow() << "\n";
}

std::ostream& operator<<(std::ostream& os, const Human& h)
{
    Human::printTableHeader(os);
    h.printTableRows(os);
    return os;
}

std::istream& operator>>(std::istream& is, Human& h)
{
    std::cout << ">>> [Ввод данных: Человек] <<<\n";
    std::cout << "Введите имя: ";
    is >> h.firstName;
    std::cout << "Введите фамилию: ";
    is >> h.lastName;
    std::cout << "Введите отчество: ";
    is >> h.patronymic;
    h.birthYear = read_int(is, "Введите год рождения: ");
    return is;
}
#pragma once
#include "MyString.h"

class Human
{
private:
    String name;
    String surname;
    String patronymic;
    int year_of_birthday;
public:
    Human();
    Human(const String& p_name,
        const String& p_surname,
        const String& p_patronymic,
        int p_year_of_birthday);
    Human(const Human& other);
    Human& operator=(const Human& other);
    virtual ~Human();

    void set_name(const String& str);
    void set_surname(const String& str);
    void set_patronymic(const String& str);
    void set_year_of_birthday(int number);

    const String& get_name() const;
    const String& get_surname() const;
    const String& get_patronymic() const;
    int get_year_of_birthday() const;

    friend std::ostream& operator<<(std::ostream& stream, const Human& object);
    friend std::istream& operator>>(std::istream& stream, Human& object);
};
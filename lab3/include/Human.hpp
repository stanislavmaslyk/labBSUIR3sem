#pragma once

#include "Utils.hpp"
#include <iostream>

class Human
{
protected:
    String firstName;
    String lastName;
    String patronymic;
    int birthYear = 0;

public:
    Human() = default;
    Human(const String& first, const String& last, const String& patron, int year);

    virtual ~Human() = default;
    Human(const Human& other);
    Human& operator=(const Human& other);

    String getFirstName() const;
    String getLastName() const;
    String getPatronymic() const;
    int getBirthYear() const;

    void setFirstName(const String& first);
    void setLastName(const String& last);
    void setPatronymic(const String& patron);
    void setBirthYear(int year);

    static std::string getHumanHeader();
    std::string getHumanRow() const;
    static std::string getEmptyHumanRow();

    friend std::ostream& operator<<(std::ostream& os, const Human& h);
    friend std::istream& operator>>(std::istream& is, Human& h);
};
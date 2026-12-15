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
    bool operator==(const Human& other) const;
    bool operator!=(const Human& other) const;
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

    // Заголовок таблицы и строки данных. Контейнер печатает заголовок один
    // раз, а затем выводит строки всех элементов.
    static void printTableHeader(std::ostream& os);
    void printTableRows(std::ostream& os) const;

    // Сериализация для файлов (не путать с операторами вывода на экран)
    void writeText(std::ostream& os) const;
    bool readText(std::istream& is);
    void writeBinary(std::ostream& os) const;
    bool readBinary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const Human& h);
    friend std::istream& operator>>(std::istream& is, Human& h);
};
#pragma once

#include "Chelnok.hpp"
#include "Deque.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"
#include <iostream>

// Все четыре очереди (шаблоны Deque<T> из лабораторной №4) вместе.
// Класс умеет сам себя писать/читать, поэтому его можно передать
// в универсальный шаблонный класс File<T>.
struct Database
{
    Deque<Human> humans;
    Deque<Entrepreneur> entrepreneurs;
    Deque<Turist> turists;
    Deque<Chelnok> chelnoks;

    void writeText(std::ostream& os) const;
    bool readText(std::istream& is);

    void writeBinary(std::ostream& os) const;
    bool readBinary(std::istream& is);

    bool operator==(const Database& other) const;
    bool operator!=(const Database& other) const;
};

// Печать всех очередей через перегруженный operator<< для Deque<T>.
std::ostream& operator<<(std::ostream& os, const Database& db);

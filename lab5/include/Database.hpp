#pragma once

#include "Chelnok.hpp"
#include "Deque.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"
#include <iosfwd>

// Все четыре шаблонные очереди, с которыми работает программа.
struct Database
{
    Deque<Human> humans;
    Deque<Entrepreneur> entrepreneurs;
    Deque<Turist> turists;
    Deque<Chelnok> chelnoks;
};

// Перегрузка вывода всей базы: внутри используются operator<< для Deque<T>
// и operator<< для каждого объекта.
std::ostream& operator<<(std::ostream& os, const Database& db);

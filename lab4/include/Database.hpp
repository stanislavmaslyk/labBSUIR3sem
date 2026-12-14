#pragma once

#include "Chelnok.hpp"
#include "Deque.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"
#include <iosfwd>

// Все четыре шаблонные очереди 
struct Database
{
    Deque<Human> humans;
    Deque<Entrepreneur> entrepreneurs;
    Deque<Turist> turists;
    Deque<Chelnok> chelnoks;
};

std::ostream& operator<<(std::ostream& os, const Database& db);

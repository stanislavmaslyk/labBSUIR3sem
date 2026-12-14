#pragma once

#include "Human.hpp"
#include "Entrepreneur.hpp"
#include "Tourist.hpp"
#include "Chelnok.hpp"

constexpr size_t MAX_SIZE = 10;

struct Database
{
    Human humans[MAX_SIZE];
    Entrepreneur entrepreneurs[MAX_SIZE];
    Tourist tourists[MAX_SIZE];
    Chelnok chelnoks[MAX_SIZE];

    size_t humanCount = 0;
    size_t entrepreneurCount = 0;
    size_t touristCount = 0;
    size_t chelnokCount = 0;
};

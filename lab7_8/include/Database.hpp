#pragma once

#include "Chelnok.hpp"
#include "Container.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"
#include <iostream>

// Все четыре контейнера вместе. Умеет writeText/readText
// и writeBinary/readBinary, поэтому передаётся в File<T>.
struct Database
{
    Container<Human> humans;
    Container<Entrepreneur> entrepreneurs;
    Container<Turist> turists;
    Container<Chelnok> chelnoks;

    void writeText(std::ostream& os) const;
    bool readText(std::istream& is);

    void writeBinary(std::ostream& os) const;
    bool readBinary(std::istream& is);

    bool operator==(const Database& other) const;
    bool operator!=(const Database& other) const;
};


std::ostream& operator<<(std::ostream& os, const Database& db);

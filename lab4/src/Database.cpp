#include "Database.hpp"
#include <iostream>

std::ostream& operator<<(std::ostream& os, const Database& db)
{
    os << "\n=== ЛЮДИ (" << db.humans.size() << ") ===\n"
       << db.humans
       << "\n=== ПРЕДПРИНИМАТЕЛИ (" << db.entrepreneurs.size() << ") ===\n"
       << db.entrepreneurs
       << "\n=== ТУРИСТЫ (" << db.turists.size() << ") ===\n"
       << db.turists
       << "\n=== ЧЕЛНОКИ (" << db.chelnoks.size() << ") ===\n"
       << db.chelnoks;
    return os;
}

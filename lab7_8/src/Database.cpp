#include "Database.hpp"
#include "Exceptions.hpp"
#include "Serialization.hpp"
#include <string>
#include <utility>

namespace
{
bool readSection(std::istream& in, const char* expected)
{
    std::string section;
    return static_cast<bool>(in >> section) && section == expected;
}
}

void Database::writeText(std::ostream& os) const
{
    os << "HUMAN\n";
    humans.writeText(os);

    os << "ENTREPRENEUR\n";
    entrepreneurs.writeText(os);

    os << "TURIST\n";
    turists.writeText(os);

    os << "CHELNOK\n";
    chelnoks.writeText(os);
}

bool Database::readText(std::istream& is)
{
    if (!readSection(is, "HUMAN")) return false;
    if (!humans.readText(is)) return false;

    if (!readSection(is, "ENTREPRENEUR")) return false;
    if (!entrepreneurs.readText(is)) return false;

    if (!readSection(is, "TURIST")) return false;
    if (!turists.readText(is)) return false;

    if (!readSection(is, "CHELNOK")) return false;
    if (!chelnoks.readText(is)) return false;

    return true;
}

void Database::writeBinary(std::ostream& os) const
{
    ser::writeU32(os, 4); // количество разделов

    ser::writeU32(os, 1); // Human
    humans.writeBinary(os);

    ser::writeU32(os, 2); // Entrepreneur
    entrepreneurs.writeBinary(os);

    ser::writeU32(os, 3); // Turist
    turists.writeBinary(os);

    ser::writeU32(os, 4); // Chelnok
    chelnoks.writeBinary(os);
}

bool Database::readBinary(std::istream& is)
{
    uint32_t sectionCount = 0;
    if (!ser::readU32(is, sectionCount) || sectionCount != 4) return false;

    uint32_t tag = 0;
    if (!ser::readU32(is, tag) || tag != 1 || !humans.readBinary(is)) return false;
    if (!ser::readU32(is, tag) || tag != 2 || !entrepreneurs.readBinary(is)) return false;
    if (!ser::readU32(is, tag) || tag != 3 || !turists.readBinary(is)) return false;
    if (!ser::readU32(is, tag) || tag != 4 || !chelnoks.readBinary(is)) return false;

    return true;
}

bool Database::operator==(const Database& other) const
{
    return humans == other.humans &&
           entrepreneurs == other.entrepreneurs &&
           turists == other.turists &&
           chelnoks == other.chelnoks;
}

bool Database::operator!=(const Database& other) const
{
    return !(*this == other);
}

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

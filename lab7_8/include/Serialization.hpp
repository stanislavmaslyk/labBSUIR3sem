#pragma once

#include "MyString.h"
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

// Вспомогательные функции для текстовой и бинарной сериализации.
// Благодаря им одни и те же методы writeText/readText/writeBinary/readBinary
// работают и для отдельных объектов, и для Container<T>, и для любых новых классов.
namespace ser
{
constexpr uint32_t MAX_STRING_LENGTH = 100000;
constexpr uint32_t MAX_ITEMS = 100000;

// ---------- Текстовый формат (каждое поле с новой строки) ----------

inline bool readLine(std::istream& is, String& value)
{
    std::string line;
    if (!std::getline(is, line))
    {
        return false;
    }
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
    value = line.c_str();
    return true;
}

inline void writeLine(std::ostream& os, const String& value)
{
    os << value.get_str() << '\n';
}

inline bool readInt(std::istream& is, int& value)
{
    if (!(is >> value))
    {
        return false;
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}

inline void writeInt(std::ostream& os, int value)
{
    os << value << '\n';
}

inline bool readDouble(std::istream& is, double& value)
{
    if (!(is >> value))
    {
        return false;
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}

inline void writeDouble(std::ostream& os, double value)
{
    // max_digits10 гарантирует, что double прочитается обратно без потерь
    os << std::setprecision(std::numeric_limits<double>::max_digits10) << value << '\n';
}

inline bool readSize(std::istream& is, size_t& value)
{
    unsigned long long raw = 0;
    if (!(is >> raw))
    {
        return false;
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (raw > MAX_ITEMS)
    {
        return false;
    }
    value = static_cast<size_t>(raw);
    return true;
}

inline void writeSize(std::ostream& os, size_t value)
{
    os << value << '\n';
}

// ---------- Бинарный формат (фиксированные типы + длина строки) ----------

inline void writeU32(std::ostream& os, uint32_t value)
{
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

inline bool readU32(std::istream& is, uint32_t& value)
{
    return static_cast<bool>(is.read(reinterpret_cast<char*>(&value), sizeof(value)));
}

inline void writeI32(std::ostream& os, int32_t value)
{
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

inline bool readI32(std::istream& is, int32_t& value)
{
    return static_cast<bool>(is.read(reinterpret_cast<char*>(&value), sizeof(value)));
}

inline void writeDoubleBinary(std::ostream& os, double value)
{
    os.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

inline bool readDoubleBinary(std::istream& is, double& value)
{
    return static_cast<bool>(is.read(reinterpret_cast<char*>(&value), sizeof(value)));
}

inline void writeBinaryString(std::ostream& os, const String& value)
{
    uint32_t length = static_cast<uint32_t>(value.get_length());
    writeU32(os, length);
    if (length > 0)
    {
        os.write(value.get_str(), length);
    }
}

inline bool readBinaryString(std::istream& is, String& value)
{
    uint32_t length = 0;
    if (!readU32(is, length) || length > MAX_STRING_LENGTH)
    {
        return false;
    }

    std::string buffer(length, '\0');
    if (length > 0 && !is.read(buffer.data(), length))
    {
        return false;
    }

    value = buffer.c_str();
    return true;
}
}

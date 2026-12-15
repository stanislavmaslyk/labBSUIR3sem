#pragma once

#include <string>

// Абстрактный базовый класс файла
// T — любой объект, умеющий writeText/readText и writeBinary/readBinary.
// Реализация базового класса находится в src/File.cpp.
template <typename T>
class File
{
public:
    File() = default;
    virtual ~File();

    virtual void save(const T& data, const std::string& filename) const = 0;
    virtual void load(T& data, const std::string& filename) const = 0;
    virtual const char* formatName() const = 0;
};

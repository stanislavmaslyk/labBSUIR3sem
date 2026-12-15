#pragma once

#include "File.hpp"

// Бинарный файл. Объявление класса; реализация — в src/File_bin.cpp.
template <typename T>
class File_bin : public File<T>
{
public:
    void save(const T& data, const std::string& filename) const override;
    void load(T& data, const std::string& filename) const override;
    const char* formatName() const override;
};

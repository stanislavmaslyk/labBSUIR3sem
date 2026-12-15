#pragma once

#include "File.hpp"

// Текстовый файл. Объявление класса; реализация — в src/File_txt.cpp.
template <typename T>
class File_txt : public File<T>
{
public:
    void save(const T& data, const std::string& filename) const override;
    void load(T& data, const std::string& filename) const override;
    const char* formatName() const override;
};

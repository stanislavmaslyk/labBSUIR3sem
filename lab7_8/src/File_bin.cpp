#include "File_bin.hpp"
#include "Database.hpp"
#include "Exceptions.hpp"
#include "ExceptionCodes.hpp"
#include "Serialization.hpp"
#include <fstream>
#include <string>
#include <utility>

template <typename T>
void File_bin<T>::save(const T& data, const std::string& filename) const
{
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open())
    {
        throw FileException(ExceptionCodes::FILE_WRITE_ERROR,
                            "Не удалось открыть бинарный файл для записи",
                            filename.c_str());
    }

    const char magic[4] = {'L', '7', 'B', 'N'};
    out.write(magic, sizeof(magic));
    ser::writeU32(out, 1);
    data.writeBinary(out);

    if (!out)
    {
        throw FileException(ExceptionCodes::FILE_WRITE_ERROR,
                            "Ошибка записи данных в бинарный файл",
                            filename.c_str());
    }
}

template <typename T>
void File_bin<T>::load(T& data, const std::string& filename) const
{
    std::ifstream in(filename, std::ios::binary);
    if (!in.is_open())
    {
        throw FileException(ExceptionCodes::FILE_NOT_FOUND,
                            "Бинарный файл не найден или защищен от чтения",
                            filename.c_str());
    }

    char magic[4] = {};
    uint32_t version = 0;
    if (!in.read(magic, sizeof(magic)) ||
        magic[0] != 'L' || magic[1] != '7' || magic[2] != 'B' || magic[3] != 'N' ||
        !ser::readU32(in, version) || version != 1)
    {
        throw FileException(ExceptionCodes::FILE_INVALID_FORMAT,
                            "Неверный формат бинарного файла",
                            filename.c_str());
    }

    T loaded{};
    if (!loaded.readBinary(in))
    {
        throw FileException(ExceptionCodes::FILE_INVALID_FORMAT,
                            "Не удалось прочитать данные из бинарного файла",
                            filename.c_str());
    }

    data = std::move(loaded);
}

template <typename T>
const char* File_bin<T>::formatName() const
{
    return "бинарный";
}

// Явные инстанцирования для типов, которые используются в программе.
template class File_bin<Database>;
template class File_bin<Container<Human>>;
template class File_bin<Container<Entrepreneur>>;
template class File_bin<Container<Turist>>;
template class File_bin<Container<Chelnok>>;

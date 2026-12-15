#include "File_txt.hpp"
#include "Database.hpp"
#include "Exceptions.hpp"
#include "ExceptionCodes.hpp"
#include <fstream>
#include <limits>
#include <string>
#include <utility>

template <typename T>
void File_txt<T>::save(const T& data, const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out.is_open())
    {
        throw FileException(ExceptionCodes::FILE_WRITE_ERROR,
                            "Не удалось открыть текстовый файл для записи",
                            filename.c_str());
    }

    out << "LAB7_8_TEXT 1\n";
    data.writeText(out);
    out << "END\n";

    if (!out)
    {
        throw FileException(ExceptionCodes::FILE_WRITE_ERROR,
                            "Ошибка записи данных в текстовый файл",
                            filename.c_str());
    }
}

template <typename T>
void File_txt<T>::load(T& data, const std::string& filename) const
{
    std::ifstream in(filename);
    if (!in.is_open())
    {
        throw FileException(ExceptionCodes::FILE_NOT_FOUND,
                            "Текстовый файл не найден или защищен от чтения",
                            filename.c_str());
    }

    std::string magic;
    int version = 0;
    if (!(in >> magic >> version) || magic != "LAB7_8_TEXT" || version != 1)
    {
        throw FileException(ExceptionCodes::FILE_INVALID_FORMAT,
                            "Неверный формат текстового файла",
                            filename.c_str());
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    T loaded{};
    if (!loaded.readText(in))
    {
        throw FileException(ExceptionCodes::FILE_INVALID_FORMAT,
                            "Не удалось прочитать данные из текстового файла",
                            filename.c_str());
    }

    std::string end;
    if (!(in >> end) || end != "END")
    {
        throw FileException(ExceptionCodes::FILE_INVALID_FORMAT,
                            "Файл поврежден: не найдена метка END",
                            filename.c_str());
    }

    data = std::move(loaded);
}

template <typename T>
const char* File_txt<T>::formatName() const
{
    return "текстовый";
}

// Явные инстанцирования для типов, которые используются в программе.
// Чтобы сохранять новый тип, достаточно добавить сюда ещё одну строку.
template class File_txt<Database>;
template class File_txt<Container<Human>>;
template class File_txt<Container<Entrepreneur>>;
template class File_txt<Container<Turist>>;
template class File_txt<Container<Chelnok>>;

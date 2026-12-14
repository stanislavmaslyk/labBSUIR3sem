#include "InputValidator.hpp"
#include <algorithm>
#include <cctype>
#include <limits>
#include <sstream>

// Вспомогательная функция очистки потока при сбоях
static void resetInputStream()
{
    if (std::cin.fail())
    {
        std::cin.clear();
    }
}

// Проверка: состоит ли строка только из букв (английские + русские) или дефиса
static bool isValidWord(const std::string& str)
{
    if (str.empty()) return false;
    for (size_t i = 0; i < str.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(str[i]);
        // Буквы латиницы или дефис внутри слова
        if (std::isalpha(c) || c == '-') continue;
        if (c >= 128) continue;

        // Если цифра или спецсимвол — ошибка!
        return false;
    }
    return true;
}

int InputValidator::readInt(const char* text, int minVal, int maxVal)
{
    int result = 0;
    while (true)
    {
        try
        {
            std::cout << text;
            std::string line;
            if (!std::getline(std::cin, line))
            {
                resetInputStream();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            // Удаляем пробелы по краям
            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty())
            {
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Введена пустая строка вместо числа", line.c_str());
            }

            // Проверка через std::stoi
            size_t pos = 0;
            try
            {
                result = std::stoi(line, &pos);
            }
            catch (...)
            {
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Строка не является корректным целым числом", line.c_str());
            }

            if (pos != line.length())
            {
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Обнаружены лишние символы после числа", line.c_str());
            }

            if (result < minVal || result > maxVal)
            {
                throw InputException(ExceptionCodes::INPUT_OUT_OF_RANGE, "Число выходит за допустимый диапазон", line.c_str());
            }

            return result; // Успех
        }
        catch (const InputException& ex)
        {
            ex.print();
            std::cout << "Пожалуйста, повторите ввод.\n";
        }
    }
}

double InputValidator::readDouble(const char* text, double minVal, double maxVal)
{
    double result = 0.0;
    while (true)
    {
        try
        {
            std::cout << text;
            std::string line;
            if (!std::getline(std::cin, line))
            {
                resetInputStream();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty())
            {
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Введена пустая строка вместо числа", line.c_str());
            }

            // Замена запятой на точку
            std::replace(line.begin(), line.end(), ',', '.');

            size_t pos = 0;
            try
            {
                result = std::stod(line, &pos);
            }
            catch (...)
            {
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Строка не является вещественным числом", line.c_str());
            }

            if (pos != line.length())
            {
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Обнаружены лишние символы в числе", line.c_str());
            }

            if (result < minVal || result > maxVal)
            {
                throw InputException(ExceptionCodes::INPUT_OUT_OF_RANGE, "Сумма выходит за допустимый диапазон", line.c_str());
            }

            return result;
        }
        catch (const InputException& ex)
        {
            ex.print();
            std::cout << "Пожалуйста, повторите ввод.\n";
        }
    }
}

std::string InputValidator::readAlphaWord(const char* text)
{
    while (true)
    {
        try
        {
            std::cout << text;
            std::string line;
            if (!std::getline(std::cin, line))
            {
                resetInputStream();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty())
            {
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Поле не может быть пустым", line.c_str());
            }

            if (!isValidWord(line))
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_CHARS, "Разрешены только буквы и дефис (без цифр и спецсимволов)", line.c_str());
            }

            return line;
        }
        catch (const InputException& ex)
        {
            ex.print();
            std::cout << "Пожалуйста, повторите ввод.\n";
        }
    }
}

std::string InputValidator::readDate(const char* prompt)
{
    while (true)
    {
        try
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
            {
                resetInputStream();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            // Формат DD.MM.YYYY (строго 10 символов)
            if (line.length() != 10 || line[2] != '.' || line[5] != '.')
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_FORMAT, "Неверный формат даты! Ожидается ДД.ММ.ГГГГ", line.c_str());
            }

            int d = 0, m = 0, y = 0;
            try
            {
                d = std::stoi(line.substr(0, 2));
                m = std::stoi(line.substr(3, 2));
                y = std::stoi(line.substr(6, 4));
            }
            catch (...)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_FORMAT, "Части даты должны быть числами", line.c_str());
            }

            if (y < 1950 || y > 2030)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_VALUE, "Год должен быть в диапазоне от 1950 до 2030", line.c_str());
            }
            if (m < 1 || m > 12)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_VALUE, "Месяц должен быть от 01 до 12", line.c_str());
            }
            if (d < 1 || d > 31)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_VALUE, "День должен быть от 01 до 31", line.c_str());
            }

            return line;
        }
        catch (const InputException& ex)
        {
            ex.print();
            std::cout << "Пожалуйста, повторите ввод даты.\n";
        }
    }
}

std::string InputValidator::readUNN(const char* prompt)
{
    while (true)
    {
        try
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
            {
                resetInputStream();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.length() != 9 || !std::all_of(line.begin(), line.end(), ::isdigit))
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_UNN, "УНН должен состоять ровно из 9 цифр", line.c_str());
            }

            return line;
        }
        catch (const InputException& ex)
        {
            ex.print();
            std::cout << "Пожалуйста, повторите ввод УНН.\n";
        }
    }
}

std::string InputValidator::readNonEmptyLine(const char* prompt)
{
    while (true)
    {
        try
        {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line))
            {
                resetInputStream();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty())
            {
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Поле не может быть пустым", line.c_str());
            }

            return line;
        }
        catch (const InputException& ex)
        {
            ex.print();
            std::cout << "Пожалуйста, повторите ввод.\n";
        }
    }
}
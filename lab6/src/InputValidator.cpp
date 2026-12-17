#include "InputValidator.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <format>
#include <limits>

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

// Служебные функции чисел: ввод через operator>>
namespace
{
// Пропуск пробелов и табов в текущей строке
void skipBlanks()
{
    while (std::cin.peek() == ' ' || std::cin.peek() == '\t')
    {
        std::cin.get();
    }
}

// Сброс ошибки потока и удаление остатка строки
void discardLine()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Пустая строка вместо числа — ошибка 101
void throwIfLineEmpty()
{
    skipBlanks();
    const int c = std::cin.peek();
    if (c == EOF)
    {
        std::cin.clear();
        throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
    }
    if (c == '\n' || c == '\r')
    {
        discardLine();
        throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Введена пустая строка вместо числа", "");
    }
}

// После числа в строке должен остаться только конец строки.
// Остаток строки удаляется в любом случае.
bool restOfLineIsEmpty()
{
    skipBlanks();
    const int c = std::cin.peek();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return c == '\n' || c == '\r' || c == EOF;
}
} // namespace

int InputValidator::readInt(const char* text, int minVal, int maxVal)
{
    while (true)
    {
        try
        {
            std::cout << text;
            throwIfLineEmpty();

            int result = 0;
            if (!(std::cin >> result))
            {
                discardLine();
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Строка не является корректным целым числом", "");
            }

            if (!restOfLineIsEmpty())
            {
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Обнаружены лишние символы после числа", "");
            }

            if (result < minVal || result > maxVal)
            {
                throw InputException(ExceptionCodes::INPUT_OUT_OF_RANGE, "Число выходит за допустимый диапазон", "");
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

double InputValidator::readDouble(const char* text, double minVal, double maxVal)
{
    while (true)
    {
        try
        {
            std::cout << text;
            throwIfLineEmpty();

            double result = 0.0;
            if (!(std::cin >> result))
            {
                discardLine();
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Строка не является вещественным числом", "");
            }

            skipBlanks();
            if (std::cin.peek() == ',')
            {
                discardLine();
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Дробная часть отделяется точкой, а не запятой", "");
            }

            if (!restOfLineIsEmpty())
            {
                throw InputException(ExceptionCodes::INPUT_NOT_A_NUMBER, "Обнаружены лишние символы в числе", "");
            }

            if (result < minVal || result > maxVal)
            {
                throw InputException(ExceptionCodes::INPUT_OUT_OF_RANGE, "Число выходит за допустимый диапазон", "");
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
            throwIfLineEmpty();

            // Формат ДД.ММ.ГГГГ: числа через operator>>, точки через get()
            int d = 0, m = 0, y = 0;
            bool ok = static_cast<bool>(std::cin >> d);
            const int dot1 = ok ? std::cin.get() : 0;
            ok = ok && dot1 == '.' && static_cast<bool>(std::cin >> m);
            const int dot2 = ok ? std::cin.get() : 0;
            ok = ok && dot2 == '.' && static_cast<bool>(std::cin >> y);

            if (!ok)
            {
                discardLine();
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_FORMAT, "Неверный формат даты! Ожидается ДД.ММ.ГГГГ", "");
            }
            if (!restOfLineIsEmpty())
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_FORMAT, "Неверный формат даты! Ожидается ДД.ММ.ГГГГ", "");
            }

            if (y < 1950 || y > 2030)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_VALUE, "Год должен быть в диапазоне от 1950 до 2030", "");
            }
            if (m < 1 || m > 12)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_VALUE, "Месяц должен быть от 01 до 12", "");
            }
            if (d < 1 || d > 31)
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_DATE_VALUE, "День должен быть от 01 до 31", "");
            }

            std::string date = std::format("{:02}.{:02}.{:04}", d, m, y);
            return date;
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
            throwIfLineEmpty();

            // УНН — идентификатор из 9 цифр (ведущие нули значимы), поэтому это строка, а не int.
            // Читаем токен через operator>>, без getline.
            std::string unn;
            if (!(std::cin >> unn))
            {
                discardLine();
                throw InputException(ExceptionCodes::INPUT_READ_ERROR, "Не удалось прочитать строку", "");
            }

            if (!restOfLineIsEmpty() || unn.length() != 9 ||
                !std::all_of(unn.begin(), unn.end(), [](unsigned char c) { return std::isdigit(c) != 0; }))
            {
                throw InputException(ExceptionCodes::INPUT_INVALID_UNN, "УНН должен состоять ровно из 9 цифр", unn.c_str());
            }

            return unn;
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
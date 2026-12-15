#pragma once

#include "Exceptions.hpp"
#include <string>

class InputValidator
{
public:
    // Ввод целого числа с проверкой через std::stoi и диапазон (min-max)
    static int readInt(const char* prompt, int minVal, int maxVal);

    // Ввод дробного числа с проверкой через std::stod и диапазон
    static double readDouble(const char* prompt, double minVal, double maxVal);

    // Ввод текстового поля (Имя, Фамилия, Страна): только буквы и дефис
    static std::string readAlphaWord(const char* prompt);

    // Ввод даты строго в формате DD.MM.YYYY с проверкой чисел
    static std::string readDate(const char* prompt);

    // Ввод УНН (ровно 9 цифр)
    static std::string readUNN(const char* prompt);

    // Ввод непустой строки (для адресов, номеров лицензий и паспортов)
    static std::string readNonEmptyLine(const char* prompt);
};
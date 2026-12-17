#pragma once

#include "Exceptions.hpp"
#include <string>

class InputValidator
{
public:
    // Ввод целого числа через std::cin >> int с проверкой диапазона (min-max)
    static int readInt(const char* prompt, int minVal, int maxVal);

    // Ввод дробного числа через std::cin >> double с проверкой диапазона
    static double readDouble(const char* prompt, double minVal, double maxVal);

    // Ввод текстового поля (Имя, Фамилия, Страна): только буквы и дефис
    static std::string readAlphaWord(const char* prompt);

    // Ввод даты ДД.ММ.ГГГГ: числа через std::cin >> int
    static std::string readDate(const char* prompt);

    // Ввод УНН (ровно 9 цифр)
    static std::string readUNN(const char* prompt);

    // Ввод непустой строки (для адресов, номеров лицензий и паспортов)
    static std::string readNonEmptyLine(const char* prompt);
};
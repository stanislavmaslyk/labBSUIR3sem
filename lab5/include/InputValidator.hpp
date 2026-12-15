#pragma once

#include "Exceptions.hpp"
#include <string>

class InputValidator
{
public:

    static int readInt(const char* prompt, int minVal, int maxVal);

    static double readDouble(const char* prompt, double minVal, double maxVal);

    static std::string readAlphaWord(const char* prompt);

    static std::string readDate(const char* prompt);

    static std::string readUNN(const char* prompt);

    static std::string readNonEmptyLine(const char* prompt);
};
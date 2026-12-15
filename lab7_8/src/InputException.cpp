#include "InputException.hpp"
#include <cstring>
#include <format>

// --- InputException ---
InputException::InputException(int cd, const char* msg, const char* faultyData)
    : Exception(cd, msg)
{
    if (faultyData)
    {
        strncpy(invalidData, faultyData, MAX_EXP_MSG_LEN - 1);
        invalidData[MAX_EXP_MSG_LEN - 1] = '\0';
    }
    else
    {
        invalidData[0] = '\0';
    }
}

const char* InputException::getInvalidData() const { return invalidData; }

void InputException::print() const
{
    if (strlen(invalidData) > 0)
    {
        std::cout << std::format("[Ошибка ввода #{}: {}] {}. Введено: \"{}\"\n",
                                 code, getCodeMeaning(code), message, invalidData);
    }
    else
    {
        std::cout << std::format("[Ошибка ввода #{}: {}] {}\n",
                                 code, getCodeMeaning(code), message);
    }
}

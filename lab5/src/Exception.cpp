#include "Exception.hpp"
#include <cstring>
#include <format>

// --- Базовый класс Exception ---
Exception::Exception(int cd, const char* msg) : code(cd)
{
    if (msg)
    {
        strncpy(message, msg, MAX_EXP_MSG_LEN - 1);
        message[MAX_EXP_MSG_LEN - 1] = '\0';
    }
    else
    {
        message[0] = '\0';
    }
}

int Exception::getCode() const { return code; }
const char* Exception::getMessage() const { return message; }

const char* Exception::getCodeMeaning(int code)
{
    return ExceptionCodes::describe(code);
}

void Exception::print() const
{
    std::cout << std::format("[Ошибка #{}: {}] {}\n", code, getCodeMeaning(code), message);
}

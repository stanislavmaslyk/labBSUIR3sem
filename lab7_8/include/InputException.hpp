#pragma once

#include "Exception.hpp"

// 1. Ошибки ввода (коды 100-199).
// Реализация — в src/InputException.cpp.
class InputException : public Exception
{
private:
    char invalidData[MAX_EXP_MSG_LEN]; // что именно ввел пользователь

public:
    InputException(int cd, const char* msg, const char* faultyData = "");
    const char* getInvalidData() const;
    void print() const override;
};

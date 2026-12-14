#pragma once

#include "ExceptionCodes.hpp"
#include <iostream>

#define MAX_EXP_MSG_LEN 200

// Базовый класс исключения.
// Расшифровка всех кодов находится в ExceptionCodes.hpp,
// реализация — в src/Exception.cpp.
class Exception
{
protected:
    int code;
    char message[MAX_EXP_MSG_LEN];

public:
    Exception(int cd, const char* msg);
    virtual ~Exception() = default;

    int getCode() const;
    const char* getMessage() const;
    static const char* getCodeMeaning(int code);
    virtual void print() const;
};

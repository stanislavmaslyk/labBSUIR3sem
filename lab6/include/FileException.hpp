#pragma once

#include "Exception.hpp"

// 2. Ошибки файлов (коды 200-299).
// Реализация — в src/FileException.cpp.
class FileException : public Exception
{
private:
    char fileName[MAX_EXP_MSG_LEN]; // имя проблемного файла

public:
    FileException(int cd, const char* msg, const char* fName);
    const char* getFileName() const;
    void print() const override;
};

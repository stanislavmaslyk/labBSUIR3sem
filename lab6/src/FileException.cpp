#include "FileException.hpp"
#include <cstring>
#include <format>

// --- FileException ---
FileException::FileException(int cd, const char* msg, const char* fName)
    : Exception(cd, msg)
{
    if (fName)
    {
        strncpy(fileName, fName, MAX_EXP_MSG_LEN - 1);
        fileName[MAX_EXP_MSG_LEN - 1] = '\0';
    }
    else
    {
        fileName[0] = '\0';
    }
}

const char* FileException::getFileName() const { return fileName; }

void FileException::print() const
{
    std::cout << std::format("[Файловая ошибка #{}: {}] {} (Файл: \"{}\")\n",
                             code, getCodeMeaning(code), message, fileName);
}

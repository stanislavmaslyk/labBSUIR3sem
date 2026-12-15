#pragma once

#include "Exception.hpp"
#include <cstddef>

// 3. Ошибки контейнера Container (коды 300-399).
// Реализация — в src/ContainerException.cpp.
class ContainerException : public Exception
{
private:
    size_t requestedIndex; // запрошенный индекс и текущий размер
    size_t currentSize;

public:
    ContainerException(int cd, const char* msg, size_t reqIdx = 0, size_t curSz = 0);
    size_t getRequestedIndex() const;
    size_t getCurrentSize() const;
    void print() const override;
};

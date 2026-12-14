#include "ContainerException.hpp"
#include <format>

// --- ContainerException ---
ContainerException::ContainerException(int cd, const char* msg, size_t reqIdx, size_t curSz)
    : Exception(cd, msg), requestedIndex(reqIdx), currentSize(curSz)
{
}

size_t ContainerException::getRequestedIndex() const { return requestedIndex; }
size_t ContainerException::getCurrentSize() const { return currentSize; }

void ContainerException::print() const
{
    std::cout << std::format("[Ошибка контейнера #{}: {}] {}. Запрошен индекс: {}, текущий размер: {}\n",
                             code, getCodeMeaning(code), message, requestedIndex, currentSize);
}

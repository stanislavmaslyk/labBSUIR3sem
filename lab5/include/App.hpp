#pragma once

#include "Database.hpp"

// Обработка одной очереди: меню действий, файловые операции и вывод.
// Реализация находится в src/App.cpp; для четырёх используемых типов
// в конце этого файла сделаны явные инстанцирования.
template <typename T>
void processQueue(Deque<T>& queue, const char* title);

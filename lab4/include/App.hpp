#pragma once

#include "Database.hpp"

// Обработка одной очереди: меню действий и вывод элементов.
// Реализация находится в src/App.cpp; для четырёх используемых типов
// в конце этого файла сделаны явные инстанцирования.
template <typename T>
void processQueue(Deque<T>& queue, const char* title);

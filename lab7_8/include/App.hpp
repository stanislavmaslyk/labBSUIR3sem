#pragma once

#include "Database.hpp"

// Обработка одного контейнера: меню действий, сохранение/загрузка и вывод.
// Реализация находится в src/App.cpp; для четырёх используемых типов
// в конце этого файла сделаны явные инстанцирования.
template <typename T>
void processContainer(Container<T>& container, const char* title);

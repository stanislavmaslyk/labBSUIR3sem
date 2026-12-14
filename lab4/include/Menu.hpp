#pragma once

#include "Database.hpp"
#include <cstddef>

// Вспомогательные функции меню. Сами действия выполняются в App.cpp,
// где наглядно используются перегруженные операторы >>, << и [].
void printMainMenu();
void printQueueMenu(const char* typeName, size_t count);

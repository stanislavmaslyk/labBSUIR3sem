#pragma once

#include "Database.hpp"
#include <cstddef>
#include <string>

// Вспомогательные функции меню. Основные действия выполняются в App.cpp,
// где наглядно используются перегруженные операторы >>, << и [].
void printMainMenu();
void printQueueMenu(const char* typeName, size_t count);

// Проверка файла: при ошибке бросает FileException с кодом 201.
void checkFileReadable(const std::string& filename);

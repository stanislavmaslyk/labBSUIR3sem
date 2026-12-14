#pragma once

// Удобный заголовок, подключающий все классы исключений сразу.
// Сами классы разнесены по отдельным файлам:
//   Exception.hpp          — базовый класс
//   InputException.hpp     — ошибки ввода
//   FileException.hpp      — ошибки файлов
//   ContainerException.hpp — ошибки контейнера

#include "Exception.hpp"
#include "InputException.hpp"
#include "FileException.hpp"
#include "ContainerException.hpp"

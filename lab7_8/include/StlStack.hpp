#pragma once

#include "Container.hpp"

#include <stack>

// STL-контейнер std::stack (лаб. №8): адаптер, доступна только вершина (LIFO).
// Итераторов, begin()/end() и operator[] у него нет.

template <typename T>
void processStlStack(std::stack<T>& st, Container<T>& container, const char* title);

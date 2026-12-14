#include "File.hpp"
#include "Database.hpp"

// Реализация виртуального деструктора базового шаблонного класса.
template <typename T>
File<T>::~File() = default;

// Инстанцирования базового класса для всех типов, с которыми он используется.
template class File<Database>;
template class File<Deque<Human>>;
template class File<Deque<Entrepreneur>>;
template class File<Deque<Turist>>;
template class File<Deque<Chelnok>>;

#include "File.hpp"
#include "Database.hpp"

// Реализация виртуального деструктора базового шаблонного класса.
template <typename T>
File<T>::~File() = default;

// Инстанцирования базового класса для всех типов, с которыми он используется.
template class File<Database>;
template class File<Container<Human>>;
template class File<Container<Entrepreneur>>;
template class File<Container<Turist>>;
template class File<Container<Chelnok>>;

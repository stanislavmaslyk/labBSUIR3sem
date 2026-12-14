#include "Menu.hpp"
#include "ExceptionCodes.hpp"
#include "FileException.hpp"

#include <fstream>
#include <iostream>

void printMainMenu()
{
    std::cout << "\n========================================\n"
                 "        ЛАБОРАТОРНАЯ РАБОТА №5\n"
                 "     ИСКЛЮЧЕНИЯ И ШАБЛОННАЯ ОЧЕРЕДЬ\n"
                 "========================================\n"
                 "1. Очередь людей            (Deque<Human>)\n"
                 "2. Очередь предпринимателей (Deque<Entrepreneur>)\n"
                 "3. Очередь туристов         (Deque<Turist>)\n"
                 "4. Очередь челноков         (Deque<Chelnok>)\n"
                 "5. Показать все очереди     (operator<<)\n"
                 "0. Выход\n\n";
}

void printQueueMenu(const char* typeName, size_t count)
{
    std::cout << "\n----------------------------------------\n"
              << "  Deque<" << typeName << ">\n"
              << "  Элементов: " << count << "\n"
              << "----------------------------------------\n"
              << "1. Добавить в начало        (push_front)\n"
              << "2. Добавить в конец         (operator+=)\n"
              << "3. Удалить из начала        (ContainerException)\n"
              << "4. Удалить из конца         (ContainerException)\n"
              << "5. Показать по индексу      (operator[])\n"
              << "6. Показать всю очередь     (operator<<)\n"
              << "7. Найти объект             (operator==)\n"
              << "8. Сохранить очередь в файл (FileException)\n"
              << "9. Проверить файл           (FileException)\n"
              << "10. Очистить очередь        (clear)\n"
              << "0. Назад в главное меню\n\n";
}

void checkFileReadable(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in.is_open())
    {
        throw FileException(ExceptionCodes::FILE_NOT_FOUND,
                            "Файл не найден или защищён от чтения",
                            filename.c_str());
    }

    std::cout << "Файл доступен для чтения: " << filename << '\n';
}

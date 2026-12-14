#include "App.hpp"
#include "ExceptionCodes.hpp"
#include "Exceptions.hpp"
#include "InputValidator.hpp"
#include "Menu.hpp"

#include <fstream>
#include <iostream>
#include <string>

namespace
{
template <typename T>
void showQueue(const char* title, const Deque<T>& queue)
{
    std::cout << "\n=== " << title << " (" << queue.size() << ") ===\n"
              << queue;
}

template <typename T>
void saveQueueToFile(const Deque<T>& queue, const std::string& filename)
{
    std::ofstream out(filename);
    if (!out.is_open())
    {
        throw FileException(ExceptionCodes::FILE_WRITE_ERROR,
                            "Не удалось открыть файл для записи",
                            filename.c_str());
    }

    out << queue; // operator<< для Deque<T>
    if (!out)
    {
        throw FileException(ExceptionCodes::FILE_WRITE_ERROR,
                            "Ошибка записи данных в файл",
                            filename.c_str());
    }

    std::cout << "-> Очередь сохранена в файл: " << filename << '\n';
}
} // namespace

template <typename T>
void processQueue(Deque<T>& queue, const char* title)
{
    while (true)
    {
        printQueueMenu(title, queue.size());
        const int choice = InputValidator::readInt("Выберите действие: ", 0, 10);

        if (choice == 0)
        {
            return;
        }

        switch (choice)
        {
        case 1:
        {
            T item;
            std::cin >> item; // operator>>
            queue.push_front(item);
            std::cout << "-> Элемент добавлен в начало.\n";
            break;
        }
        case 2:
        {
            T item;
            std::cin >> item; // operator>>
            queue += item;    // operator+=
            std::cout << "-> Элемент добавлен в конец.\n";
            break;
        }
        case 3:
        {
            try
            {
                queue.pop_front();
                std::cout << "-> Элемент удалён из начала.\n";
            }
            catch (const ContainerException& ex)
            {
                ex.print(); // код 301 + расшифровка
            }
            break;
        }
        case 4:
        {
            try
            {
                queue.pop_back();
                std::cout << "-> Элемент удалён из конца.\n";
            }
            catch (const ContainerException& ex)
            {
                ex.print(); // код 301 + расшифровка
            }
            break;
        }
        case 5:
        {
            const int index = InputValidator::readInt("Введите индекс: ", -100, 100);
            try
            {
                std::cout << "\nЭлемент #" << index << ":\n"
                          << queue[static_cast<size_t>(index)] << '\n'; // operator[]
            }
            catch (const ContainerException& ex)
            {
                ex.print(); // код 302 + расшифровка
            }
            break;
        }
        case 6:
        {
            showQueue(title, queue); // operator<< для Deque<T>
            break;
        }
        case 7:
        {
            if (queue.empty())
            {
                std::cout << "Очередь пуста, искать нечего.\n";
                break;
            }

            T target;
            std::cin >> target; // operator>>

            // find внутри сравнивает элементы через operator==
            const int found = queue.find(target);
            if (found == -1)
            {
                std::cout << "-> Объект не найден.\n";
            }
            else
            {
                std::cout << "-> Объект найден на индексе #" << found << ".\n";
            }
            break;
        }
        case 8:
        {
            const std::string filename =
                InputValidator::readNonEmptyLine("Введите имя файла: ");
            try
            {
                saveQueueToFile(queue, filename);
            }
            catch (const FileException& ex)
            {
                ex.print(); // код 202 + расшифровка
            }
            break;
        }
        case 9:
        {
            const std::string filename =
                InputValidator::readNonEmptyLine("Введите имя файла: ");
            try
            {
                checkFileReadable(filename);
            }
            catch (const FileException& ex)
            {
                ex.print(); // код 201 + расшифровка
            }
            break;
        }
        case 10:
        {
            queue.clear();
            std::cout << "-> Очередь очищена.\n";
            break;
        }
        default:
        {
            std::cout << "Неверный пункт меню.\n";
            break;
        }
        }
    }
}

// --- Явные инстанцирования ---
// Чтобы обрабатывать Deque<T> с новым типом, добавьте его в этот список.
template void processQueue(Deque<Human>& queue, const char* title);
template void processQueue(Deque<Entrepreneur>& queue, const char* title);
template void processQueue(Deque<Turist>& queue, const char* title);
template void processQueue(Deque<Chelnok>& queue, const char* title);

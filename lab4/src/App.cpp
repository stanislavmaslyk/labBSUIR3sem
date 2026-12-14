#include "App.hpp"
#include "Menu.hpp"
#include "Utils.hpp"

#include <exception>
#include <iostream>

namespace
{
template <typename T>
void showQueue(const char* title, const Deque<T>& queue)
{
    std::cout << "\n=== " << title << " (" << queue.size() << ") ===\n"
              << queue;
}
} // namespace

template <typename T>
void processQueue(Deque<T>& queue, const char* title)
{
    while (true)
    {
        printQueueMenu(title, queue.size());
        const int choice = read_int(std::cin, "Выберите действие: ");

        if (choice == 0)
        {
            return;
        }

        switch (choice)
        {
        case 1:
        {
            T item;
            if (!(std::cin >> item))
            {
                std::cin.clear();
                clear_input_buffer(std::cin);
                std::cout << "Ошибка ввода.\n";
                break;
            }
            queue.push_front(item);
            std::cout << "-> Элемент добавлен в начало.\n";
            break;
        }
        case 2:
        {
            T item;
            if (!(std::cin >> item))
            {
                std::cin.clear();
                clear_input_buffer(std::cin);
                std::cout << "Ошибка ввода.\n";
                break;
            }
            queue += item; // перегруженный operator+=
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
            catch (const std::exception& ex)
            {
                std::cout << "Ошибка: " << ex.what() << '\n';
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
            catch (const std::exception& ex)
            {
                std::cout << "Ошибка: " << ex.what() << '\n';
            }
            break;
        }
        case 5:
        {
            const int index = read_int(std::cin, "Введите индекс: ");
            try
            {
                std::cout << "\nЭлемент #" << index << ":\n"
                          << queue[static_cast<size_t>(index)] << '\n'; // operator[]
            }
            catch (const std::exception& ex)
            {
                std::cout << "Ошибка: " << ex.what() << '\n';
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
            if (!(std::cin >> target))
            {
                std::cin.clear();
                clear_input_buffer(std::cin);
                std::cout << "Ошибка ввода.\n";
                break;
            }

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

#include "App.hpp"
#include "Exceptions.hpp"
#include "InputValidator.hpp"
#include "Menu.hpp"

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
        const int choice = InputValidator::readInt("Выберите действие: ", 0, 12);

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
        case 8: saveQueueInteractive(queue, false); break;
        case 9: saveQueueInteractive(queue, true); break;
        case 10: loadQueueInteractive(queue, false); break;
        case 11: loadQueueInteractive(queue, true); break;
        case 12:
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

// Чтобы обрабатывать Deque<T> с новым типом
template void processQueue(Deque<Human>& queue, const char* title);
template void processQueue(Deque<Entrepreneur>& queue, const char* title);
template void processQueue(Deque<Turist>& queue, const char* title);
template void processQueue(Deque<Chelnok>& queue, const char* title);

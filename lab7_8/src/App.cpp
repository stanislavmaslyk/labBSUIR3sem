#include "App.hpp"
#include "Algorithm.hpp"
#include "Exceptions.hpp"
#include "InputValidator.hpp"
#include "Menu.hpp"

#include <iostream>

namespace
{
template <typename T>
void showContainer(const char* title, const Container<T>& container)
{
    std::cout << "\n=== " << title << " (" << container.size() << ") ===\n"
              << container;
}
} // namespace

template <typename T>
void processContainer(Container<T>& container, const char* title)
{
    while (true)
    {
        printContainerMenu(title, container.size());
        const int choice = InputValidator::readInt("Выберите действие: ", 0, 16);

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
            container.push_front(item);
            std::cout << "-> Элемент добавлен в начало.\n";
            break;
        }
        case 2:
        {
            T item;
            std::cin >> item; // operator>>
            container += item;    // operator+=
            std::cout << "-> Элемент добавлен в конец.\n";
            break;
        }
        case 3:
        {
            try
            {
                container.pop_front();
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
                container.pop_back();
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
                          << container[static_cast<size_t>(index)] << '\n'; // operator[]
            }
            catch (const ContainerException& ex)
            {
                ex.print(); // код 302 + расшифровка
            }
            break;
        }
        case 6:
        {
            showContainer(title, container); // operator<< для Container<T>
            break;
        }
        case 7:
        {
            if (container.empty())
            {
                std::cout << "Контейнер пуст, искать нечего.\n";
                break;
            }

            T target;
            std::cin >> target; // operator>>

            // внутри — Algorithm::find + Iterator
            const int found = container.find(target);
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
        case 8: saveContainerInteractive(container, false); break;
        case 9: saveContainerInteractive(container, true); break;
        case 10: loadContainerInteractive(container, false); break;
        case 11: loadContainerInteractive(container, true); break;
        case 12:
        {
            container.clear();
            std::cout << "-> Контейнер очищен.\n";
            break;
        }
        case 13:
        {
            if (container.empty())
            {
                std::cout << "Контейнер пуст.\n";
                break;
            }
            Algorithm<T>::print(container.begin(), container.end(), std::cout);
            break;
        }
        case 14:
        {
            Algorithm<T>::sort(container.begin(), container.end(),
                               [](const T& a, const T& b) { return a.getBirthYear() < b.getBirthYear(); });
            std::cout << "-> Контейнер отсортирован по году рождения:\n";
            showContainer(title, container);
            break;
        }
        case 15:
        {
            Algorithm<T>::reverse(container.begin(), container.end());
            std::cout << "-> Порядок элементов развёрнут:\n";
            showContainer(title, container);
            break;
        }
        case 16:
        {
            if (container.empty())
            {
                std::cout << "Контейнер пуст.\n";
                break;
            }
            // "Самый большой" по компаратору ниже — самый старший
            Iterator<T> oldest = Algorithm<T>::max_element(
                container.begin(), container.end(),
                [](const T& a, const T& b) { return a.getBirthYear() > b.getBirthYear(); });
            std::cout << "\nСамый старший (год рождения " << oldest->getBirthYear() << "):\n"
                      << *oldest << '\n';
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

// Чтобы обрабатывать Container<T> с новым типом
template void processContainer(Container<Human>& container, const char* title);
template void processContainer(Container<Entrepreneur>& container, const char* title);
template void processContainer(Container<Turist>& container, const char* title);
template void processContainer(Container<Chelnok>& container, const char* title);

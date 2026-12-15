#include "StlStack.hpp"
#include "InputValidator.hpp"
#include "Menu.hpp"

#include <iostream>

namespace
{
// Показ без разрушения: итераторов нет, разбирается копия стека.
template <typename T>
void printStack(std::stack<T> st)
{
    if (st.empty())
    {
        std::cout << ">>> [Стек пуст] <<<\n";
        return;
    }

    size_t idx = 0;
    while (!st.empty())
    {
        std::cout << "\n[Элемент #" << idx << (idx == 0 ? " — вершина" : "") << "]\n"
                  << st.top();
        st.pop();
        ++idx;
    }
    std::cout << '\n';
}
} // namespace

template <typename T>
void processStlStack(std::stack<T>& st, Container<T>& container, const char* title)
{
    while (true)
    {
        printStlStackMenu(title, st.size());
        const int choice = InputValidator::readInt("Выберите действие: ", 0, 8);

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
            st.push(item);
            std::cout << "-> Элемент положен на вершину стека.\n";
            break;
        }
        case 2:
        {
            if (st.empty())
            {
                std::cout << "Стек пуст, вершины нет.\n";
                break;
            }
            std::cout << "\nВершина стека:\n" << st.top() << '\n';
            break;
        }
        case 3:
        {
            if (st.empty())
            {
                std::cout << "Стек пуст, снимать нечего.\n";
                break;
            }
            st.pop();
            std::cout << "-> Элемент снят с вершины стека.\n";
            break;
        }
        case 4:
        {
            std::cout << "Элементов в стеке: " << st.size()
                      << (st.empty() ? " (стек пуст)" : "") << '\n';
            break;
        }
        case 5:
        {
            printStack(st);
            break;
        }
        case 6:
        {
            // Container -> stack, обход своим итератором
            size_t added = 0;
            for (Iterator<T> it = container.begin(); it != container.end(); ++it)
            {
                st.push(*it);
                ++added;
            }
            std::cout << "-> В стек перенесено элементов: " << added << ".\n"
                      << "   Первый элемент контейнера лёг на дно стека, "
                         "последний оказался на вершине.\n";
            break;
        }
        case 7:
        {
            // stack -> Container: через push_front порядок сохраняется
            size_t added = 0;
            while (!st.empty())
            {
                container.push_front(st.top());
                st.pop();
                ++added;
            }
            std::cout << "-> Из стека в контейнер перенесено элементов: " << added << ".\n";
            break;
        }
        case 8:
        {
            while (!st.empty())
            {
                st.pop();
            }
            std::cout << "-> Стек очищен.\n";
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

// Явные инстанцирования
template void processStlStack(std::stack<Human>&, Container<Human>&, const char*);
template void processStlStack(std::stack<Entrepreneur>&, Container<Entrepreneur>&, const char*);
template void processStlStack(std::stack<Turist>&, Container<Turist>&, const char*);
template void processStlStack(std::stack<Chelnok>&, Container<Chelnok>&, const char*);

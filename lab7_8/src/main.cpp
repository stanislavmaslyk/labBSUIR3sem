#include "App.hpp"
#include "InputValidator.hpp"
#include "StlStack.hpp"
#include "Menu.hpp"

#include <iostream>
#include <stack>

int main()
{
    Database db;

    // Стеки лаб. №8 (в файлы не сохраняются)
    std::stack<Human> humansStack;
    std::stack<Entrepreneur> entrepreneursStack;
    std::stack<Turist> turistsStack;
    std::stack<Chelnok> chelnoksStack;

    if (!chooseStartSource(db))
    {
        std::cout << "Работа программы завершена.\n";
        return 0;
    }

    while (true)
    {
        printMainMenu();
        const int choice = InputValidator::readInt("Выберите раздел: ", 0, 10);

        if (choice == 0)
        {
            if (askExitAndSave(db))
            {
                std::cout << "Работа программы завершена.\n";
                break;
            }
            continue;
        }

        switch (choice)
        {
        case 1: processContainer(db.humans, "Human"); break;
        case 2: processContainer(db.entrepreneurs, "Entrepreneur"); break;
        case 3: processContainer(db.turists, "Turist"); break;
        case 4: processContainer(db.chelnoks, "Chelnok"); break;
        case 5: std::cout << db; break; // operator<< для Database
        case 6: saveAllInteractive(db, false); break;
        case 7: saveAllInteractive(db, true); break;
        case 8: loadAllInteractive(db, false); break;
        case 9: loadAllInteractive(db, true); break;
        case 10:
        {
            while (true)
            {
                printStlTypeMenu();
                const int stackChoice = InputValidator::readInt("Выберите стек: ", 0, 4);
                if (stackChoice == 0)
                {
                    break;
                }
                switch (stackChoice)
                {
                case 1: processStlStack(humansStack, db.humans, "Human"); break;
                case 2: processStlStack(entrepreneursStack, db.entrepreneurs, "Entrepreneur"); break;
                case 3: processStlStack(turistsStack, db.turists, "Turist"); break;
                case 4: processStlStack(chelnoksStack, db.chelnoks, "Chelnok"); break;
                default: std::cout << "Неверный пункт меню.\n"; break;
                }
            }
            break;
        }
        default: std::cout << "Неверный пункт меню.\n"; break;
        }
    }

    return 0;
}

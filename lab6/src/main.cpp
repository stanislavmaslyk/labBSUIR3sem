#include "App.hpp"
#include "InputValidator.hpp"
#include "Menu.hpp"

#include <iostream>

int main()
{
    Database db;

    if (!chooseStartSource(db))
    {
        std::cout << "Работа программы завершена.\n";
        return 0;
    }

    while (true)
    {
        printMainMenu();
        const int choice = InputValidator::readInt("Выберите раздел: ", 0, 9);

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
        case 1: processQueue(db.humans, "Human"); break;
        case 2: processQueue(db.entrepreneurs, "Entrepreneur"); break;
        case 3: processQueue(db.turists, "Turist"); break;
        case 4: processQueue(db.chelnoks, "Chelnok"); break;
        case 5: std::cout << db; break; // operator<< для Database
        case 6: saveAllInteractive(db, false); break;
        case 7: saveAllInteractive(db, true); break;
        case 8: loadAllInteractive(db, false); break;
        case 9: loadAllInteractive(db, true); break;
        default: std::cout << "Неверный пункт меню.\n"; break;
        }
    }

    return 0;
}

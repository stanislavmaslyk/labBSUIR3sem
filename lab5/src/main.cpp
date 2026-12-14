#include "App.hpp"
#include "InputValidator.hpp"
#include "Menu.hpp"

#include <iostream>

int main()
{
    Database db;

    while (true)
    {
        printMainMenu();
        const int choice = InputValidator::readInt("Выберите раздел: ", 0, 5);

        if (choice == 0)
        {
            std::cout << "Работа программы завершена.\n";
            break;
        }

        switch (choice)
        {
        case 1: processQueue(db.humans, "Human"); break;
        case 2: processQueue(db.entrepreneurs, "Entrepreneur"); break;
        case 3: processQueue(db.turists, "Turist"); break;
        case 4: processQueue(db.chelnoks, "Chelnok"); break;
        case 5: std::cout << db; break; // operator<< для Database
        default: std::cout << "Неверный пункт меню.\n"; break;
        }
    }

    return 0;
}

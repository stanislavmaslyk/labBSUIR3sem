#include "Menu.hpp"

int main()
{
    Database db;

    while (true)
    {
        printMenu();
        const int choice = read_int(std::cin, "Выберите действие: ");
        if (!std::cin)
        {
            std::cout << "Ошибка ввода.\n";
            break;
        }
        if (choice == 0)
        {
            std::cout << "Завершение программы.\n";
            break;
        }

        switch (choice)
        {
        case 1:
            if (db.humanCount == MAX_SIZE) std::cout << "Таблица заполнена.\n";
            else if (std::cin >> db.humans[db.humanCount]) ++db.humanCount;
            break;
        case 2:
            if (db.entrepreneurCount == MAX_SIZE) std::cout << "Таблица заполнена.\n";
            else if (std::cin >> db.entrepreneurs[db.entrepreneurCount]) ++db.entrepreneurCount;
            break;
        case 3:
            if (db.touristCount == MAX_SIZE) std::cout << "Таблица заполнена.\n";
            else if (std::cin >> db.tourists[db.touristCount]) ++db.touristCount;
            break;
        case 4:
            if (db.chelnokCount == MAX_SIZE) std::cout << "Таблица заполнена.\n";
            else if (std::cin >> db.chelnoks[db.chelnokCount]) ++db.chelnokCount;
            break;
        case 5: showAll(db); break;
        case 6: editHumanRecord(db.humans, db.humanCount); break;
        case 7: editEntrepreneurRecord(db.entrepreneurs, db.entrepreneurCount); break;
        case 8: editTouristRecord(db.tourists, db.touristCount); break;
        case 9: editChelnokRecord(db.chelnoks, db.chelnokCount); break;
        default: std::cout << "Неверный пункт меню.\n"; break;
        }
    }

    return 0;
}

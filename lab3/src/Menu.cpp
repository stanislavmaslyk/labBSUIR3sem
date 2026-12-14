#include "Menu.hpp"
#include "Edit.hpp"

#include <iostream>

namespace
{
void beginSection(const char* title, size_t count)
{
    std::cout << std::format("\n--- {} ({}) ---\n", title, count);
    if (count == 0)
        std::cout << "Пусто.\n";
}

int pickIndex(Human* const items[], size_t count)
{
    if (count == 0)
    {
        std::cout << "Список пуст!\n";
        return -1;
    }

    for (size_t i = 0; i < count; ++i)
        std::cout << i + 1 << ". " << items[i]->getLastName() << ' '
                  << items[i]->getFirstName() << '\n';

    const int index = read_int(std::cin, "Номер записи: ") - 1;
    if (index >= 0 && static_cast<size_t>(index) < count)
        return index;

    std::cout << "Неверный номер.\n";
    return -1;
}
} // namespace

void printMenu()
{
    std::cout << "\n1. Добавить людей            6. Изменить человека\n"
                 "2. Добавить предпринимателей 7. Изменить предпринимателя\n"
                 "3. Добавить туристов         8. Изменить туриста\n"
                 "4. Добавить челноков         9. Изменить челнока\n"
                 "5. Показать таблицы          0. Выход\n\n";
}

void showAll(const Database& db)
{
    std::cout << "\n=== ТАБЛИЦЫ ===";

    beginSection("Люди", db.humanCount);
    for (size_t i = 0; i < db.humanCount; ++i)
        std::cout << db.humans[i] << '\n';

    beginSection("Предприниматели", db.entrepreneurCount);
    for (size_t i = 0; i < db.entrepreneurCount; ++i)
        std::cout << db.entrepreneurs[i] << '\n';

    beginSection("Туристы", db.touristCount);
    for (size_t i = 0; i < db.touristCount; ++i)
        std::cout << db.tourists[i] << '\n';

    beginSection("Челноки", db.chelnokCount);
    for (size_t i = 0; i < db.chelnokCount; ++i)
        std::cout << db.chelnoks[i] << '\n';
}

void editHumanRecord(Human items[], size_t count)
{
    Human* list[MAX_SIZE];
    for (size_t i = 0; i < count; ++i)
        list[i] = &items[i];

    const int index = pickIndex(list, count);
    if (index != -1)
        editHuman(items[index]);
}

void editEntrepreneurRecord(Entrepreneur items[], size_t count)
{
    Human* list[MAX_SIZE];
    for (size_t i = 0; i < count; ++i)
        list[i] = &items[i];

    const int index = pickIndex(list, count);
    if (index != -1)
        editEntrepreneur(items[index]);
}

void editTouristRecord(Tourist items[], size_t count)
{
    Human* list[MAX_SIZE];
    for (size_t i = 0; i < count; ++i)
        list[i] = &items[i];

    const int index = pickIndex(list, count);
    if (index != -1)
        editTourist(items[index]);
}

void editChelnokRecord(Chelnok items[], size_t count)
{
    Human* list[MAX_SIZE];
    for (size_t i = 0; i < count; ++i)
        list[i] = &items[i];

    const int index = pickIndex(list, count);
    if (index != -1)
        editChelnok(items[index]);
}

#include "Menu.hpp"
#include "ExceptionCodes.hpp"
#include "Exceptions.hpp"
#include "File.hpp"
#include "File_bin.hpp"
#include "File_txt.hpp"
#include "InputValidator.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace
{
std::string trim(const std::string& text)
{
    const size_t begin = text.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos)
    {
        return "";
    }

    const size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}

std::string askFileName(const char* prompt, const char* defaultName)
{
    std::cout << prompt << " [" << defaultName << "]: ";
    std::string line;
    if (!std::getline(std::cin, line))
    {
        std::cin.clear();
        return defaultName;
    }

    line = trim(line);
    return line.empty() ? defaultName : line;
}

template <typename T>
std::unique_ptr<File<T>> createFile(bool binary)
{
    if (binary)
    {
        return std::make_unique<File_bin<T>>();
    }
    return std::make_unique<File_txt<T>>();
}
} // namespace

void printStartMenu()
{
    std::cout << "\n========================================\n"
                 "      ЛАБОРАТОРНЫЕ РАБОТЫ №7-8\n"
                 "  КОНТЕЙНЕР, ИТЕРАТОР, АЛГОРИТМ. STL-КОНТЕЙНЕРЫ\n"
                 "========================================\n"
                 "Откуда загрузить данные?\n"
                 "1. Ввод с клавиатуры (пустые контейнеры)\n"
                 "2. Загрузить из текстового файла\n"
                 "3. Загрузить из бинарного файла\n"
                 "0. Выход\n\n";
}

void printMainMenu()
{
    std::cout << "\n========================================\n"
                 "              ГЛАВНОЕ МЕНЮ\n"
                 "========================================\n"
                 "1. Контейнер людей          (Container<Human>)\n"
                 "2. Контейнер предпринимателей (Container<Entrepreneur>)\n"
                 "3. Контейнер туристов       (Container<Turist>)\n"
                 "4. Контейнер челноков       (Container<Chelnok>)\n"
                 "5. Показать все контейнеры  (operator<<)\n"
                 "6. Сохранить всё в текстовый файл\n"
                 "7. Сохранить всё в бинарный файл\n"
                 "8. Загрузить всё из текстового файла\n"
                 "9. Загрузить всё из бинарного файла\n"
                 "10. STL-контейнер: стек     (std::stack, лаб. №8)\n"
                 "0. Выход\n\n";
}

void printContainerMenu(const char* typeName, size_t count)
{
    std::cout << "\n----------------------------------------\n"
              << "  Container<" << typeName << ">\n"
              << "  Элементов: " << count << "\n"
              << "----------------------------------------\n"
              << "1. Добавить в начало        (push_front)\n"
              << "2. Добавить в конец         (operator+=)\n"
              << "3. Удалить из начала        (ContainerException)\n"
              << "4. Удалить из конца         (ContainerException)\n"
              << "5. Показать по индексу      (operator[])\n"
              << "6. Показать весь контейнер  (operator<<)\n"
              << "7. Найти объект             (operator==)\n"
              << "8. Сохранить в текст        (File_txt)\n"
              << "9. Сохранить в бинарный     (File_bin)\n"
              << "10. Загрузить из текста     (File_txt)\n"
              << "11. Загрузить из бинаря     (File_bin)\n"
              << "12. Очистить контейнер      (clear)\n"
              << "13. Вывод через итератор    (Algorithm::print)\n"
              << "14. Сортировка по году рождения (Algorithm::sort)\n"
              << "15. Развернуть порядок      (Algorithm::reverse)\n"
              << "16. Самый старший           (Algorithm::max_element)\n"
              << "0. Назад в главное меню\n\n";
}


void printStlTypeMenu()
{
    std::cout << "\n----------------------------------------\n"
                 "  STL-контейнер std::stack (лаб. №8)\n"
                 "  Стек для объектов какого класса?\n"
                 "----------------------------------------\n"
                 "1. std::stack<Human>\n"
                 "2. std::stack<Entrepreneur>\n"
                 "3. std::stack<Turist>\n"
                 "4. std::stack<Chelnok>\n"
                 "0. Назад в главное меню\n\n";
}

void printStlStackMenu(const char* typeName, size_t count)
{
    std::cout << "\n----------------------------------------\n"
              << "  std::stack<" << typeName << ">\n"
              << "  Элементов: " << count << "\n"
              << "----------------------------------------\n"
              << "1. Положить на вершину      (push)\n"
              << "2. Показать вершину         (top)\n"
              << "3. Снять с вершины          (pop)\n"
              << "4. Размер и пустота         (size, empty)\n"
              << "5. Показать весь стек       (копия + pop)\n"
              << "6. Перенести из Container в stack (Iterator)\n"
              << "7. Перенести из stack в Container\n"
              << "8. Очистить стек            (pop, пока не пуст)\n"
              << "0. Назад\n\n";
}

void printExitMenu()
{
    std::cout << "\nСохранить данные перед выходом?\n"
                 "1. В текстовый файл\n"
                 "2. В бинарный файл\n"
                 "3. Выйти без сохранения\n"
                 "0. Отмена (вернуться в главное меню)\n\n";
}

void printDatabaseInfo(const Database& db)
{
    std::cout << "  Людей: " << db.humans.size() << "\n"
              << "  Предпринимателей: " << db.entrepreneurs.size() << "\n"
              << "  Туристов: " << db.turists.size() << "\n"
              << "  Челноков: " << db.chelnoks.size() << "\n";
}

bool saveAllInteractive(const Database& db, bool binary)
{
    const std::string filename = askFileName(
        binary ? "Введите имя бинарного файла" : "Введите имя текстового файла",
        binary ? "lab7_8_data.bin" : "lab7_8_data.txt");

    try
    {
        std::unique_ptr<File<Database>> file = createFile<Database>(binary);
        file->save(db, filename);

        std::cout << "Данные сохранены. Формат: " << file->formatName()
                  << ". Имя: " << filename << "\n"
                  << "Проверка: читаем файл заново...\n";

        Database loaded;
        file->load(loaded, filename);
        if (loaded != db)
        {
            throw FileException(ExceptionCodes::FILE_VERIFY_FAILED,
                                "Проверка не пройдена: данные в файле не совпадают",
                                filename.c_str());
        }

        std::cout << "Проверка пройдена: файл читается, данные совпадают.\n";
        return true;
    }
    catch (const FileException& ex)
    {
        ex.print();
        return false;
    }
}

bool loadAllInteractive(Database& db, bool binary)
{
    const std::string filename = askFileName(
        binary ? "Введите имя бинарного файла" : "Введите имя текстового файла",
        binary ? "lab7_8_data.bin" : "lab7_8_data.txt");

    try
    {
        std::unique_ptr<File<Database>> file = createFile<Database>(binary);

        Database loaded;
        file->load(loaded, filename);
        db = std::move(loaded);

        std::cout << "Данные загружены. Формат: " << file->formatName()
                  << ". Имя: " << filename << "\n";
        printDatabaseInfo(db);
        return true;
    }
    catch (const FileException& ex)
    {
        ex.print();
        return false;
    }
}

bool chooseStartSource(Database& db)
{
    while (true)
    {
        printStartMenu();
        const int source = InputValidator::readInt("Выберите источник данных: ", 0, 3);

        switch (source)
        {
        case 0:
            return false;
        case 1:
            return true;
        case 2:
            if (loadAllInteractive(db, false))
            {
                return true;
            }
            break;
        case 3:
            if (loadAllInteractive(db, true))
            {
                return true;
            }
            break;
        }
    }
}

bool askExitAndSave(const Database& db)
{
    while (true)
    {
        printExitMenu();
        const int choice = InputValidator::readInt("Выберите действие: ", 0, 3);

        if (choice == 0)
        {
            return false;
        }
        if (choice == 3)
        {
            return true;
        }
        if (saveAllInteractive(db, choice == 2))
        {
            return true;
        }
    }
}

template <typename T>
void saveContainerInteractive(const Container<T>& container, bool binary)
{
    const std::string filename = askFileName(
        binary ? "Введите имя бинарного файла контейнера" : "Введите имя текстового файла контейнера",
        binary ? "lab7_8_container.bin" : "lab7_8_container.txt");

    try
    {
        std::unique_ptr<File<Container<T>>> file = createFile<Container<T>>(binary);
        file->save(container, filename);

        std::cout << "Контейнер сохранён. Формат: " << file->formatName()
                  << ". Имя: " << filename << "\n"
                  << "Проверка: читаем файл заново...\n";

        Container<T> loaded;
        file->load(loaded, filename);
        if (loaded != container)
        {
            throw FileException(ExceptionCodes::FILE_VERIFY_FAILED,
                                "Проверка не пройдена: данные в файле не совпадают",
                                filename.c_str());
        }

        std::cout << "Проверка пройдена: контейнер читается, данные совпадают.\n";
    }
    catch (const FileException& ex)
    {
        ex.print();
    }
}

template <typename T>
void loadContainerInteractive(Container<T>& container, bool binary)
{
    const std::string filename = askFileName(
        binary ? "Введите имя бинарного файла контейнера" : "Введите имя текстового файла контейнера",
        binary ? "lab7_8_container.bin" : "lab7_8_container.txt");

    try
    {
        std::unique_ptr<File<Container<T>>> file = createFile<Container<T>>(binary);

        Container<T> loaded;
        file->load(loaded, filename);
        container = std::move(loaded);

        std::cout << "Контейнер загружен. Формат: " << file->formatName()
                  << ". Имя: " << filename << "\n"
                  << "Элементов в контейнере: " << container.size() << "\n";
    }
    catch (const FileException& ex)
    {
        ex.print();
    }
}

template void saveContainerInteractive<Human>(const Container<Human>&, bool);
template void saveContainerInteractive<Entrepreneur>(const Container<Entrepreneur>&, bool);
template void saveContainerInteractive<Turist>(const Container<Turist>&, bool);
template void saveContainerInteractive<Chelnok>(const Container<Chelnok>&, bool);

template void loadContainerInteractive<Human>(Container<Human>&, bool);
template void loadContainerInteractive<Entrepreneur>(Container<Entrepreneur>&, bool);
template void loadContainerInteractive<Turist>(Container<Turist>&, bool);
template void loadContainerInteractive<Chelnok>(Container<Chelnok>&, bool);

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
                 "        ЛАБОРАТОРНАЯ РАБОТА №6\n"
                 "       ТЕКСТОВЫЕ И БИНАРНЫЕ ФАЙЛЫ\n"
                 "========================================\n"
                 "Откуда загрузить данные?\n"
                 "1. Ввод с клавиатуры (пустые очереди)\n"
                 "2. Загрузить из текстового файла\n"
                 "3. Загрузить из бинарного файла\n"
                 "0. Выход\n\n";
}

void printMainMenu()
{
    std::cout << "\n========================================\n"
                 "              ГЛАВНОЕ МЕНЮ\n"
                 "========================================\n"
                 "1. Очередь людей            (Deque<Human>)\n"
                 "2. Очередь предпринимателей (Deque<Entrepreneur>)\n"
                 "3. Очередь туристов         (Deque<Turist>)\n"
                 "4. Очередь челноков         (Deque<Chelnok>)\n"
                 "5. Показать все очереди     (operator<<)\n"
                 "6. Сохранить всё в текстовый файл\n"
                 "7. Сохранить всё в бинарный файл\n"
                 "8. Загрузить всё из текстового файла\n"
                 "9. Загрузить всё из бинарного файла\n"
                 "0. Выход\n\n";
}

void printQueueMenu(const char* typeName, size_t count)
{
    std::cout << "\n----------------------------------------\n"
              << "  Deque<" << typeName << ">\n"
              << "  Элементов: " << count << "\n"
              << "----------------------------------------\n"
              << "1. Добавить в начало        (push_front)\n"
              << "2. Добавить в конец         (operator+=)\n"
              << "3. Удалить из начала        (ContainerException)\n"
              << "4. Удалить из конца         (ContainerException)\n"
              << "5. Показать по индексу      (operator[])\n"
              << "6. Показать всю очередь     (operator<<)\n"
              << "7. Найти объект             (operator==)\n"
              << "8. Сохранить в текст        (File_txt)\n"
              << "9. Сохранить в бинарный     (File_bin)\n"
              << "10. Загрузить из текста     (File_txt)\n"
              << "11. Загрузить из бинаря     (File_bin)\n"
              << "12. Очистить очередь        (clear)\n"
              << "0. Назад в главное меню\n\n";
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
        binary ? "lab6_data.bin" : "lab6_data.txt");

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
        binary ? "lab6_data.bin" : "lab6_data.txt");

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
void saveQueueInteractive(const Deque<T>& queue, bool binary)
{
    const std::string filename = askFileName(
        binary ? "Введите имя бинарного файла очереди" : "Введите имя текстового файла очереди",
        binary ? "lab6_queue.bin" : "lab6_queue.txt");

    try
    {
        std::unique_ptr<File<Deque<T>>> file = createFile<Deque<T>>(binary);
        file->save(queue, filename);

        std::cout << "Очередь сохранена. Формат: " << file->formatName()
                  << ". Имя: " << filename << "\n"
                  << "Проверка: читаем файл заново...\n";

        Deque<T> loaded;
        file->load(loaded, filename);
        if (loaded != queue)
        {
            throw FileException(ExceptionCodes::FILE_VERIFY_FAILED,
                                "Проверка не пройдена: данные в файле не совпадают",
                                filename.c_str());
        }

        std::cout << "Проверка пройдена: очередь читается, данные совпадают.\n";
    }
    catch (const FileException& ex)
    {
        ex.print();
    }
}

template <typename T>
void loadQueueInteractive(Deque<T>& queue, bool binary)
{
    const std::string filename = askFileName(
        binary ? "Введите имя бинарного файла очереди" : "Введите имя текстового файла очереди",
        binary ? "lab6_queue.bin" : "lab6_queue.txt");

    try
    {
        std::unique_ptr<File<Deque<T>>> file = createFile<Deque<T>>(binary);

        Deque<T> loaded;
        file->load(loaded, filename);
        queue = std::move(loaded);

        std::cout << "Очередь загружена. Формат: " << file->formatName()
                  << ". Имя: " << filename << "\n"
                  << "Элементов в очереди: " << queue.size() << "\n";
    }
    catch (const FileException& ex)
    {
        ex.print();
    }
}

template void saveQueueInteractive<Human>(const Deque<Human>&, bool);
template void saveQueueInteractive<Entrepreneur>(const Deque<Entrepreneur>&, bool);
template void saveQueueInteractive<Turist>(const Deque<Turist>&, bool);
template void saveQueueInteractive<Chelnok>(const Deque<Chelnok>&, bool);

template void loadQueueInteractive<Human>(Deque<Human>&, bool);
template void loadQueueInteractive<Entrepreneur>(Deque<Entrepreneur>&, bool);
template void loadQueueInteractive<Turist>(Deque<Turist>&, bool);
template void loadQueueInteractive<Chelnok>(Deque<Chelnok>&, bool);

#include "Edit.hpp"

static String readStr(const char* text)
{
    String s;
    std::cout << text;
    std::cin >> s;
    return s;
}

static void editTaxes(Entrepreneur& e)
{
    if (read_int(std::cin, "1 - добавить, 2 - перезаписать: ") == 2)
        e.setTaxPayments({});
    int n = read_int(std::cin, "Сколько платежей: ");
    for (int i = 0; i < n; ++i)
    {
        String d = readStr("Дата: ");
        e.addTaxPayment(d, read_double(std::cin, "Сумма: "));
    }
}

static void editCrossings(Tourist& t)
{
    if (read_int(std::cin, "1 - добавить, 2 - перезаписать: ") == 2)
        t.setBorderCrossings({});
    int n = read_int(std::cin, "Сколько пересечений: ");
    for (int i = 0; i < n; ++i)
    {
        String d = readStr("Дата: ");
        t.addBorderCrossing(d, readStr("Страна: "));
    }
}

void editHuman(Human& h)
{
    while (true)
    {
        std::cout << "\n" << h
                  << "\nИзменить: 1.Имя  2.Фамилия  3.Отчество  4.Год  0.Назад\n";

        int ch = read_int(std::cin, "Поле: ");
        if (ch == 0) break;

        switch (ch)
        {
        case 1: h.setFirstName(readStr("Новое имя: ")); break;
        case 2: h.setLastName(readStr("Новая фамилия: ")); break;
        case 3: h.setPatronymic(readStr("Новое отчество: ")); break;
        case 4: h.setBirthYear(read_int(std::cin, "Новый год рождения: ")); break;
        default: std::cout << "Нет такого пункта.\n"; break;
        }
    }
}

void editEntrepreneur(Entrepreneur& e)
{
    while (true)
    {
        std::cout << "\n" << e
                  << "\nИзменить: 1.Имя  2.Фамилия  3.Отчество  4.Год  5.Лицензия  6.Адрес рег.\n"
                  << "          7.УНН  8.Налоги   0.Назад\n";

        int ch = read_int(std::cin, "Поле: ");
        if (ch == 0) break;

        switch (ch)
        {
        case 1: e.setFirstName(readStr("Новое имя: ")); break;
        case 2: e.setLastName(readStr("Новая фамилия: ")); break;
        case 3: e.setPatronymic(readStr("Новое отчество: ")); break;
        case 4: e.setBirthYear(read_int(std::cin, "Новый год рождения: ")); break;
        case 5: e.setLicenseNumber(readStr("Новая лицензия: ")); break;
        case 6: e.setRegAddress(readStr("Новый адрес регистрации: ")); break;
        case 7: e.setUnn(readStr("Новый УНН: ")); break;
        case 8: editTaxes(e); break;
        default: std::cout << "Нет такого пункта.\n"; break;
        }
    }
}

void editTourist(Tourist& t)
{
    while (true)
    {
        std::cout << "\n" << t
                  << "\nИзменить: 1.Имя  2.Фамилия  3.Отчество  4.Год  5.Паспорт  6.Границы  0.Назад\n";

        int ch = read_int(std::cin, "Поле: ");
        if (ch == 0) break;

        switch (ch)
        {
        case 1: t.setFirstName(readStr("Новое имя: ")); break;
        case 2: t.setLastName(readStr("Новая фамилия: ")); break;
        case 3: t.setPatronymic(readStr("Новое отчество: ")); break;
        case 4: t.setBirthYear(read_int(std::cin, "Новый год рождения: ")); break;
        case 5: t.setPassportData(readStr("Новый паспорт: ")); break;
        case 6: editCrossings(t); break;
        default: std::cout << "Нет такого пункта.\n"; break;
        }
    }
}

void editChelnok(Chelnok& c)
{
    while (true)
    {
        std::cout << "\n" << c
                  << "\nИзменить: 1.Имя  2.Фамилия  3.Отчество  4.Год  5.Лицензия  6.Адрес рег.\n"
                  << "          7.УНН  8.Налоги   9.Паспорт   10.Границы  11.Адреса закупок  0.Назад\n";

        int ch = read_int(std::cin, "Поле: ");
        if (ch == 0) break;

        switch (ch)
        {
        case 1: c.setFirstName(readStr("Новое имя: ")); break;
        case 2: c.setLastName(readStr("Новая фамилия: ")); break;
        case 3: c.setPatronymic(readStr("Новое отчество: ")); break;
        case 4: c.setBirthYear(read_int(std::cin, "Новый год рождения: ")); break;
        case 5: c.setLicenseNumber(readStr("Новая лицензия: ")); break;
        case 6: c.setRegAddress(readStr("Новый адрес регистрации: ")); break;
        case 7: c.setUnn(readStr("Новый УНН: ")); break;
        case 8: editTaxes(c); break;
        case 9: c.setPassportData(readStr("Новый паспорт: ")); break;
        case 10: editCrossings(c); break;
        case 11:
        {
            if (read_int(std::cin, "1 - добавить, 2 - перезаписать: ") == 2)
                c.setPurchaseAddresses({});
            int n = read_int(std::cin, "Сколько адресов: ");
            for (int i = 0; i < n; ++i)
                c.addPurchaseAddress(readStr("Адрес: "));
            break;
        }
        default: std::cout << "Нет такого пункта.\n"; break;
        }
    }
}
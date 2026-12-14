#include <iostream>
#include <limits>
#include "MyString.h"

int main()
{
    while (true)
    {
        String a;                                                            // Ввод строк не длиннее 80
        String b;
        String c;
        std::cout << "Vvedite a (do 80 simvolov): ";
        std::cin >> a;                                                       // лимит 80 внутри operator>>
        std::cout << "Vvedite b (do 80 simvolov): ";
        std::cin >> b;
        std::cout << "Vvedite c (do 80 simvolov): ";
        std::cin >> c;

        String copy(a);                                                      // Копия для проверки конструктора копирования
        std::cout << "copy = " << copy << "\n";

        std::cout << "a = " << a << "\n";
        std::cout << "b = " << b << "\n";

        String sum = a + b;                                                  // Сложение и присваивание
        std::cout << "a + b = " << sum << "\n";
        sum += "!";                                                          // накопление через operator+=
        std::cout << "sum += ! = " << sum << "\n";

        String d = a + b - c + a[0];                                         // Много операций за раз
        std::cout << "d = a + b - c + a[0] = " << d << "\n";
        
        std::cout << (d = (sum += "BGUIR:" + (a < b ? ++a : --b) - c + a(0, 2) + b[0])) << "\n";

        std::cout << "sum - b = " << sum - b << "\n";                        // Вычитание первого вхождения

        std::cout << "a(1,3) = " << a(1, 3) << "\n";                         // Подстрока и индекс
        try                                                                  // показ обработки исключений
        {
            std::cout << "a[1] = " << a[1] << "\n";
        }
        catch (const std::exception& e)
        {
            std::cout << "oshibka indeksa: " << e.what() << "\n";
        }

        std::cout << "++a = " << ++a << "\n";                                // Кодирование сдвигом на 1
        std::cout << "--a = " << --a << "\n";

        if (a < b)                                                           // Сравнение через if-else
            std::cout << "a < b\n";
        else
            std::cout << "a >= b\n";

        String* p = new String("test");                                      // new/delete
        std::cout << "*p = " << *p << "\n";
        delete p;

        int choice = 0;                                                      // Повтор или выход
        std::cout << "1 - zanovo, 0 - exit: ";
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // съесть остаток строки
        if (choice == 0)                                                     // выход, иначе заново
            break;
    }

    return 0;
}

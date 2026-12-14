#include "Line.h"

using std::cout;
using std::cin;
using std::endl;

int main() 
{   
    int flag {1};                               // Условие продолжения цикла

    while(flag)
    {
        Line strOne;                            // Первый объект строки
        Line strTwo;                            // Второй объект строки
        
        cout << "Enter the first line(max 80 symbols):" << endl;
        cin >> strOne;                          // Потоковый ввод первой строки
        cout << "Enter the two line(max 80 symbols):" << endl;
        cin >> strTwo;                          // Потоковый ввод второй строки

        Line folderStr(strOne.concat(strTwo));  // Сложение через перегруженный оператор +

        cout << "Addition complete: " << endl;
        cout << folderStr << endl;              // Вывод объединенной строки
        cout << "To start over, enter 1: ";
        cin >> flag;                            // Чтение ответа пользователя
        cin.ignore();                           // Очистка переноса строки из потока cin
    }

    return 0;                                   // Успешный код возврата
}
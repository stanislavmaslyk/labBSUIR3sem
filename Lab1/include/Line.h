#pragma once
#include <iostream>

class Line 
{
private:
    char *line;                                 // Указатель на массив символов в куче
    unsigned character_count;                   // Количество символов без учета '\0'

public:
    Line();                                     // Конструктор по умолчанию (пустая строка)
    Line(const char *str);                      // Конструктор c параметром, когда передаем строку
    Line(const Line& other);                    // Конструктор копирования
    Line& operator=(const Line& other);         // Оператор присваивания
    ~Line();                                    // Деструктор (освобождение памяти)

    const char* get_line() const;               // Геттер константного указателя на данные
    void set_line(const char *str);             // Безопасная установка новой строки(сеттер)
    Line concat(const Line& str) const;         // Конкатенация двух строк
    
};

std::ostream& operator<<(std::ostream& os, const Line& str); // Вывод объекта в поток

std::istream& operator>>(std::istream& is, Line& str);       // Ввод объекта из потока
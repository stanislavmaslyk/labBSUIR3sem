#pragma once

#include <iostream>
#include <cstddef>

class String
{
private:
    void init_empty();
    void copy_from(const char* s);
    void free_memory();
    char* str;
    int length;

public:
    static const int MAX_LEN = 80;                                         

    String();                                                              
    explicit String(const char* s);                                        
    String(const String& other);                                           
    String(String&& other);
    ~String();                                                             
    String& operator=(const String& other);                                
    String& operator=(String&& other);
    String& operator=(const char* s);

    String operator+(const String& other) const;                           
    String operator+(const char* other) const;
    String operator+(char ch) const;
    friend String operator+(const char* left, const String& right);        
    friend String operator+(char left, const String& right);
    String& operator+=(const String& other);                               
    String& operator+=(const char* other);
    String& operator+=(char ch);

    String operator-(const String& other) const;                           
    String operator-(const char* other) const;
    String operator-(char ch) const;
    String& operator-=(const String& other);                               // нет в списке, заготовка для защиты
    String& operator-=(const char* other);
    String& operator-=(char ch);

    String& operator++();                                                  // Кодирование сдвигом на 1
    String& operator--();
    String operator++(int);                                                // постфикс возвращает старое значение
    String operator--(int);

    bool operator<(const String& other) const;                             // Сравнение по алфавиту
    bool operator>(const String& other) const;
    bool operator<=(const String& other) const;
    bool operator>=(const String& other) const;
    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;
    bool operator<(const char* other) const;                               // справа const, слева String
    bool operator>(const char* other) const;
    bool operator<=(const char* other) const;
    bool operator>=(const char* other) const;
    bool operator==(const char* other) const;
    bool operator!=(const char* other) const;
    friend bool operator<(const char* left, const String& right);          // Сравнение friend: слева не String
    friend bool operator>(const char* left, const String& right);
    friend bool operator<=(const char* left, const String& right);
    friend bool operator>=(const char* left, const String& right);
    friend bool operator==(const char* left, const String& right);
    friend bool operator!=(const char* left, const String& right);

    char& operator[](int index);                                           // Индекс и подстрока: []
    const char& operator[](int index) const;                               // const-вариант для чтения
    String operator()(int start, int len) const;                           // подстрока с клампом по концу

    void* operator new(size_t size);                                       // new/delete
    void operator delete(void* ptr);
    void operator delete(void* ptr, size_t size);

    friend std::ostream& operator<<(std::ostream& os, const String& obj);  // Ввод-вывод friend: слева поток
    friend std::istream& operator>>(std::istream& is, String& obj);

    int get_length() const
    {
        return length;
    }
    const char* get_str() const
    {
        return str;
    }
    bool empty() const
    {
        return length == 0;
    }
};

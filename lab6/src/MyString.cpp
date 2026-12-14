#include "MyString.h"
#include <string.h>
#include <stdexcept>
#include <limits>
#include <new>
#include <cstdlib>
#include <algorithm>

void String::init_empty()
{
    str = new char[1];
    str[0] = '\0';
    length = 0;
}

void String::copy_from(const char* s)
{
    if (!s)
    {
        init_empty();
    }
    else
    {
        length = static_cast<int>(strlen(s));
        str = new char[length + 1];
        strcpy(str, s);
    }
}

void String::free_memory()
{
    delete[] str;
    str = nullptr;
}

static void reset_to_empty(char*& s, int& len)
{
    s = new char[1];
    s[0] = '\0';
    len = 0;
}

String::String()                                                          // Конструкторы и присваивание
{
    init_empty();
}

String::String(const char* s)
{
    if (!s)
    {
        init_empty();
    }
    else
    {
        copy_from(s);
    }
}

String::String(const String& other)                                       // глубокое копирование буфера
{
    copy_from(other.str);
}

String::String(String&& other)
    : str(other.str)
    , length(other.length)
{
    reset_to_empty(other.str, other.length);
}

String::~String()
{
    delete[] str;
}

String& String::operator=(const String& other)
{
    if (this != &other)                                                   // защита от самоприсваивания
    {
        free_memory();
        copy_from(other.str);
    }
    return *this;
}

String& String::operator=(String&& other)
{
    if (this != &other)
    {
        free_memory();
        str = other.str;
        length = other.length;
        reset_to_empty(other.str, other.length);
    }
    return *this;
}

String& String::operator=(const char* s)
{
    free_memory();
    copy_from(s);
    return *this;
}

String String::operator+(const String& other) const
{
    String result;
    delete[] result.str;                                                  // сброс буфера от конструктора, иначе утечка
    result.length = length + other.length;
    result.str = new char[result.length + 1];
    strcpy(result.str, str);
    strcat(result.str, other.str);
    return result;
}

String String::operator+(const char* other) const
{
    if (!other || !*other)
    {
        return *this;
    }
    String result;
    delete[] result.str;
    int other_len = static_cast<int>(strlen(other));
    result.length = length + other_len;
    result.str = new char[result.length + 1];
    strcpy(result.str, str);
    strcat(result.str, other);
    return result;
}

String String::operator+(char ch) const
{
    String result;
    delete[] result.str;
    result.length = length + 1;
    result.str = new char[result.length + 1];
    strcpy(result.str, str);
    result.str[length] = ch;
    result.str[result.length] = '\0';
    return result;
}

String operator+(const char* left, const String& right)                   // friend: слева не String, членом нельзя
{
    if (!left || !*left)
    {
        return right;
    }
    String result;
    delete[] result.str;
    int left_len = static_cast<int>(strlen(left));
    result.length = left_len + right.length;
    result.str = new char[result.length + 1];
    strcpy(result.str, left);
    strcat(result.str, right.str);
    return result;
}

String operator+(char left, const String& right)
{
    String result;
    delete[] result.str;
    result.length = 1 + right.length;
    result.str = new char[result.length + 1];
    result.str[0] = left;
    strcpy(result.str + 1, right.str);
    return result;
}

String& String::operator+=(const String& other)                           // переиспользование operator+
{
    *this = *this + other;
    return *this;
}

String& String::operator+=(const char* other)
{
    *this = *this + other;
    return *this;
}

String& String::operator+=(char ch)
{
    *this = *this + ch;
    return *this;
}

static const char* find_substr(const char* haystack, const char* needle)
{
    if (!haystack || !needle || !*needle)
    {
        return nullptr;
    }
    return strstr(haystack, needle);
}

String String::operator-(const String& other) const
{
    if (other.empty())
    {
        return *this;
    }
    return *this - other.str;                                             // переиспользование перегрузки с const char*
}

String String::operator-(const char* other) const
{
    if (!other || !*other)
    {
        return *this;
    }
    const char* pos = find_substr(str, other);
    if (!pos)
    {
        return *this;
    }
    String result;
    delete[] result.str;
    int other_len = static_cast<int>(strlen(other));
    int before_len = static_cast<int>(pos - str);
    int after_len = length - before_len - other_len;
    result.length = before_len + after_len;
    result.str = new char[result.length + 1];
    if (before_len > 0)
    {
        strncpy(result.str, str, before_len);
    }
    if (after_len > 0)
    {
        strcpy(result.str + before_len, pos + other_len);
    }
    result.str[result.length] = '\0';
    return result;
}

String String::operator-(char ch) const
{
    const char* pos = strchr(str, ch);
    if (!pos)
    {
        return *this;
    }
    String result;
    delete[] result.str;
    int before_len = static_cast<int>(pos - str);
    int after_len = length - before_len - 1;
    result.length = before_len + after_len;
    result.str = new char[result.length + 1];
    if (before_len > 0)
    {
        strncpy(result.str, str, before_len);
    }
    if (after_len > 0)
    {
        strcpy(result.str + before_len, pos + 1);
    }
    result.str[result.length] = '\0';
    return result;
}

String& String::operator-=(const String& other)
{
    *this = *this - other;
    return *this;
}

String& String::operator-=(const char* other)
{
    *this = *this - other;
    return *this;
}

String& String::operator-=(char ch)
{
    *this = *this - ch;
    return *this;
}

String& String::operator++()                                              // Кодирование сдвигом на 1
{
    for (int i = 0; i < length; ++i)
    {
        str[i] = static_cast<char>(str[i] + 1);
    }
    return *this;
}

String& String::operator--()
{
    for (int i = 0; i < length; ++i)
    {
        str[i] = static_cast<char>(str[i] - 1);
    }
    return *this;
}

String String::operator++(int)                                            // постфикс: копия старого, потом сдвиг
{
    String temp(*this);
    ++(*this);
    return temp;
}

String String::operator--(int)
{
    String temp(*this);
    --(*this);
    return temp;
}

bool String::operator<(const String& other) const                         // Сравнение по алфавиту
{
    return strcmp(str, other.str) < 0;
}

bool String::operator>(const String& other) const
{
    return strcmp(str, other.str) > 0;
}

bool String::operator<=(const String& other) const
{
    return strcmp(str, other.str) <= 0;
}

bool String::operator>=(const String& other) const
{
    return strcmp(str, other.str) >= 0;
}

bool String::operator==(const String& other) const
{
    return strcmp(str, other.str) == 0;
}

bool String::operator!=(const String& other) const
{
    return strcmp(str, other.str) != 0;
}

static const char* safe_cstr(const char* s)                               // nullptr как пустая строка
{
    return s ? s : "";
}

bool String::operator<(const char* other) const
{
    return strcmp(str, safe_cstr(other)) < 0;
}

bool String::operator>(const char* other) const
{
    return strcmp(str, safe_cstr(other)) > 0;
}

bool String::operator<=(const char* other) const
{
    return strcmp(str, safe_cstr(other)) <= 0;
}

bool String::operator>=(const char* other) const
{
    return strcmp(str, safe_cstr(other)) >= 0;
}

bool String::operator==(const char* other) const
{
    return strcmp(str, safe_cstr(other)) == 0;
}

bool String::operator!=(const char* other) const
{
    return strcmp(str, safe_cstr(other)) != 0;
}

bool operator<(const char* left, const String& right)
{
    return strcmp(safe_cstr(left), right.str) < 0;
}

bool operator>(const char* left, const String& right)
{
    return strcmp(safe_cstr(left), right.str) > 0;
}

bool operator<=(const char* left, const String& right)
{
    return strcmp(safe_cstr(left), right.str) <= 0;
}

bool operator>=(const char* left, const String& right)
{
    return strcmp(safe_cstr(left), right.str) >= 0;
}

bool operator==(const char* left, const String& right)
{
    return strcmp(safe_cstr(left), right.str) == 0;
}

bool operator!=(const char* left, const String& right)
{
    return strcmp(safe_cstr(left), right.str) != 0;
}

char& String::operator[](int index)                                       // Индекс с проверкой границ
{
    if (index < 0 || index >= length)
    {
        throw std::out_of_range("String::operator[]: index out of range");
    }
    return str[index];
}

const char& String::operator[](int index) const
{
    if (index < 0 || index >= length)
    {
        throw std::out_of_range("String::operator[]: index out of range");
    }
    return str[index];
}

String String::operator()(int start, int len) const                       // Подстрока с клампом по концу
{
    if (start < 0 || start >= length || len <= 0)
    {
        return String();
    }
    int actual_len = std::min(len, length - start);                       // кламп по концу строки
    String result;
    delete[] result.str;
    result.length = actual_len;
    result.str = new char[result.length + 1];
    strncpy(result.str, str + start, actual_len);
    result.str[actual_len] = '\0';
    return result;
}

void* String::operator new(size_t size)
{
    void* ptr = std::malloc(size);
    if (!ptr)
    {
        throw std::bad_alloc();
    }
    return ptr;
}

void String::operator delete(void* ptr)
{
    std::free(ptr);
}

void String::operator delete(void* ptr, size_t)
{
    std::free(ptr);
}

std::ostream& operator<<(std::ostream& os, const String& obj)             // прямой доступ к private через friend
{
    return os << obj.str;
}

std::istream& operator>>(std::istream& is, String& obj)                   // Ввод с лимитом 80 и отбросом хвоста
{
    char buffer[String::MAX_LEN + 1];
    is.getline(buffer, String::MAX_LEN + 1);
    if (is.fail() && !is.eof())
    {
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    obj = buffer;                                                         // через operator=
    return is;
}
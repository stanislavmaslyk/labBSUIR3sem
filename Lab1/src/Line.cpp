#include "Line.h"

namespace
{
    unsigned calculate_length(const char *str)
    {
        if(str == nullptr)                      // Защита от передачи нулевого указателя
            return 0;
        
        unsigned length = 0;                    // Счетчик длины
        while(str[length] != '\0')              // Проход до терминального нуля
            length++;

        return length;                          // Возврат длины строки
    }
}

Line::Line() : character_count(0)
{
    line = new char[1] {'\0'};                  // Инвариант: line никогда не равен nullptr
}

Line::Line(const char *str) : Line()
{
    set_line(str);                              // Делегирование безопасной инициализации
}

Line::Line(const Line& other) : character_count(other.character_count)
{
    line = new char[character_count + 1];       // Собственный буфер под копию
    for(unsigned i = 0; i < character_count; i++)
        line[i] = other.line[i];                // Посимвольное копирование данных
    line[character_count] = '\0';               // Завершающий ноль
}

Line& Line::operator=(const Line& other)
{
    if(this != &other)                          // Защита от самоприсваивания
    {
        char* new_line = new char[other.character_count + 1]; // Новый буфер до удаления старого
        for(unsigned i = 0; i < other.character_count; i++)
            new_line[i] = other.line[i];        // Копирование данных источника
        new_line[other.character_count] = '\0'; // Завершающий ноль

        delete[] line;                          // Освобождение старой памяти
        line = new_line;                        
        character_count = other.character_count; 
    }
    return *this;                               // Возврат для цепочек a = b = c
}

Line::~Line()
{
    delete[] line;                              // Возврат памяти куче
}

const char* Line::get_line() const
{
    return line;                                // Безопасный возврат валидной строки
}

void Line::set_line(const char* str)
{   
    unsigned new_count = calculate_length(str); // Расчет длины входящих данных
    char* new_line = new char[new_count + 1];   // Подготовка нового независимого буфера

    for(unsigned i = 0; i < new_count; i++)
        new_line[i] = str[i];                   // Чтение данных до удаления старого буфера
    new_line[new_count] = '\0';                 // Завершающий ноль

    delete[] line;                              // Безопасное удаление старой памяти
    line = new_line;                            // Прием владения новым адресом
    character_count = new_count;                // Обновление счетчика длины
}

Line Line::concat(const Line& str) const
{
    char* new_str = new char[character_count + str.character_count + 1]; // Буфер под две строки

    for(unsigned i = 0; i < character_count; i++)
        new_str[i] = line[i];                   // Копирование символов левого операнда

    for(unsigned i = character_count; i < character_count + str.character_count; i++)
        new_str[i] = str.line[i - character_count]; // Копирование символов правого операнда

    new_str[character_count + str.character_count] = '\0'; // Завершение строки нулем

    Line formed_str(new_str);                   // Создание объекта результата
    delete[] new_str;                           // Очистка временного промежуточного буфера
    return formed_str;                          // Возврат объекта
}

std::ostream& operator<<(std::ostream& os, const Line& str) 
{
    return os << str.get_line();                // Прямой вывод
}

std::istream& operator>>(std::istream& is, Line& str)
{
    const unsigned BUFFER_SIZE = 80;            // Заранее выделенный размер буфера
    char buffer[BUFFER_SIZE];                   // Память выделена на стеке заранее

    if(is.getline(buffer, BUFFER_SIZE))         // Чтение строки с пробелами до переноса '\n'
        str.set_line(buffer);                   // Запись в объект (выделит точный размер)
    
    return is;                                  // Возврат ссылки на поток
}
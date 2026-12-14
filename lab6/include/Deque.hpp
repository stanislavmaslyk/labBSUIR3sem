#pragma once

#include <cstddef>
#include <iostream>

// Шаблонная двунаправленная очередь.
// Объявления методов находятся здесь, реализации — в src/Deque.cpp.
// Для используемых типов в конце Deque.cpp сделаны явные инстанцирования.
template <typename T>
class Deque
{
private:
    struct Node
    {
        T data;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node(const T& val);
        Node(T&& val);
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    size_t count = 0;

public:
    Deque() = default;

    Deque(const Deque& other);
    Deque(Deque&& other) noexcept;
    ~Deque();

    Deque& operator=(const Deque& other);
    Deque& operator=(Deque&& other) noexcept;

    void push_back(const T& value);
    void push_front(const T& value);

    Deque& operator+=(const T& value);
    Deque& operator+=(T&& value);

    void pop_front();
    void pop_back();

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    T& front();
    T& back();

    int find(const T& value) const;

    bool operator==(const Deque& other) const;
    bool operator!=(const Deque& other) const;

    size_t size() const;
    bool empty() const;
    void clear();

    // Текстовая и бинарная сериализация (реализация — в Deque.cpp).
    void writeText(std::ostream& os) const;
    bool readText(std::istream& is);
    void writeBinary(std::ostream& os) const;
    bool readBinary(std::istream& is);

    void print(std::ostream& os = std::cout) const;
};

// Вывод очереди. Реализация — в Deque.cpp.
template <typename T>
std::ostream& operator<<(std::ostream& os, const Deque<T>& q);

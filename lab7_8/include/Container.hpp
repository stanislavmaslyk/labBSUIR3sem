#pragma once

#include "Iterator.hpp"

#include <cstddef>
#include <iostream>

// Контейнер (лаб. №7): двусвязный список. Обход — Iterator, операции — Algorithm.
// Объявления здесь, реализации — в src/Container.cpp.

template <typename T>
class Container
{
    friend class Iterator<T>;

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
    using iterator = Iterator<T>;

    Container() = default;

    Container(const Container& other);
    Container(Container&& other) noexcept;
    ~Container();

    Container& operator=(const Container& other);
    Container& operator=(Container&& other) noexcept;

    void push_back(const T& value);
    void push_front(const T& value);

    Container& operator+=(const T& value);
    Container& operator+=(T&& value);

    void pop_front();
    void pop_back();

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    T& front();
    T& back();

    int find(const T& value) const;

    bool operator==(const Container& other) const;
    bool operator!=(const Container& other) const;

    size_t size() const;
    bool empty() const;
    void clear();

    Iterator<T> begin();
    Iterator<T> end();
    Iterator<T> begin() const;
    Iterator<T> end() const;

    // Сериализация из лабораторной №6
    void writeText(std::ostream& os) const;
    bool readText(std::istream& is);
    void writeBinary(std::ostream& os) const;
    bool readBinary(std::istream& is);

    void print(std::ostream& os = std::cout) const;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Container<T>& q);

#pragma once

#include <cstddef>

// Итератор (лаб. №7): двунаправленный, как у std::list.
// Объявления здесь, реализации — в src/Iterator.cpp.

template <typename T>
class Container;

template <typename T>
struct Node;

template <typename T>
class Iterator
{
    friend class Container<T>;

private:
    using NodeType = ::Node<T>;

    NodeType* current = nullptr;          // nullptr — это end()
    const Container<T>* owner = nullptr;  // нужен для --end()

    Iterator(NodeType* node, const Container<T>* container);

public:
    Iterator() = default;

    T& operator*() const;
    T* operator->() const;

    Iterator& operator++();
    Iterator operator++(int);
    Iterator& operator--();
    Iterator operator--(int);

    bool operator==(const Iterator& other) const;
    bool operator!=(const Iterator& other) const;
};

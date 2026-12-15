#include "Iterator.hpp"
#include "Container.hpp"
#include "Chelnok.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"

template <typename T>
Iterator<T>::Iterator(NodeType* node, const Container<T>* container)
    : current(node), owner(container)
{
}

template <typename T>
T& Iterator<T>::operator*() const
{
    return current->data;
}

template <typename T>
T* Iterator<T>::operator->() const
{
    return &current->data;
}

template <typename T>
Iterator<T>& Iterator<T>::operator++()
{
    if (current != nullptr)
    {
        current = current->next;
    }
    return *this;
}

template <typename T>
Iterator<T> Iterator<T>::operator++(int)
{
    Iterator<T> old = *this;
    ++(*this);
    return old;
}

template <typename T>
Iterator<T>& Iterator<T>::operator--()
{
    if (current == nullptr) // --end()
    {
        if (owner != nullptr)
        {
            current = owner->tail;
        }
    }
    else
    {
        current = current->prev;
    }
    return *this;
}

template <typename T>
Iterator<T> Iterator<T>::operator--(int)
{
    Iterator<T> old = *this;
    --(*this);
    return old;
}

template <typename T>
bool Iterator<T>::operator==(const Iterator& other) const
{
    return current == other.current;
}

template <typename T>
bool Iterator<T>::operator!=(const Iterator& other) const
{
    return !(*this == other);
}

// Явные инстанцирования
template class Iterator<Human>;
template class Iterator<Entrepreneur>;
template class Iterator<Turist>;
template class Iterator<Chelnok>;

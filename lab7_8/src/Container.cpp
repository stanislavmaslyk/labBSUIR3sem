#include "Container.hpp"
#include "Algorithm.hpp"
#include "Chelnok.hpp"
#include "Entrepreneur.hpp"
#include "Exceptions.hpp"
#include "Human.hpp"
#include "Serialization.hpp"
#include "Turist.hpp"

#include <cstdint>
#include <utility>

// --- Node ---

template <typename T>
Node<T>::Node(const T& val)
    : data(val), prev(nullptr), next(nullptr)
{
}

template <typename T>
Node<T>::Node(T&& val)
    : data(std::move(val)), prev(nullptr), next(nullptr)
{
}

// --- Создание, копирование, перемещение, удаление ---

template <typename T>
Container<T>::Container(const Container& other)
{
    Node<T>* curr = other.head;
    while (curr)
    {
        push_back(curr->data);
        curr = curr->next;
    }
}

template <typename T>
Container<T>::Container(Container&& other) noexcept
    : head(other.head), tail(other.tail), count(other.count)
{
    other.head = nullptr;
    other.tail = nullptr;
    other.count = 0;
}

template <typename T>
Container<T>::~Container()
{
    clear();
}

template <typename T>
Container<T>& Container<T>::operator=(const Container& other)
{
    if (this != &other)
    {
        clear();
        Node<T>* curr = other.head;
        while (curr)
        {
            push_back(curr->data);
            curr = curr->next;
        }
    }
    return *this;
}

template <typename T>
Container<T>& Container<T>::operator=(Container&& other) noexcept
{
    if (this != &other)
    {
        clear();
        head = other.head;
        tail = other.tail;
        count = other.count;
        other.head = nullptr;
        other.tail = nullptr;
        other.count = 0;
    }
    return *this;
}

// --- Добавление ---

template <typename T>
void Container<T>::push_back(const T& value)
{
    Node<T>* newNode = new Node<T>(value);
    if (empty())
    {
        head = tail = newNode;
    }
    else
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    ++count;
}

template <typename T>
void Container<T>::push_front(const T& value)
{
    Node<T>* newNode = new Node<T>(value);
    if (empty())
    {
        head = tail = newNode;
    }
    else
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    ++count;
}

template <typename T>
Container<T>& Container<T>::operator+=(const T& value)
{
    push_back(value);
    return *this;
}

template <typename T>
Container<T>& Container<T>::operator+=(T&& value)
{
    push_back(std::move(value));
    return *this;
}

// --- Удаление ---

template <typename T>
void Container<T>::pop_front()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY,
                                 "Попытка удаления из начала пустого контейнера",
                                 0, count);
    }

    Node<T>* temp = head;
    head = head->next;
    if (head)
    {
        head->prev = nullptr;
    }
    else
    {
        tail = nullptr;
    }
    delete temp;
    --count;
}

template <typename T>
void Container<T>::pop_back()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY,
                                 "Попытка удаления из конца пустого контейнера",
                                 0, count);
    }

    Node<T>* temp = tail;
    tail = tail->prev;
    if (tail)
    {
        tail->next = nullptr;
    }
    else
    {
        head = nullptr;
    }
    delete temp;
    --count;
}

// --- Доступ к элементам ---

template <typename T>
T& Container<T>::operator[](size_t index)
{
    if (index >= count)
    {
        throw ContainerException(ExceptionCodes::CONTAINER_INDEX_OUT_OF_RANGE,
                                 "Индекс выходит за пределы контейнера",
                                 index, count);
    }

    Node<T>* curr = head;
    for (size_t i = 0; i < index; ++i)
    {
        curr = curr->next;
    }
    return curr->data;
}

template <typename T>
const T& Container<T>::operator[](size_t index) const
{
    if (index >= count)
    {
        throw ContainerException(ExceptionCodes::CONTAINER_INDEX_OUT_OF_RANGE,
                                 "Индекс выходит за пределы контейнера",
                                 index, count);
    }

    Node<T>* curr = head;
    for (size_t i = 0; i < index; ++i)
    {
        curr = curr->next;
    }
    return curr->data;
}

template <typename T>
T& Container<T>::front()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY_ACCESS,
                                 "Попытка доступа к началу пустого контейнера",
                                 0, 0);
    }
    return head->data;
}

template <typename T>
T& Container<T>::back()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY_ACCESS,
                                 "Попытка доступа к концу пустого контейнера",
                                 0, 0);
    }
    return tail->data;
}

// --- Итераторы ---

template <typename T>
Iterator<T> Container<T>::begin()
{
    return Iterator<T>(head, this);
}

template <typename T>
Iterator<T> Container<T>::end()
{
    return Iterator<T>(nullptr, this);
}

template <typename T>
Iterator<T> Container<T>::begin() const
{
    return Iterator<T>(head, this);
}

template <typename T>
Iterator<T> Container<T>::end() const
{
    return Iterator<T>(nullptr, this);
}

// --- Поиск и сравнение ---

template <typename T>
int Container<T>::find(const T& value) const
{
    // Поиск — классом Algorithm через Iterator
    Iterator<T> found = Algorithm<T>::find(begin(), end(), value);
    if (found == end())
    {
        return -1;
    }
    return static_cast<int>(Algorithm<T>::distance(begin(), found));
}

template <typename T>
bool Container<T>::operator==(const Container& other) const
{
    if (count != other.count)
    {
        return false;
    }

    Node<T>* left = head;
    Node<T>* right = other.head;
    while (left && right)
    {
        if (!(left->data == right->data))
        {
            return false;
        }
        left = left->next;
        right = right->next;
    }
    return true;
}

template <typename T>
bool Container<T>::operator!=(const Container& other) const
{
    return !(*this == other);
}

// --- Размер и очистка ---

template <typename T>
size_t Container<T>::size() const
{
    return count;
}

template <typename T>
bool Container<T>::empty() const
{
    return count == 0;
}

template <typename T>
void Container<T>::clear()
{
    Node<T>* curr = head;
    while (curr)
    {
        Node<T>* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = tail = nullptr;
    count = 0;
}

// --- Сериализация ---

template <typename T>
void Container<T>::writeText(std::ostream& os) const
{
    ser::writeSize(os, count);
    Node<T>* curr = head;
    while (curr)
    {
        curr->data.writeText(os);
        curr = curr->next;
    }
}

template <typename T>
bool Container<T>::readText(std::istream& is)
{
    clear();

    size_t newCount = 0;
    if (!ser::readSize(is, newCount))
    {
        return false;
    }

    for (size_t i = 0; i < newCount; ++i)
    {
        T item{};
        if (!item.readText(is))
        {
            clear();
            return false;
        }
        push_back(std::move(item));
    }
    return true;
}

template <typename T>
void Container<T>::writeBinary(std::ostream& os) const
{
    uint64_t total = static_cast<uint64_t>(count);
    os.write(reinterpret_cast<const char*>(&total), sizeof(total));

    Node<T>* curr = head;
    while (curr)
    {
        curr->data.writeBinary(os);
        curr = curr->next;
    }
}

template <typename T>
bool Container<T>::readBinary(std::istream& is)
{
    clear();

    uint64_t total = 0;
    if (!is.read(reinterpret_cast<char*>(&total), sizeof(total)))
    {
        return false;
    }
    if (total > ser::MAX_ITEMS)
    {
        return false;
    }

    for (uint64_t i = 0; i < total; ++i)
    {
        T item{};
        if (!item.readBinary(is))
        {
            clear();
            return false;
        }
        push_back(std::move(item));
    }
    return true;
}

// --- Вывод ---

template <typename T>
void Container<T>::print(std::ostream& os) const
{
    if (empty())
    {
        os << ">>> [Контейнер пуст] <<<\n";
        return;
    }

    // Заголовок один раз, дальше строки через итератор
    Iterator<T> it = begin();
    it->printTableHeader(os);

    size_t idx = 0;
    for (; it != end(); ++it)
    {
        os << "\n[Элемент #" << idx << "]\n";
        it->printTableRows(os);
        ++idx;
    }
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Container<T>& q)
{
    q.print(os);
    return os;
}

template class Container<Human>;
template class Container<Entrepreneur>;
template class Container<Turist>;
template class Container<Chelnok>;

template std::ostream& operator<<(std::ostream&, const Container<Human>&);
template std::ostream& operator<<(std::ostream&, const Container<Entrepreneur>&);
template std::ostream& operator<<(std::ostream&, const Container<Turist>&);
template std::ostream& operator<<(std::ostream&, const Container<Chelnok>&);

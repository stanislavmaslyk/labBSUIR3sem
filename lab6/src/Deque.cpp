#include "Deque.hpp"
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
Deque<T>::Deque(const Deque& other)
{
    Node<T>* curr = other.head;
    while (curr)
    {
        push_back(curr->data);
        curr = curr->next;
    }
}

template <typename T>
Deque<T>::Deque(Deque&& other) noexcept
    : head(other.head), tail(other.tail), count(other.count)
{
    other.head = nullptr;
    other.tail = nullptr;
    other.count = 0;
}

template <typename T>
Deque<T>::~Deque()
{
    clear();
}

template <typename T>
Deque<T>& Deque<T>::operator=(const Deque& other)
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
Deque<T>& Deque<T>::operator=(Deque&& other) noexcept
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
void Deque<T>::push_back(const T& value)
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
void Deque<T>::push_front(const T& value)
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
Deque<T>& Deque<T>::operator+=(const T& value)
{
    push_back(value);
    return *this;
}

template <typename T>
Deque<T>& Deque<T>::operator+=(T&& value)
{
    push_back(std::move(value));
    return *this;
}

// --- Удаление ---

template <typename T>
void Deque<T>::pop_front()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY,
                                 "Попытка удаления из начала пустой очереди",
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
void Deque<T>::pop_back()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY,
                                 "Попытка удаления из конца пустой очереди",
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
T& Deque<T>::operator[](size_t index)
{
    if (index >= count)
    {
        throw ContainerException(ExceptionCodes::CONTAINER_INDEX_OUT_OF_RANGE,
                                 "Индекс выходит за пределы очереди",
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
const T& Deque<T>::operator[](size_t index) const
{
    if (index >= count)
    {
        throw ContainerException(ExceptionCodes::CONTAINER_INDEX_OUT_OF_RANGE,
                                 "Индекс выходит за пределы очереди",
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
T& Deque<T>::front()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY_ACCESS,
                                 "Попытка доступа к началу пустой очереди",
                                 0, 0);
    }
    return head->data;
}

template <typename T>
T& Deque<T>::back()
{
    if (empty())
    {
        throw ContainerException(ExceptionCodes::CONTAINER_EMPTY_ACCESS,
                                 "Попытка доступа к концу пустой очереди",
                                 0, 0);
    }
    return tail->data;
}

// --- Поиск и сравнение ---

template <typename T>
int Deque<T>::find(const T& value) const
{
    Node<T>* curr = head;
    int index = 0;
    while (curr)
    {
        if (curr->data == value)
        {
            return index;
        }
        curr = curr->next;
        ++index;
    }
    return -1;
}

template <typename T>
bool Deque<T>::operator==(const Deque& other) const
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
bool Deque<T>::operator!=(const Deque& other) const
{
    return !(*this == other);
}

// --- Размер и очистка ---

template <typename T>
size_t Deque<T>::size() const
{
    return count;
}

template <typename T>
bool Deque<T>::empty() const
{
    return count == 0;
}

template <typename T>
void Deque<T>::clear()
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
void Deque<T>::writeText(std::ostream& os) const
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
bool Deque<T>::readText(std::istream& is)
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
void Deque<T>::writeBinary(std::ostream& os) const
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
bool Deque<T>::readBinary(std::istream& is)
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
void Deque<T>::print(std::ostream& os) const
{
    if (empty())
    {
        os << ">>> [Очередь пуста] <<<\n";
        return;
    }

    // Заголовок таблицы печатается один раз для всей очереди,
    // затем для каждого элемента выводятся только строки данных.
    head->data.printTableHeader(os);

    Node<T>* curr = head;
    size_t idx = 0;
    while (curr)
    {
        os << "\n[Элемент #" << idx << "]\n";
        curr->data.printTableRows(os);
        curr = curr->next;
        ++idx;
    }
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Deque<T>& q)
{
    q.print(os);
    return os;
}

template class Deque<Human>;
template class Deque<Entrepreneur>;
template class Deque<Turist>;
template class Deque<Chelnok>;

template std::ostream& operator<<(std::ostream&, const Deque<Human>&);
template std::ostream& operator<<(std::ostream&, const Deque<Entrepreneur>&);
template std::ostream& operator<<(std::ostream&, const Deque<Turist>&);
template std::ostream& operator<<(std::ostream&, const Deque<Chelnok>&);

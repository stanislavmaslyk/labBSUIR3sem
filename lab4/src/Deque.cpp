#include "Deque.hpp"
#include "Chelnok.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"

#include <stdexcept>
#include <utility>


template <typename T>
Deque<T>::Node::Node(const T& val)
    : data(val), prev(nullptr), next(nullptr)
{
}
template <typename T>
Deque<T>::Node::Node(T&& val)
    : data(std::move(val)), prev(nullptr), next(nullptr)
{
}

template <typename T>
Deque<T>::Deque(const Deque& other)
{
    Node* curr = other.head;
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
        Node* curr = other.head;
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
    Node* newNode = new Node(value);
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
void Deque<T>::push_back(T&& value)
{
    Node* newNode = new Node(std::move(value));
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
    Node* newNode = new Node(value);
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
void Deque<T>::push_front(T&& value)
{
    Node* newNode = new Node(std::move(value));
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
        throw std::out_of_range("Deque::pop_front(): Очередь пуста!");
    }

    Node* temp = head;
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
        throw std::out_of_range("Deque::pop_back(): Очередь пуста!");
    }

    Node* temp = tail;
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
T& Deque<T>::front()
{
    if (empty())
    {
        throw std::out_of_range("Deque::front(): Очередь пуста!");
    }
    return head->data;
}

template <typename T>
const T& Deque<T>::front() const
{
    if (empty())
    {
        throw std::out_of_range("Deque::front(): Очередь пуста!");
    }
    return head->data;
}

template <typename T>
T& Deque<T>::back()
{
    if (empty())
    {
        throw std::out_of_range("Deque::back(): Очередь пуста!");
    }
    return tail->data;
}

template <typename T>
const T& Deque<T>::back() const
{
    if (empty())
    {
        throw std::out_of_range("Deque::back(): Очередь пуста!");
    }
    return tail->data;
}

template <typename T>
T& Deque<T>::operator[](size_t index)
{
    if (index >= count)
    {
        throw std::out_of_range("Deque::operator[]: Индекс вне диапазона!");
    }

    Node* curr = head;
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
        throw std::out_of_range("Deque::operator[]: Индекс вне диапазона!");
    }

    Node* curr = head;
    for (size_t i = 0; i < index; ++i)
    {
        curr = curr->next;
    }
    return curr->data;
}

// --- Поиск ---

template <typename T>
int Deque<T>::find(const T& value) const
{
    Node* curr = head;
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
    Node* curr = head;
    while (curr)
    {
        Node* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = tail = nullptr;
    count = 0;
}

// --- Вывод ---

template <typename T>
void Deque<T>::print(std::ostream& os) const
{
    if (empty())
    {
        os << ">>> [Двунаправленная очередь пуста] <<<\n";
        return;
    }

    os << " НАЧАЛО ОЧЕРЕДИ (HEAD) \n";

    // Заголовок таблицы печатается один раз для всей очереди,
    // затем для каждого элемента выводятся только строки данных.
    head->data.printTableHeader(os);

    Node* curr = head;
    size_t idx = 0;
    while (curr)
    {
        os << "\n[Элемент #" << idx << "]\n";
        curr->data.printTableRows(os);
        curr = curr->next;
        ++idx;
    }
    os << " КОНЕЦ ОЧЕРЕДИ (TAIL) \n";
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Deque<T>& q)
{
    q.print(os);
    return os;
}

// --- Явные инстанцирования ---
// Чтобы использовать Deque<T> с новым типом, добавьте его в оба списка.
template class Deque<Human>;
template class Deque<Entrepreneur>;
template class Deque<Turist>;
template class Deque<Chelnok>;

template std::ostream& operator<<(std::ostream&, const Deque<Human>&);
template std::ostream& operator<<(std::ostream&, const Deque<Entrepreneur>&);
template std::ostream& operator<<(std::ostream&, const Deque<Turist>&);
template std::ostream& operator<<(std::ostream&, const Deque<Chelnok>&);

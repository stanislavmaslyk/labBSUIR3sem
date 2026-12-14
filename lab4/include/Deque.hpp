#pragma once

#include <cstddef>
#include <iostream>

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
    void push_back(T&& value);
    void push_front(const T& value);
    void push_front(T&& value);

    Deque& operator+=(const T& value);
    Deque& operator+=(T&& value);

    void pop_front();
    void pop_back();

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    T& operator[](size_t index);
    const T& operator[](size_t index) const;

    int find(const T& value) const;

    template <typename Predicate>
    int find_if(Predicate pred) const
    {
        Node* curr = head;
        int index = 0;
        while (curr)
        {
            if (pred(curr->data))
            {
                return index;
            }
            curr = curr->next;
            ++index;
        }
        return -1;
    }

    size_t size() const;
    bool empty() const;
    void clear();

    void print(std::ostream& os = std::cout) const;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Deque<T>& q);

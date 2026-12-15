#pragma once

#include "Iterator.hpp"

#include <cstddef>
#include <iostream>
#include <utility>

// Алгоритмы (лаб. №7): работают с парой итераторов [first, last), как в STL.
// Обычные — в src/Algorithm.cpp, с компаратором — ниже в этом файле.

template <typename T>
class Algorithm
{
public:
    // Первый равный value или last
    static Iterator<T> find(Iterator<T> first, Iterator<T> last, const T& value);

    static size_t count(Iterator<T> first, Iterator<T> last, const T& value);

    static size_t distance(Iterator<T> first, Iterator<T> last);

    static void print(Iterator<T> first, Iterator<T> last, std::ostream& os);

    static void reverse(Iterator<T> first, Iterator<T> last);

    // comp(a, b) == true — a стоит раньше b
    template <typename Compare>
    static void sort(Iterator<T> first, Iterator<T> last, Compare comp);

    template <typename Predicate>
    static size_t count_if(Iterator<T> first, Iterator<T> last, Predicate pred);

    template <typename Compare>
    static Iterator<T> max_element(Iterator<T> first, Iterator<T> last, Compare comp);
};

template <typename T>
template <typename Compare>
void Algorithm<T>::sort(Iterator<T> first, Iterator<T> last, Compare comp)
{
    if (first == last)
    {
        return;
    }

    // Обмен соседей: у итератора нет operator+, быстрой сортировки не выйдет.
    bool swapped = true;
    while (swapped)
    {
        swapped = false;
        Iterator<T> left = first;
        Iterator<T> right = first;
        ++right;
        while (right != last)
        {
            if (comp(*right, *left))
            {
                std::swap(*left, *right);
                swapped = true;
            }
            ++left;
            ++right;
        }
    }
}

template <typename T>
template <typename Predicate>
size_t Algorithm<T>::count_if(Iterator<T> first, Iterator<T> last, Predicate pred)
{
    size_t result = 0;
    for (Iterator<T> it = first; it != last; ++it)
    {
        if (pred(*it))
        {
            ++result;
        }
    }
    return result;
}

template <typename T>
template <typename Compare>
Iterator<T> Algorithm<T>::max_element(Iterator<T> first, Iterator<T> last, Compare comp)
{
    if (first == last)
    {
        return last;
    }

    Iterator<T> best = first;
    for (Iterator<T> it = first; it != last; ++it)
    {
        if (comp(*best, *it))
        {
            best = it;
        }
    }
    return best;
}

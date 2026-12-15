#include "Algorithm.hpp"
#include "Container.hpp"
#include "Chelnok.hpp"
#include "Entrepreneur.hpp"
#include "Human.hpp"
#include "Turist.hpp"

#include <utility>

template <typename T>
Iterator<T> Algorithm<T>::find(Iterator<T> first, Iterator<T> last, const T& value)
{
    for (Iterator<T> it = first; it != last; ++it)
    {
        if (*it == value)
        {
            return it;
        }
    }
    return last;
}

template <typename T>
size_t Algorithm<T>::count(Iterator<T> first, Iterator<T> last, const T& value)
{
    size_t result = 0;
    for (Iterator<T> it = first; it != last; ++it)
    {
        if (*it == value)
        {
            ++result;
        }
    }
    return result;
}

template <typename T>
size_t Algorithm<T>::distance(Iterator<T> first, Iterator<T> last)
{
    size_t result = 0;
    for (Iterator<T> it = first; it != last; ++it)
    {
        ++result;
    }
    return result;
}

template <typename T>
void Algorithm<T>::print(Iterator<T> first, Iterator<T> last, std::ostream& os)
{
    for (Iterator<T> it = first; it != last; ++it)
    {
        os << *it << '\n';
    }
}

template <typename T>
void Algorithm<T>::reverse(Iterator<T> first, Iterator<T> last)
{
    if (first == last)
    {
        return;
    }

    Iterator<T> left = first;
    Iterator<T> right = last;
    --right;

    while (left != right)
    {
        std::swap(*left, *right);
        ++left;
        if (left == right)
        {
            break;
        }
        --right;
    }
}

// Явные инстанцирования. sort/count_if/max_element здесь нет:
// тип лямбды-компаратора заранее неизвестен, они в Algorithm.hpp.
template class Algorithm<Human>;
template class Algorithm<Entrepreneur>;
template class Algorithm<Turist>;
template class Algorithm<Chelnok>;

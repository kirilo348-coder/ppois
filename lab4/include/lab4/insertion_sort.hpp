#pragma once

#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

template <typename RandomIt, typename Compare = std::less<>>
void insertion_sort(RandomIt first, RandomIt last, Compare compare = Compare{}) {
    using Category = typename std::iterator_traits<RandomIt>::iterator_category;
    static_assert(std::is_base_of<std::random_access_iterator_tag, Category>::value,
                  "Сортировка вставками требует итераторы произвольного доступа");
    using Value = typename std::iterator_traits<RandomIt>::value_type;

    if (first == last) {
        return;
    }

    for (auto current = first + 1; current != last; ++current) {
        Value value = std::move(*current);
        auto insertion_point = current;
        while (insertion_point != first && compare(value, *(insertion_point - 1))) {
            *insertion_point = std::move(*(insertion_point - 1));
            --insertion_point;
        }
        *insertion_point = std::move(value);
    }
}

template <typename Value, std::size_t Size, typename Compare = std::less<>>
void insertion_sort(Value (&values)[Size], Compare compare = Compare{}) {
    insertion_sort(values, values + Size, std::move(compare));
}

template <typename Value, typename Allocator, typename Compare = std::less<>>
void insertion_sort(std::vector<Value, Allocator>& values, Compare compare = Compare{}) {
    insertion_sort(values.begin(), values.end(), std::move(compare));
}

}  // namespace lab4

#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace lab4 {

template <typename RandomIt>
void counting_sort(RandomIt first, RandomIt last) {
    using Category = typename std::iterator_traits<RandomIt>::iterator_category;
    using Value = typename std::iterator_traits<RandomIt>::value_type;
    static_assert(std::is_base_of<std::random_access_iterator_tag, Category>::value,
                  "counting_sort requires random-access iterators");
    static_assert(std::is_integral<Value>::value && !std::is_same<Value, bool>::value,
                  "counting_sort requires a non-bool integral value type");

    if (first == last) {
        return;
    }

    Value minimum = *first;
    Value maximum = *first;
    for (auto current = first + 1; current != last; ++current) {
        if (*current < minimum) {
            minimum = *current;
        }
        if (maximum < *current) {
            maximum = *current;
        }
    }

    using Unsigned = typename std::make_unsigned<Value>::type;
    const auto unsigned_minimum = static_cast<Unsigned>(minimum);
    const auto unsigned_maximum = static_cast<Unsigned>(maximum);
    const Unsigned unsigned_difference = unsigned_maximum - unsigned_minimum;
    const std::uintmax_t difference = static_cast<std::uintmax_t>(unsigned_difference);
    const auto maximum_size = static_cast<std::uintmax_t>(
        std::numeric_limits<std::size_t>::max());
    if (difference >= maximum_size) {
        throw std::length_error("Диапазон значений слишком велик для сортировки подсчётом");
    }

    const std::size_t range = static_cast<std::size_t>(difference) + 1;
    std::vector<std::size_t> counts;
    if (range > counts.max_size()) {
        throw std::length_error("Диапазон значений слишком велик для сортировки подсчётом");
    }
    counts.resize(range, 0);

    for (auto current = first; current != last; ++current) {
        const auto unsigned_value = static_cast<Unsigned>(*current);
        const Unsigned unsigned_offset = unsigned_value - unsigned_minimum;
        const std::uintmax_t offset = static_cast<std::uintmax_t>(unsigned_offset);
        ++counts[static_cast<std::size_t>(offset)];
    }

    auto output = first;
    Value value = minimum;
    for (std::size_t bucket = 0; bucket < counts.size(); ++bucket) {
        for (std::size_t occurrence = 0; occurrence < counts[bucket]; ++occurrence) {
            *output = value;
            ++output;
        }
        if (bucket + 1 < counts.size()) {
            ++value;
        }
    }
}

template <typename Value, std::size_t Size>
void counting_sort(Value (&values)[Size]) {
    counting_sort(values, values + Size);
}

template <typename Value, typename Allocator>
void counting_sort(std::vector<Value, Allocator>& values) {
    counting_sort(values.begin(), values.end());
}

}  // namespace lab4

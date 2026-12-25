#include "lab4/counting_sort.hpp"
#include "lab4/directed_graph.hpp"
#include "lab4/insertion_sort.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

struct Record {
    std::string name;
    int score = 0;
};

int read_integer(const std::string& prompt) {
    std::cout << prompt;
    int value = 0;
    if (!(std::cin >> value)) {
        throw std::runtime_error("Не удалось прочитать целое число");
    }
    return value;
}

std::vector<int> read_integer_values() {
    const int count = read_integer("Количество элементов: ");
    if (count < 0) {
        throw std::invalid_argument("Количество элементов не может быть отрицательным");
    }

    std::vector<int> values;
    values.reserve(static_cast<std::size_t>(count));
    for (int index = 0; index < count; ++index) {
        values.push_back(read_integer("Элемент " + std::to_string(index + 1) + ": "));
    }
    return values;
}

template <typename Iterator>
void print_values(Iterator first, Iterator last) {
    for (; first != last; ++first) {
        std::cout << *first << ' ';
    }
    std::cout << '\n';
}

void sort_integer_array(bool use_counting_sort) {
    const auto values = read_integer_values();
    auto array = std::make_unique<int[]>(values.size());
    std::copy(values.begin(), values.end(), array.get());
    if (use_counting_sort) {
        lab4::counting_sort(array.get(), array.get() + values.size());
    } else {
        lab4::insertion_sort(array.get(), array.get() + values.size());
    }
    std::cout << "Результат: ";
    print_values(array.get(), array.get() + values.size());
}

void sort_integer_vector(bool use_counting_sort) {
    auto values = read_integer_values();
    if (use_counting_sort) {
        lab4::counting_sort(values);
    } else {
        lab4::insertion_sort(values);
    }
    std::cout << "Результат: ";
    print_values(values.begin(), values.end());
}

void sort_records() {
    const int count = read_integer("Количество записей: ");
    if (count < 0) {
        throw std::invalid_argument("Количество записей не может быть отрицательным");
    }

    std::vector<Record> records;
    records.reserve(static_cast<std::size_t>(count));
    for (int index = 0; index < count; ++index) {
        std::cout << "Имя записи " << index + 1 << ": ";
        Record record;
        if (!(std::cin >> record.name)) {
            throw std::runtime_error("Не удалось прочитать имя записи");
        }
        record.score = read_integer("Ключ сортировки: ");
        records.push_back(std::move(record));
    }

    lab4::insertion_sort(records, [](const Record& left, const Record& right) {
        return left.score < right.score;
    });
    std::cout << "Записи по возрастанию ключа:\n";
    for (const auto& record : records) {
        std::cout << record.name << " (" << record.score << ")\n";
    }
}

void run_sorting_menu() {
    std::cout << "\nСортировка данных:\n"
                 "1. Сортировка вставками (массив чисел)\n"
                 "2. Сортировка вставками (вектор чисел)\n"
                 "3. Сортировка подсчётом (массив чисел)\n"
                 "4. Сортировка подсчётом (вектор чисел)\n"
                 "5. Сортировка объектов по ключу\n"
                 "0. Назад\n"
                 "Выберите пункт: ";
    int choice = 0;
    if (!(std::cin >> choice)) {
        throw std::runtime_error("Не удалось прочитать пункт меню сортировки");
    }

    switch (choice) {
        case 1:
            sort_integer_array(false);
            break;
        case 2:
            sort_integer_vector(false);
            break;
        case 3:
            sort_integer_array(true);
            break;
        case 4:
            sort_integer_vector(true);
            break;
        case 5:
            sort_records();
            break;
        case 0:
            break;
        default:
            std::cout << "Неизвестный пункт меню сортировки\n";
            break;
    }
}

std::string read_vertex(const std::string& prompt) {
    std::cout << prompt;
    std::string vertex;
    std::cin >> vertex;
    if (!std::cin) {
        throw std::runtime_error("Не удалось прочитать имя вершины");
    }
    return vertex;
}

void show_menu() {
    std::cout << "\n1. Сортировать данные\n"
                 "2. Добавить вершину\n"
                 "3. Добавить ориентированное ребро\n"
                 "4. Удалить вершину\n"
                 "5. Удалить ориентированное ребро\n"
                 "6. Показать граф\n"
                 "7. Показать степень вершины\n"
                 "8. Очистить граф\n"
                 "0. Выход\n"
                 "Выберите пункт: ";
}

void run_menu() {
    lab4::DirectedGraph<std::string> graph;
    bool running = true;
    while (running) {
        show_menu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            throw std::runtime_error("Не удалось прочитать пункт меню");
        }
        try {
            switch (choice) {
                case 1:
                    run_sorting_menu();
                    break;
                case 2: {
                    const auto vertex = read_vertex("Имя вершины: ");
                    std::cout << (graph.add_vertex(vertex) ? "Вершина добавлена\n" :
                                                              "Такая вершина уже есть\n");
                    break;
                }
                case 3: {
                    const auto source = read_vertex("Начальная вершина: ");
                    const auto target = read_vertex("Конечная вершина: ");
                    std::cout << (graph.add_edge(source, target) ? "Ребро добавлено\n" :
                                                                 "Такое ребро уже есть\n");
                    break;
                }
                case 4: {
                    const auto vertex = read_vertex("Имя вершины: ");
                    std::cout << (graph.erase_vertex(vertex) ? "Вершина удалена\n" :
                                                               "Вершина не найдена\n");
                    break;
                }
                case 5: {
                    const auto source = read_vertex("Начальная вершина: ");
                    const auto target = read_vertex("Конечная вершина: ");
                    std::cout << (graph.erase_edge(source, target) ? "Ребро удалено\n" :
                                                                    "Ребро не найдено\n");
                    break;
                }
                case 6:
                    std::cout << graph << '\n';
                    break;
                case 7: {
                    const auto vertex = read_vertex("Имя вершины: ");
                    std::cout << "Степень вершины: " << graph.degree(vertex) << '\n';
                    break;
                }
                case 8:
                    graph.clear();
                    std::cout << "Граф очищен\n";
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    std::cout << "Неизвестный пункт меню\n";
                    break;
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

}  // namespace

int main() {
    try {
#ifdef _WIN32
        if (SetConsoleCP(CP_UTF8) == 0 || SetConsoleOutputCP(CP_UTF8) == 0) {
            throw std::runtime_error("Не удалось настроить кодировку консоли UTF-8");
        }
#endif
        run_menu();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

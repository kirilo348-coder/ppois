# Лабораторная работа №4 — обобщённое программирование, вариант 6

Лабораторная работа состоит из двух частей:

- обобщённая сортировка вставками для массивов, `std::vector` и пользовательских
  объектов; сортировка подсчётом для массивов и `std::vector` целых чисел;
- шаблонный ориентированный граф, представленный списками смежности.

Граф предоставляет операции над вершинами и рёбрами, вычисление степеней,
двунаправленные итераторы по вершинам, рёбрам, инцидентным рёбрам и смежным
вершинам. Для всех диапазонов доступны константные и обратные итераторы.
Итераторы работают с элементами графа напрямую; при изменении графа действуют
обычные правила инвалидирования итераторов `std::map`.

`degree(vertex)` — сумма входящей и исходящей степеней; петля учитывается
дважды. `edge_degree(source, target)` — количество других рёбер, имеющих хотя
бы один общий конец с указанным ребром.

## Сборка и запуск

Из корня репозитория:

```powershell
cmake -S lab4 -B lab4/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab4/build --parallel
ctest --test-dir lab4/build --output-on-failure
.\lab4\build\lab4_cli.exe
```

## Покрытие

С GCC и установленным `gcovr`:

```powershell
cmake -S lab4 -B lab4/build_coverage -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build lab4/build_coverage --parallel
ctest --test-dir lab4/build_coverage --output-on-failure
gcovr --root . --filter 'lab4/include/' --fail-under-line 90.1
```

Статический анализ:

```powershell
cppcheck --enable=warning,style,performance,portability --error-exitcode=1 --language=c++ --std=c++17 lab4/src lab4/include lab4/tests
```

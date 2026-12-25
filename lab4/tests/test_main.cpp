#include "lab4/counting_sort.hpp"
#include "lab4/directed_graph.hpp"
#include "lab4/insertion_sort.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace {

int failures = 0;

#define CHECK(expression)                                                                  \
    do {                                                                                   \
        if (!(expression)) {                                                               \
            std::cerr << __FILE__ << ':' << __LINE__ << ": check failed: " #expression   \
                      << '\n';                                                             \
            ++failures;                                                                    \
        }                                                                                  \
    } while (false)

template <typename Exception, typename Callable>
void check_throws(Callable callable) {
    try {
        callable();
        CHECK(false);
    } catch (const Exception&) {
    } catch (...) {
        CHECK(false);
    }
}

struct Person {
    std::string name;
    int age = 0;
};

void test_insertion_sort() {
    int array[] = {5, 2, 2, -1};
    lab4::insertion_sort(array);
    CHECK(std::equal(std::begin(array), std::end(array), std::vector<int>{-1, 2, 2, 5}.begin()));

    std::vector<int> values{3, 8, 1, 4};
    lab4::insertion_sort(values, std::greater<int>{});
    CHECK((values == std::vector<int>{8, 4, 3, 1}));

    std::vector<Person> people{{"A", 19}, {"B", 30}, {"C", 21}};
    lab4::insertion_sort(people, [](const Person& left, const Person& right) {
        return left.age < right.age;
    });
    CHECK(people.front().age == 19);
    CHECK(people.front().name == "A");
    CHECK(people.back().age == 30);
    CHECK(people.back().name == "B");

    std::vector<int> empty;
    lab4::insertion_sort(empty);
    CHECK(empty.empty());
    std::vector<int> single{9};
    lab4::insertion_sort(single);
    CHECK(single.front() == 9);
}

void test_counting_sort() {
    int array[] = {3, -2, 0, -2, 5};
    lab4::counting_sort(array);
    CHECK((std::vector<int>(std::begin(array), std::end(array)) ==
           std::vector<int>{-2, -2, 0, 3, 5}));

    std::vector<unsigned int> values{4U, 0U, 4U, 2U};
    lab4::counting_sort(values);
    CHECK((values == std::vector<unsigned int>{0U, 2U, 4U, 4U}));

    std::vector<int> empty;
    lab4::counting_sort(empty);
    CHECK(empty.empty());
    std::vector<int> single{-3};
    lab4::counting_sort(single);
    CHECK(single.front() == -3);

    std::vector<long long> wide_values{-2LL, 4LL, -2LL};
    lab4::counting_sort(wide_values);
    CHECK((wide_values == std::vector<long long>{-2LL, -2LL, 4LL}));

    std::vector<long long> excessive_range{
        std::numeric_limits<long long>::min(), std::numeric_limits<long long>::max()};
    check_throws<std::length_error>([&] { lab4::counting_sort(excessive_range); });
}

void test_graph_basics() {
    lab4::DirectedGraph<std::string> graph;
    CHECK(graph.empty());
    CHECK(graph.vertex_count() == 0);
    CHECK(graph.edge_count() == 0);
    CHECK(graph.add_vertex("A"));
    CHECK(!graph.add_vertex("A"));
    CHECK(graph.add_vertex("B"));
    CHECK(graph.add_vertex("C"));
    CHECK(graph.contains_vertex("B"));
    CHECK(!graph.contains_vertex("missing"));
    CHECK(graph.add_edge("A", "B"));
    CHECK(!graph.add_edge("A", "B"));
    CHECK(graph.add_edge("B", "A"));
    CHECK(graph.add_edge("B", "C"));
    CHECK(graph.contains_edge("A", "B"));
    CHECK(!graph.contains_edge("C", "B"));
    CHECK(graph.vertex_count() == 3);
    CHECK(graph.edge_count() == 3);
    CHECK(graph.out_degree("B") == 2);
    CHECK(graph.in_degree("B") == 1);
    CHECK(graph.degree("B") == 3);
    CHECK(graph.edge_degree("A", "B") == 2);

    const auto outgoing = graph.adjacent_vertices("B");
    CHECK(outgoing.size() == 2);
    CHECK(*outgoing.begin() == "A");
    const auto incoming = graph.predecessors("A");
    CHECK(incoming.size() == 1);
    CHECK(*incoming.begin() == "B");

    const auto incident = graph.incident_edges("B");
    CHECK(incident.size() == 3);
    std::vector<lab4::DirectedGraph<std::string>::edge_type> reversed_edges;
    for (auto position = incident.rbegin(); position != incident.rend(); ++position) {
        reversed_edges.push_back(*position);
    }
    CHECK(reversed_edges.front() == std::make_pair(std::string("B"), std::string("C")));
    const auto outgoing_reversed = outgoing.rbegin();
    CHECK(*outgoing_reversed == "C");
    std::vector<std::string> reversed_vertices;
    const auto vertices = graph.vertices();
    for (auto position = vertices.crbegin(); position != vertices.crend(); ++position) {
        reversed_vertices.push_back(*position);
    }
    CHECK((reversed_vertices == std::vector<std::string>{"C", "B", "A"}));

    std::ostringstream output;
    output << graph;
    CHECK(output.str().find("A -> B") != std::string::npos);
    CHECK(output.str().find("Вершины: A, B, C") != std::string::npos);
    lab4::DirectedGraph<std::string> empty_graph;
    std::ostringstream empty_output;
    empty_output << empty_graph;
    CHECK(empty_output.str() == "Вершины: \nРёбра: ");

    check_throws<std::out_of_range>([&] { graph.add_edge("A", "missing"); });
    check_throws<std::out_of_range>([&] { graph.degree("missing"); });
    check_throws<std::out_of_range>([&] { graph.edge_degree("A", "C"); });
    check_throws<std::out_of_range>([&] { graph.incident_edges("missing"); });
    check_throws<std::out_of_range>([&] { graph.adjacent_vertices("missing"); });
    check_throws<std::out_of_range>([&] { graph.predecessors("missing"); });
}

void test_graph_copy_compare_and_erase() {
    lab4::DirectedGraph<int> original;
    original.add_vertex(1);
    original.add_vertex(2);
    original.add_vertex(3);
    original.add_edge(1, 2);
    original.add_edge(3, 2);

    auto vertex_range = original.vertices();
    CHECK(original.erase_vertex(vertex_range.begin()));
    CHECK(!original.contains_vertex(1));
    CHECK(original.edge_count() == 1);

    auto edge_range = original.edges();
    CHECK(original.erase_edge(edge_range.begin()));
    CHECK(original.edge_count() == 0);
    CHECK(!original.erase_edge(2, 3));

    lab4::DirectedGraph<int> copied(original);
    CHECK(copied == original);
    CHECK(!(copied != original));
    lab4::DirectedGraph<int> assigned;
    assigned.add_vertex(99);
    assigned = copied;
    CHECK(assigned == copied);

    lab4::DirectedGraph<int> moved(std::move(assigned));
    CHECK(moved == copied);
    CHECK(assigned.empty());
    CHECK(assigned.edge_count() == 0);
    assigned = std::move(moved);
    CHECK(assigned == copied);
    CHECK(moved.empty());

    lab4::DirectedGraph<int> greater;
    greater.add_vertex(4);
    CHECK(original < greater);
    CHECK(greater > original);
    CHECK(original <= greater);
    CHECK(greater >= original);
    CHECK(!(greater < original));
    CHECK(!(original > greater));

    CHECK(original.erase_vertex(2));
    CHECK(original.erase_vertex(3));
    CHECK(!original.erase_vertex(2));
    CHECK(original.empty());
    original.add_vertex(7);
    original.clear();
    CHECK(original.empty());
    CHECK(original.edge_count() == 0);

    lab4::DirectedGraph<int> with_loop;
    with_loop.add_vertex(1);
    with_loop.add_edge(1, 1);
    CHECK(with_loop.degree(1) == 2);
    CHECK(with_loop.incident_edges(1).size() == 1);
    CHECK(with_loop.edge_degree(1, 1) == 0);

    auto foreign_vertices = copied.vertices();
    lab4::DirectedGraph<int> other_graph;
    other_graph.add_vertex(2);
    check_throws<std::invalid_argument>(
        [&] { other_graph.erase_vertex(foreign_vertices.begin()); });

    auto foreign_edges = copied.edges();
    check_throws<std::invalid_argument>([&] { other_graph.erase_edge(foreign_edges.begin()); });
}

void test_graph_live_bidirectional_iterators() {
    using Graph = lab4::DirectedGraph<int>;
    static_assert(!std::is_same<Graph::vertex_iterator, Graph::const_vertex_iterator>::value,
                  "mutable and const vertex iterators must be distinct types");
    static_assert(!std::is_same<Graph::edge_iterator, Graph::const_edge_iterator>::value,
                  "mutable and const edge iterators must be distinct types");
    static_assert(!std::is_same<Graph::incident_edge_iterator,
                                Graph::const_incident_edge_iterator>::value,
                  "mutable and const incident-edge iterators must be distinct types");
    static_assert(!std::is_same<Graph::adjacent_vertex_iterator,
                                Graph::const_adjacent_vertex_iterator>::value,
                  "mutable and const adjacent-vertex iterators must be distinct types");
    static_assert(std::is_same<
                      std::iterator_traits<Graph::vertex_iterator>::iterator_category,
                      std::bidirectional_iterator_tag>::value,
                  "vertex iterators must be bidirectional");
    static_assert(std::is_same<
                      std::iterator_traits<Graph::edge_iterator>::iterator_category,
                      std::bidirectional_iterator_tag>::value,
                  "edge iterators must be bidirectional");

    Graph graph;
    graph.add_vertex(1);
    auto vertices = graph.vertices();
    graph.add_vertex(2);
    CHECK(vertices.size() == 2);
    CHECK(*vertices.begin() == 1);
    CHECK(*vertices.rbegin() == 2);
    auto vertex_position = vertices.begin();
    const auto previous_vertex = vertex_position++;
    CHECK(*previous_vertex == 1);
    CHECK(*vertex_position == 2);
    auto vertex_end = vertices.end();
    const auto last_vertex = vertex_end--;
    CHECK(last_vertex == vertices.end());
    CHECK(*vertex_end == 2);

    graph.add_vertex(3);
    auto edges = graph.edges();
    graph.add_edge(1, 2);
    CHECK(edges.size() == 1);
    CHECK((*edges.begin() == std::make_pair(1, 2)));
    CHECK((*edges.rbegin() == std::make_pair(1, 2)));
    CHECK(edges.begin()->first == 1);
    graph.add_edge(1, 3);
    auto edge_position = edges.begin();
    const auto previous_edge = edge_position++;
    CHECK(*previous_edge == std::make_pair(1, 2));
    CHECK(*edge_position == std::make_pair(1, 3));
    auto edge_end = edges.end();
    const auto last_edge = edge_end--;
    CHECK(last_edge == edges.end());
    CHECK(*edge_end == std::make_pair(1, 3));

    auto adjacent = graph.adjacent_vertices(1);
    auto incident = graph.incident_edges(1);
    graph.add_edge(2, 1);
    CHECK(adjacent.size() == 2);
    CHECK(incident.size() == 3);
    CHECK((*incident.rbegin() == std::make_pair(2, 1)));
    CHECK((*adjacent.rbegin() == 3));
    auto adjacent_position = adjacent.begin();
    const auto previous_adjacent = adjacent_position++;
    CHECK(*previous_adjacent == 2);
    CHECK(*adjacent_position == 3);
    auto incident_position = incident.begin();
    const auto previous_incident = incident_position++;
    CHECK(*previous_incident == std::make_pair(1, 2));
    CHECK(*incident_position == std::make_pair(1, 3));

    const Graph& const_graph = graph;
    const auto const_vertices = const_graph.vertices();
    const auto const_edges = const_graph.edges();
    const auto const_incident = const_graph.incident_edges(1);
    const auto const_adjacent = const_graph.adjacent_vertices(1);
    CHECK(*const_vertices.cbegin() == 1);
    CHECK(const_vertices.crbegin() != const_vertices.crend());
    CHECK((*const_edges.crbegin() == std::make_pair(2, 1)));
    CHECK((*const_incident.crbegin() == std::make_pair(2, 1)));
    CHECK(*const_adjacent.crbegin() == 3);
    Graph::const_vertex_iterator converted_vertex = vertices.begin();
    Graph::const_edge_iterator converted_edge = edges.begin();
    CHECK(*converted_vertex == 1);
    CHECK(*converted_edge == std::make_pair(1, 2));

    Graph another_graph;
    another_graph.add_vertex(1);
    CHECK(vertices.begin() != another_graph.vertices().begin());
}

void test_graph_iterator_boundaries() {
    using Graph = lab4::DirectedGraph<int>;
    Graph graph;
    auto empty_vertices = graph.vertices();
    auto empty_edges = graph.edges();
    CHECK(empty_vertices.begin() == empty_vertices.end());
    CHECK(empty_edges.begin() == empty_edges.end());
    check_throws<std::out_of_range>([&] { static_cast<void>(*empty_vertices.end()); });
    check_throws<std::out_of_range>([&] { ++empty_vertices.end(); });
    check_throws<std::out_of_range>([&] { --empty_vertices.end(); });
    check_throws<std::out_of_range>([&] { static_cast<void>(*empty_edges.end()); });
    check_throws<std::out_of_range>([&] { ++empty_edges.end(); });
    check_throws<std::out_of_range>([&] { --empty_edges.end(); });

    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);
    auto isolated_neighbors = graph.adjacent_vertices(2);
    auto isolated_incident = graph.incident_edges(2);
    CHECK(isolated_neighbors.empty());
    CHECK(isolated_incident.empty());
    check_throws<std::out_of_range>([&] { ++isolated_neighbors.end(); });
    check_throws<std::out_of_range>([&] { --isolated_neighbors.begin(); });
    check_throws<std::out_of_range>([&] { ++isolated_incident.end(); });
    check_throws<std::out_of_range>([&] { --isolated_incident.end(); });

    graph.add_edge(1, 2);
    graph.add_edge(1, 3);
    graph.add_edge(3, 2);
    auto edges = graph.edges();
    auto last_edge = edges.end();
    --last_edge;
    CHECK(*last_edge == std::make_pair(3, 2));
    auto first_edge = edges.begin();
    check_throws<std::out_of_range>([&] { --first_edge; });

    auto incident = graph.incident_edges(2);
    CHECK(incident.size() == 2);
    CHECK(*incident.rbegin() == std::make_pair(3, 2));
    check_throws<std::out_of_range>([&] { --incident.begin(); });

    auto neighbors = graph.adjacent_vertices(1);
    CHECK(neighbors.size() == 2);
    auto last_neighbor = neighbors.end();
    --last_neighbor;
    CHECK(*last_neighbor == 3);
    auto first_neighbor = neighbors.begin();
    check_throws<std::out_of_range>([&] { --first_neighbor; });
}

}  // namespace

int main() {
    try {
        test_insertion_sort();
        test_counting_sort();
        test_graph_basics();
        test_graph_copy_compare_and_erase();
        test_graph_live_bidirectional_iterators();
        test_graph_iterator_boundaries();
    } catch (const std::exception& error) {
        std::cerr << "Unexpected test exception: " << error.what() << '\n';
        return 1;
    }
    if (failures != 0) {
        std::cerr << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "All lab4 tests passed\n";
    return 0;
}

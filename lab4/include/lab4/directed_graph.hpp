#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <map>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

template <typename Value>
class DirectedGraph {
public:
    using value_type = Value;
    using edge_type = std::pair<Value, Value>;

private:
    using outgoing_type = std::map<Value, edge_type>;
    using adjacency_type = std::map<Value, outgoing_type>;

    template <bool IsConst>
    using graph_pointer =
        typename std::conditional<IsConst, const DirectedGraph*, DirectedGraph*>::type;

    template <bool IsConst>
    using map_iterator = typename std::conditional<
        IsConst, typename adjacency_type::const_iterator, typename adjacency_type::iterator>::type;

    template <bool IsConst>
    using neighbor_iterator = typename std::conditional<
        IsConst, typename outgoing_type::const_iterator, typename outgoing_type::iterator>::type;

public:
    template <bool IsConst>
    class BasicVertexIterator {
        friend class DirectedGraph;
        template <bool>
        friend class BasicVertexIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Value;
        using difference_type = std::ptrdiff_t;
        using pointer = const Value*;
        using reference = const Value&;

        BasicVertexIterator() = default;
        BasicVertexIterator(graph_pointer<IsConst> graph, map_iterator<IsConst> position)
            : graph_(graph), position_(position) {}

        template <bool Const = IsConst, typename std::enable_if<Const, int>::type = 0>
        BasicVertexIterator(const BasicVertexIterator<false>& other)
            : graph_(other.graph_), position_(other.position_) {}

        reference operator*() const {
            ensure_dereferenceable();
            return position_->first;
        }

        pointer operator->() const { return &operator*(); }

        BasicVertexIterator& operator++() {
            ensure_dereferenceable();
            ++position_;
            return *this;
        }

        BasicVertexIterator operator++(int) {
            BasicVertexIterator previous = *this;
            ++(*this);
            return previous;
        }

        BasicVertexIterator& operator--() {
            if (graph_ == nullptr || position_ == graph_->adjacency_.begin()) {
                throw std::out_of_range("Нельзя переместить итератор перед первой вершиной");
            }
            --position_;
            return *this;
        }

        BasicVertexIterator operator--(int) {
            BasicVertexIterator previous = *this;
            --(*this);
            return previous;
        }

        friend bool operator==(const BasicVertexIterator& left,
                               const BasicVertexIterator& right) {
            if (left.graph_ != right.graph_) {
                return false;
            }
            return left.graph_ == nullptr || left.position_ == right.position_;
        }

        friend bool operator!=(const BasicVertexIterator& left,
                               const BasicVertexIterator& right) {
            return !(left == right);
        }

    private:
        void ensure_dereferenceable() const {
            if (graph_ == nullptr || position_ == graph_->adjacency_.end()) {
                throw std::out_of_range("Итератор не указывает на вершину");
            }
        }

        graph_pointer<IsConst> graph_ = nullptr;
        map_iterator<IsConst> position_{};
    };

    template <bool IsConst>
    class BasicEdgeIterator {
        friend class DirectedGraph;
        template <bool>
        friend class BasicEdgeIterator;
        template <bool>
        friend class BasicIncidentEdgeIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const edge_type*;
        using reference = const edge_type&;

        BasicEdgeIterator() = default;
        BasicEdgeIterator(graph_pointer<IsConst> graph, map_iterator<IsConst> position)
            : graph_(graph), position_(position) {
            advance_to_edge();
        }

        template <bool Const = IsConst, typename std::enable_if<Const, int>::type = 0>
        BasicEdgeIterator(const BasicEdgeIterator<false>& other)
            : graph_(other.graph_), position_(other.position_), neighbor_(other.neighbor_),
              at_end_(other.at_end_) {}

        reference operator*() const {
            ensure_dereferenceable();
            return neighbor_->second;
        }

        pointer operator->() const { return &operator*(); }

        bool is_end() const noexcept { return at_end_; }

        BasicEdgeIterator& operator++() {
            ensure_dereferenceable();
            ++neighbor_;
            if (neighbor_ == position_->second.end()) {
                ++position_;
                advance_to_edge();
            }
            return *this;
        }

        BasicEdgeIterator operator++(int) {
            BasicEdgeIterator previous = *this;
            ++(*this);
            return previous;
        }

        BasicEdgeIterator& operator--() {
            if (graph_ == nullptr) {
                throw std::out_of_range("Нельзя переместить пустой итератор");
            }
            if (at_end_ ||
                neighbor_ == position_->second.begin()) {
                move_to_previous_edge();
            } else {
                --neighbor_;
            }
            return *this;
        }

        BasicEdgeIterator operator--(int) {
            BasicEdgeIterator previous = *this;
            --(*this);
            return previous;
        }

        friend bool operator==(const BasicEdgeIterator& left, const BasicEdgeIterator& right) {
            if (left.graph_ != right.graph_) {
                return false;
            }
            if (left.graph_ == nullptr) {
                return true;
            }
            if (left.position_ != right.position_) {
                return false;
            }
            if (left.at_end_ || right.at_end_) {
                return left.at_end_ == right.at_end_;
            }
            return left.neighbor_ == right.neighbor_;
        }

        friend bool operator!=(const BasicEdgeIterator& left, const BasicEdgeIterator& right) {
            return !(left == right);
        }

    private:
        void ensure_dereferenceable() const {
            if (graph_ == nullptr || at_end_) {
                throw std::out_of_range("Итератор не указывает на ребро");
            }
        }

        void advance_to_edge() {
            if (graph_ == nullptr) {
                return;
            }
            at_end_ = position_ == graph_->adjacency_.end();
            while (position_ != graph_->adjacency_.end() && position_->second.empty()) {
                ++position_;
            }
            if (position_ != graph_->adjacency_.end()) {
                neighbor_ = position_->second.begin();
                at_end_ = false;
            } else {
                at_end_ = true;
            }
        }

        void move_to_previous_edge() {
            auto previous_vertex = position_;
            const auto first_vertex = graph_->adjacency_.begin();
            while (previous_vertex != first_vertex) {
                --previous_vertex;
                if (!previous_vertex->second.empty()) {
                    position_ = previous_vertex;
                    neighbor_ = position_->second.end();
                    --neighbor_;
                    at_end_ = false;
                    return;
                }
            }
            throw std::out_of_range("Нельзя переместить итератор перед первым ребром");
        }

        graph_pointer<IsConst> graph_ = nullptr;
        map_iterator<IsConst> position_{};
        neighbor_iterator<IsConst> neighbor_{};
        bool at_end_ = true;
    };

    template <bool IsConst>
    class BasicIncidentEdgeIterator {
        friend class DirectedGraph;
        template <bool>
        friend class BasicIncidentEdgeIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const edge_type*;
        using reference = const edge_type&;

        BasicIncidentEdgeIterator() = default;
        BasicIncidentEdgeIterator(BasicEdgeIterator<IsConst> position, const Value& vertex)
            : position_(std::move(position)), vertex_(vertex) {
            advance_to_incident_edge();
        }

        reference operator*() const { return *position_; }
        pointer operator->() const { return &operator*(); }

        BasicIncidentEdgeIterator& operator++() {
            if (position_.is_end()) {
                throw std::out_of_range("Нельзя переместить итератор после последнего ребра");
            }
            ++position_;
            advance_to_incident_edge();
            return *this;
        }

        BasicIncidentEdgeIterator operator++(int) {
            BasicIncidentEdgeIterator previous = *this;
            ++(*this);
            return previous;
        }

        BasicIncidentEdgeIterator& operator--() {
            const auto first_edge = edge_begin();
            const auto last_edge = edge_end();
            if (position_ == first_edge) {
                throw std::out_of_range("Нельзя переместить итератор перед первым ребром");
            }
            --position_;
            while (!is_incident()) {
                if (position_ == first_edge) {
                    throw std::out_of_range("Нельзя переместить итератор перед первым ребром");
                }
                --position_;
            }
            if (position_ == last_edge) {
                throw std::out_of_range("В графе нет рёбер, инцидентных вершине");
            }
            return *this;
        }

        BasicIncidentEdgeIterator operator--(int) {
            BasicIncidentEdgeIterator previous = *this;
            --(*this);
            return previous;
        }

        friend bool operator==(const BasicIncidentEdgeIterator& left,
                               const BasicIncidentEdgeIterator& right) {
            return left.position_ == right.position_ && left.vertex_ == right.vertex_;
        }

        friend bool operator!=(const BasicIncidentEdgeIterator& left,
                               const BasicIncidentEdgeIterator& right) {
            return !(left == right);
        }

    private:
        BasicEdgeIterator<IsConst> edge_begin() const {
            return BasicEdgeIterator<IsConst>(position_.graph_,
                                               position_.graph_->adjacency_.begin());
        }

        BasicEdgeIterator<IsConst> edge_end() const {
            return BasicEdgeIterator<IsConst>(position_.graph_,
                                               position_.graph_->adjacency_.end());
        }

        bool is_incident() const {
            if (position_.is_end()) {
                return false;
            }
            const edge_type edge = *position_;
            return edge.first == *vertex_ || edge.second == *vertex_;
        }

        void advance_to_incident_edge() {
            while (!position_.is_end() && !is_incident()) {
                ++position_;
            }
        }

        BasicEdgeIterator<IsConst> position_;
        std::optional<Value> vertex_;
    };

    template <bool IsConst>
    class BasicNeighborIterator {
        friend class DirectedGraph;
        template <bool>
        friend class BasicNeighborIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Value;
        using difference_type = std::ptrdiff_t;
        using pointer = const Value*;
        using reference = const Value&;

        BasicNeighborIterator() = default;
        BasicNeighborIterator(graph_pointer<IsConst> graph, map_iterator<IsConst> vertex,
                              neighbor_iterator<IsConst> neighbor)
            : graph_(graph), vertex_(vertex), neighbor_(neighbor) {}

        template <bool Const = IsConst, typename std::enable_if<Const, int>::type = 0>
        BasicNeighborIterator(const BasicNeighborIterator<false>& other)
            : graph_(other.graph_), vertex_(other.vertex_), neighbor_(other.neighbor_) {}

        reference operator*() const {
            ensure_dereferenceable();
            return neighbor_->first;
        }

        pointer operator->() const { return &operator*(); }

        BasicNeighborIterator& operator++() {
            ensure_dereferenceable();
            ++neighbor_;
            return *this;
        }

        BasicNeighborIterator operator++(int) {
            BasicNeighborIterator previous = *this;
            ++(*this);
            return previous;
        }

        BasicNeighborIterator& operator--() {
            if (graph_ == nullptr || vertex_ == graph_->adjacency_.end() ||
                neighbor_ == vertex_->second.begin()) {
                throw std::out_of_range("Нельзя переместить итератор перед первым соседом");
            }
            --neighbor_;
            return *this;
        }

        BasicNeighborIterator operator--(int) {
            BasicNeighborIterator previous = *this;
            --(*this);
            return previous;
        }

        friend bool operator==(const BasicNeighborIterator& left,
                               const BasicNeighborIterator& right) {
            if (left.graph_ != right.graph_ || left.vertex_ != right.vertex_) {
                return false;
            }
            return left.graph_ == nullptr || left.neighbor_ == right.neighbor_;
        }

        friend bool operator!=(const BasicNeighborIterator& left,
                               const BasicNeighborIterator& right) {
            return !(left == right);
        }

    private:
        void ensure_dereferenceable() const {
            if (graph_ == nullptr || vertex_ == graph_->adjacency_.end() ||
                neighbor_ == vertex_->second.end()) {
                throw std::out_of_range("Итератор не указывает на смежную вершину");
            }
        }

        graph_pointer<IsConst> graph_ = nullptr;
        map_iterator<IsConst> vertex_{};
        neighbor_iterator<IsConst> neighbor_{};
    };

    template <bool IsConst>
    class BasicVertexRange {
    public:
        using iterator = BasicVertexIterator<IsConst>;
        using const_iterator = BasicVertexIterator<true>;
        using reverse_iterator = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        explicit BasicVertexRange(graph_pointer<IsConst> graph) : graph_(graph) {}

        iterator begin() {
            return iterator(graph_, graph_->adjacency_.begin());
        }

        iterator end() {
            return iterator(graph_, graph_->adjacency_.end());
        }

        const_iterator begin() const {
            return const_iterator(graph_, graph_->adjacency_.begin());
        }

        const_iterator end() const {
            return const_iterator(graph_, graph_->adjacency_.end());
        }

        const_iterator cbegin() const { return begin(); }
        const_iterator cend() const { return end(); }
        reverse_iterator rbegin() { return reverse_iterator(end()); }
        reverse_iterator rend() { return reverse_iterator(begin()); }
        const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
        const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
        const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
        const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }
        std::size_t size() const { return graph_->vertex_count(); }
        bool empty() const { return graph_->empty(); }

    private:
        graph_pointer<IsConst> graph_;
    };

    template <bool IsConst>
    class BasicEdgeRange {
    public:
        using iterator = BasicEdgeIterator<IsConst>;
        using const_iterator = BasicEdgeIterator<true>;
        using reverse_iterator = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        explicit BasicEdgeRange(graph_pointer<IsConst> graph) : graph_(graph) {}

        iterator begin() {
            return iterator(graph_, graph_->adjacency_.begin());
        }

        iterator end() {
            return iterator(graph_, graph_->adjacency_.end());
        }

        const_iterator begin() const {
            return const_iterator(graph_, graph_->adjacency_.begin());
        }

        const_iterator end() const {
            return const_iterator(graph_, graph_->adjacency_.end());
        }

        const_iterator cbegin() const { return begin(); }
        const_iterator cend() const { return end(); }
        reverse_iterator rbegin() { return reverse_iterator(end()); }
        reverse_iterator rend() { return reverse_iterator(begin()); }
        const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
        const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
        const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
        const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }
        std::size_t size() const { return graph_->edge_count(); }
        bool empty() const { return graph_->edge_count() == 0; }

    private:
        graph_pointer<IsConst> graph_;
    };

    template <bool IsConst>
    class BasicIncidentEdgeRange {
    public:
        using iterator = BasicIncidentEdgeIterator<IsConst>;
        using const_iterator = BasicIncidentEdgeIterator<true>;
        using reverse_iterator = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        BasicIncidentEdgeRange(graph_pointer<IsConst> graph, Value vertex)
            : graph_(graph), vertex_(std::move(vertex)) {}

        iterator begin() {
            return iterator(BasicEdgeIterator<IsConst>(graph_, graph_->adjacency_.begin()),
                            vertex_);
        }

        iterator end() {
            return iterator(BasicEdgeIterator<IsConst>(graph_, graph_->adjacency_.end()),
                            vertex_);
        }

        const_iterator begin() const {
            return const_iterator(BasicEdgeIterator<true>(graph_, graph_->adjacency_.begin()),
                                  vertex_);
        }

        const_iterator end() const {
            return const_iterator(BasicEdgeIterator<true>(graph_, graph_->adjacency_.end()),
                                  vertex_);
        }

        const_iterator cbegin() const { return begin(); }
        const_iterator cend() const { return end(); }
        reverse_iterator rbegin() { return reverse_iterator(end()); }
        reverse_iterator rend() { return reverse_iterator(begin()); }
        const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
        const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
        const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
        const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }
        std::size_t size() const {
            std::size_t result = 0;
            for (const auto& entry : graph_->adjacency_) {
                for (const auto& adjacent : entry.second) {
                    if (entry.first == vertex_ || adjacent.first == vertex_) {
                        ++result;
                    }
                }
            }
            return result;
        }
        bool empty() const { return size() == 0; }

    private:
        graph_pointer<IsConst> graph_;
        Value vertex_;
    };

    template <bool IsConst>
    class BasicNeighborRange {
    public:
        using iterator = BasicNeighborIterator<IsConst>;
        using const_iterator = BasicNeighborIterator<true>;
        using reverse_iterator = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        BasicNeighborRange(graph_pointer<IsConst> graph, Value vertex)
            : graph_(graph), vertex_(std::move(vertex)) {}

        iterator begin() {
            const auto position = graph_->adjacency_.find(vertex_);
            if (position == graph_->adjacency_.end()) {
                return iterator(graph_, position, neighbor_iterator<IsConst>{});
            }
            return iterator(graph_, position, position->second.begin());
        }

        iterator end() {
            const auto position = graph_->adjacency_.find(vertex_);
            if (position == graph_->adjacency_.end()) {
                return iterator(graph_, position, neighbor_iterator<IsConst>{});
            }
            return iterator(graph_, position, position->second.end());
        }

        const_iterator begin() const {
            const auto position = graph_->adjacency_.find(vertex_);
            if (position == graph_->adjacency_.end()) {
                return const_iterator(graph_, position, typename outgoing_type::const_iterator{});
            }
            return const_iterator(graph_, position, position->second.begin());
        }

        const_iterator end() const {
            const auto position = graph_->adjacency_.find(vertex_);
            if (position == graph_->adjacency_.end()) {
                return const_iterator(graph_, position, typename outgoing_type::const_iterator{});
            }
            return const_iterator(graph_, position, position->second.end());
        }

        const_iterator cbegin() const { return begin(); }
        const_iterator cend() const { return end(); }
        reverse_iterator rbegin() { return reverse_iterator(end()); }
        reverse_iterator rend() { return reverse_iterator(begin()); }
        const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
        const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
        const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
        const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }
        std::size_t size() const { return static_cast<std::size_t>(std::distance(cbegin(), cend())); }
        bool empty() const { return cbegin() == cend(); }

    private:
        graph_pointer<IsConst> graph_;
        Value vertex_;
    };

    using vertex_range = BasicVertexRange<false>;
    using const_vertex_range = BasicVertexRange<true>;
    using edge_range = BasicEdgeRange<false>;
    using const_edge_range = BasicEdgeRange<true>;
    using incident_edge_range = BasicIncidentEdgeRange<false>;
    using const_incident_edge_range = BasicIncidentEdgeRange<true>;
    using adjacent_vertex_range = BasicNeighborRange<false>;
    using const_adjacent_vertex_range = BasicNeighborRange<true>;

    using vertex_iterator = typename vertex_range::iterator;
    using const_vertex_iterator = typename vertex_range::const_iterator;
    using edge_iterator = typename edge_range::iterator;
    using const_edge_iterator = typename edge_range::const_iterator;
    using incident_edge_iterator = typename incident_edge_range::iterator;
    using const_incident_edge_iterator = typename incident_edge_range::const_iterator;
    using adjacent_vertex_iterator = typename adjacent_vertex_range::iterator;
    using const_adjacent_vertex_iterator = typename adjacent_vertex_range::const_iterator;

    using reverse_vertex_iterator = typename vertex_range::reverse_iterator;
    using const_reverse_vertex_iterator = typename vertex_range::const_reverse_iterator;
    using reverse_edge_iterator = typename edge_range::reverse_iterator;
    using const_reverse_edge_iterator = typename edge_range::const_reverse_iterator;
    using reverse_incident_edge_iterator = typename incident_edge_range::reverse_iterator;
    using const_reverse_incident_edge_iterator =
        typename incident_edge_range::const_reverse_iterator;
    using reverse_adjacent_vertex_iterator = typename adjacent_vertex_range::reverse_iterator;
    using const_reverse_adjacent_vertex_iterator =
        typename adjacent_vertex_range::const_reverse_iterator;

    DirectedGraph() = default;
    DirectedGraph(const DirectedGraph&) = default;
    DirectedGraph(DirectedGraph&& other)
        : adjacency_(std::move(other.adjacency_)), edge_count_(other.edge_count_) {
        other.clear();
    }
    DirectedGraph& operator=(const DirectedGraph&) = default;
    DirectedGraph& operator=(DirectedGraph&& other) {
        if (this != &other) {
            adjacency_ = std::move(other.adjacency_);
            edge_count_ = other.edge_count_;
            other.clear();
        }
        return *this;
    }
    ~DirectedGraph() = default;

    bool empty() const noexcept { return adjacency_.empty(); }
    std::size_t vertex_count() const noexcept { return adjacency_.size(); }
    std::size_t edge_count() const noexcept { return edge_count_; }

    void clear() noexcept {
        adjacency_.clear();
        edge_count_ = 0;
    }

    bool contains_vertex(const Value& vertex) const {
        return adjacency_.find(vertex) != adjacency_.end();
    }

    bool contains_edge(const Value& source, const Value& target) const {
        const auto source_position = adjacency_.find(source);
        return source_position != adjacency_.end() &&
               source_position->second.find(target) != source_position->second.end();
    }

    bool add_vertex(const Value& vertex) {
        return adjacency_.emplace(vertex, outgoing_type{}).second;
    }

    bool add_edge(const Value& source, const Value& target) {
        auto source_position = adjacency_.find(source);
        const auto target_position = adjacency_.find(target);
        if (source_position == adjacency_.end() || target_position == adjacency_.end()) {
            throw std::out_of_range("Обе вершины ребра должны существовать");
        }
        const bool inserted =
            source_position->second.emplace(target, edge_type{source, target}).second;
        if (inserted) {
            ++edge_count_;
        }
        return inserted;
    }

    bool erase_vertex(const Value& vertex) {
        const auto vertex_position = adjacency_.find(vertex);
        if (vertex_position == adjacency_.end()) {
            return false;
        }

        edge_count_ -= vertex_position->second.size();
        adjacency_.erase(vertex_position);
        for (auto& entry : adjacency_) {
            if (entry.second.erase(vertex) != 0) {
                --edge_count_;
            }
        }
        return true;
    }

    bool erase_edge(const Value& source, const Value& target) {
        auto source_position = adjacency_.find(source);
        if (source_position == adjacency_.end() || adjacency_.find(target) == adjacency_.end()) {
            return false;
        }
        const bool erased = source_position->second.erase(target) != 0;
        if (erased) {
            --edge_count_;
        }
        return erased;
    }

    bool erase_vertex(vertex_iterator position) {
        ensure_iterator_owner<false>(position.graph_);
        return erase_vertex(*position);
    }

    bool erase_vertex(const_vertex_iterator position) {
        ensure_iterator_owner<true>(position.graph_);
        return erase_vertex(*position);
    }

    bool erase_edge(edge_iterator position) {
        ensure_iterator_owner<false>(position.graph_);
        const edge_type edge = *position;
        return erase_edge(edge.first, edge.second);
    }

    bool erase_edge(const_edge_iterator position) {
        ensure_iterator_owner<true>(position.graph_);
        const edge_type edge = *position;
        return erase_edge(edge.first, edge.second);
    }

    std::size_t out_degree(const Value& vertex) const { return find_vertex(vertex).size(); }

    std::size_t in_degree(const Value& vertex) const {
        find_vertex(vertex);
        std::size_t result = 0;
        for (const auto& entry : adjacency_) {
            result += entry.second.count(vertex);
        }
        return result;
    }

    std::size_t degree(const Value& vertex) const {
        return in_degree(vertex) + out_degree(vertex);
    }

    std::size_t edge_degree(const Value& source, const Value& target) const {
        if (!contains_edge(source, target)) {
            throw std::out_of_range("Ребро не существует");
        }
        std::size_t result = 0;
        for (const auto& entry : adjacency_) {
            for (const auto& adjacent : entry.second) {
                const edge_type& candidate = adjacent.second;
                if (candidate != edge_type{source, target} &&
                    (candidate.first == source || candidate.second == source ||
                     candidate.first == target || candidate.second == target)) {
                    ++result;
                }
            }
        }
        return result;
    }

    vertex_range vertices() { return vertex_range(this); }
    const_vertex_range vertices() const { return const_vertex_range(this); }
    edge_range edges() { return edge_range(this); }
    const_edge_range edges() const { return const_edge_range(this); }

    incident_edge_range incident_edges(const Value& vertex) {
        find_vertex(vertex);
        return incident_edge_range(this, vertex);
    }

    const_incident_edge_range incident_edges(const Value& vertex) const {
        find_vertex(vertex);
        return const_incident_edge_range(this, vertex);
    }

    adjacent_vertex_range adjacent_vertices(const Value& vertex) {
        find_vertex(vertex);
        return adjacent_vertex_range(this, vertex);
    }

    const_adjacent_vertex_range adjacent_vertices(const Value& vertex) const {
        find_vertex(vertex);
        return const_adjacent_vertex_range(this, vertex);
    }

    std::vector<Value> predecessors(const Value& vertex) const {
        find_vertex(vertex);
        std::vector<Value> result;
        for (const auto& entry : adjacency_) {
            if (entry.second.find(vertex) != entry.second.end()) {
                result.push_back(entry.first);
            }
        }
        return result;
    }

    friend bool operator==(const DirectedGraph& left, const DirectedGraph& right) {
        return left.adjacency_ == right.adjacency_;
    }

    friend bool operator!=(const DirectedGraph& left, const DirectedGraph& right) {
        return !(left == right);
    }

    friend bool operator<(const DirectedGraph& left, const DirectedGraph& right) {
        return left.adjacency_ < right.adjacency_;
    }

    friend bool operator>(const DirectedGraph& left, const DirectedGraph& right) {
        return right < left;
    }

    friend bool operator<=(const DirectedGraph& left, const DirectedGraph& right) {
        return !(right < left);
    }

    friend bool operator>=(const DirectedGraph& left, const DirectedGraph& right) {
        return !(left < right);
    }

    friend std::ostream& operator<<(std::ostream& output, const DirectedGraph& graph) {
        output << "Вершины: ";
        const auto vertex_list = graph.vertices();
        bool first_vertex = true;
        std::for_each(vertex_list.cbegin(), vertex_list.cend(), [&](const Value& vertex) {
            if (!first_vertex) {
                output << ", ";
            }
            output << vertex;
            first_vertex = false;
        });

        output << "\nРёбра: ";
        const auto edge_list = graph.edges();
        bool first_edge = true;
        std::for_each(edge_list.cbegin(), edge_list.cend(), [&](const edge_type& edge) {
            if (!first_edge) {
                output << ", ";
            }
            output << '(' << edge.first << " -> " << edge.second << ')';
            first_edge = false;
        });
        return output;
    }

private:
    template <bool IsConst>
    void ensure_iterator_owner(graph_pointer<IsConst> graph) const {
        if (graph != this) {
            throw std::invalid_argument("Итератор принадлежит другому графу");
        }
    }

    const outgoing_type& find_vertex(const Value& vertex) const {
        const auto position = adjacency_.find(vertex);
        if (position == adjacency_.end()) {
            throw std::out_of_range("Вершина не существует");
        }
        return position->second;
    }

    adjacency_type adjacency_;
    std::size_t edge_count_ = 0;
};

}  // namespace lab4

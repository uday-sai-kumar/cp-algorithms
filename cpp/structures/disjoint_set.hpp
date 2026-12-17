#pragma once

#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class DisjointSet {
public:
    explicit DisjointSet(std::size_t size)
        : parent_(size), size_(size, 1), components_(size) {
        std::iota(parent_.begin(), parent_.end(), std::size_t{0});
    }

    // docs:begin find-root-iterative
    std::size_t find(std::size_t vertex) {
        if (vertex >= parent_.size()) throw std::out_of_range("invalid vertex");
        while (parent_[vertex] != vertex) {
            parent_[vertex] = parent_[parent_[vertex]];
            vertex = parent_[vertex];
        }
        return vertex;
    }
    // docs:end find-root-iterative

    // docs:begin find-root-recursive
    std::size_t find_recursive(std::size_t vertex) {
        if (vertex >= parent_.size()) throw std::out_of_range("invalid vertex");
        if (parent_[vertex] != vertex) {
            parent_[vertex] = find_recursive(parent_[vertex]);
        }
        return parent_[vertex];
    }
    // docs:end find-root-recursive

    bool unite(std::size_t a, std::size_t b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }

    std::size_t component_size(std::size_t vertex) { return size_[find(vertex)]; }
    std::size_t components() const { return components_; }

private:
    std::vector<std::size_t> parent_, size_;
    std::size_t components_;
};

}  // namespace cp

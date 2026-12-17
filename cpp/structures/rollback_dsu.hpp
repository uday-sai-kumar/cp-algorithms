#pragma once

#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class RollbackDisjointSet {
    struct Change {
        std::size_t child, parent, old_size;
    };

public:
    explicit RollbackDisjointSet(std::size_t size)
        : parent_(size), size_(size, 1), components_(size) {
        std::iota(parent_.begin(), parent_.end(), std::size_t{0});
    }

    std::size_t find(std::size_t vertex) const {
        if (vertex >= parent_.size()) throw std::out_of_range("invalid vertex");
        // Leave paths intact so each successful union has one undo record.
        while (vertex != parent_[vertex]) vertex = parent_[vertex];
        return vertex;
    }

    bool unite(std::size_t a, std::size_t b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        changes_.push_back({b, a, size_[a]});
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }

    std::size_t snapshot() const { return changes_.size(); }

    void rollback(std::size_t snapshot) {
        if (snapshot > changes_.size()) throw std::out_of_range("invalid snapshot");
        while (changes_.size() > snapshot) {
            const auto change = changes_.back();
            changes_.pop_back();
            parent_[change.child] = change.child;
            size_[change.parent] = change.old_size;
            ++components_;
        }
    }

    std::size_t component_size(std::size_t vertex) const { return size_[find(vertex)]; }
    std::size_t components() const { return components_; }

private:
    std::vector<std::size_t> parent_, size_;
    std::vector<Change> changes_;
    std::size_t components_;
};

}  // namespace cp

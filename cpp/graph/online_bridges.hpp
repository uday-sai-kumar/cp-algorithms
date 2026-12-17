#pragma once

#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class OnlineBridges {
public:
    explicit OnlineBridges(int vertices) {
        if (vertices < 0) throw std::invalid_argument("negative vertex count");
        block_.resize(vertices);
        component_.resize(vertices);
        component_size_.assign(vertices, 1);
        parent_.assign(vertices, -1);
        visited_.resize(vertices);
        std::iota(block_.begin(), block_.end(), 0);
        std::iota(component_.begin(), component_.end(), 0);
    }

    int bridge_count() const { return bridges_; }

    int add_edge(int a, int b) {
        check(a);
        check(b);
        a = block(a);
        b = block(b);
        if (a == b) return bridges_;

        int ac = component(a), bc = component(b);
        if (ac == bc) {
            close_cycle(a, b);
        } else {
            if (component_size_[ac] > component_size_[bc]) {
                std::swap(a, b);
                std::swap(ac, bc);
            }
            reroot(a);
            parent_[a] = b;
            component_[a] = b;
            component_size_[bc] += component_size_[a];
            ++bridges_;
        }
        return bridges_;
    }

private:
    std::vector<int> block_, component_, component_size_, parent_, visited_;
    int stamp_ = 0, bridges_ = 0;

    void check(int vertex) const {
        if (vertex < 0 || static_cast<std::size_t>(vertex) >= block_.size()) {
            throw std::out_of_range("invalid edge endpoint");
        }
    }

    int block(int vertex) {
        if (vertex == -1) return -1;
        int root = vertex;
        while (block_[root] != root) root = block_[root];
        while (vertex != root) {
            int next = block_[vertex];
            block_[vertex] = root;
            vertex = next;
        }
        return root;
    }

    int component(int vertex) {
        vertex = block(vertex);
        int root = vertex;
        while (block(component_[root]) != root) root = block(component_[root]);
        while (vertex != root) {
            int next = block(component_[vertex]);
            component_[vertex] = root;
            vertex = next;
        }
        return root;
    }

    void reroot(int vertex) {
        int new_root = vertex, child = -1;
        while (vertex != -1) {
            int next = block(parent_[vertex]);
            parent_[vertex] = child;
            component_[vertex] = new_root;
            child = vertex;
            vertex = next;
        }
        component_size_[new_root] = component_size_[child];
    }

    void close_cycle(int a, int b) {
        ++stamp_;
        std::vector<int> path[2];
        int endpoints[2]{a, b};
        int common = -1;
        for (int side = 0; common == -1; side ^= 1) {
            int vertex = block(endpoints[side]);
            if (vertex == -1) continue;
            path[side].push_back(vertex);
            if (visited_[vertex] == stamp_) {
                common = vertex;
            } else {
                visited_[vertex] = stamp_;
                endpoints[side] = parent_[vertex];
            }
        }
        for (const auto& side : path) {
            for (int vertex : side) {
                if (vertex == common) break;
                block_[vertex] = common;
                --bridges_;
            }
        }
    }
};

}  // namespace cp

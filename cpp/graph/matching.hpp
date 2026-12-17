#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct BipartiteMatching {
    std::vector<int> left_to_right;
    std::vector<int> right_to_left;
};

// Kuhn augmenting paths, explored without recursion.
// docs:begin kuhn-iterative
inline BipartiteMatching maximum_bipartite_matching(
        const std::vector<std::vector<int>>& adjacency, int right_count) {
    if (right_count < 0) throw std::invalid_argument("negative right-side size");
    const int left_count = static_cast<int>(adjacency.size());
    BipartiteMatching matching{std::vector<int>(left_count, -1),
                                std::vector<int>(right_count, -1)};
    auto& [left_to_right, right_to_left] = matching;
    std::vector<int> seen(left_count, -1);
    std::vector<std::pair<int, int>> parent(left_count);
    std::vector<int> stack;
    for (int root = 0; root < left_count; ++root) {
        stack.push_back(root);
        seen[root] = root;
        bool augmented = false;
        while (!stack.empty() && !augmented) {
            int left = stack.back();
            stack.pop_back();
            for (int right : adjacency[left]) {
                int partner = right_to_left.at(right);
                if (partner == -1) {
                    for (;;) {
                        left_to_right[left] = right;
                        right_to_left[right] = left;
                        if (left == root) break;
                        auto [previous, previous_right] = parent[left];
                        left = previous;
                        right = previous_right;
                    }
                    augmented = true;
                    break;
                }
                if (seen[partner] != root) {
                    seen[partner] = root;
                    parent[partner] = {left, right};
                    stack.push_back(partner);
                }
            }
        }
        stack.clear();
    }
    return matching;
}
// docs:end kuhn-iterative

// docs:begin kuhn-recursive
inline BipartiteMatching maximum_bipartite_matching_recursive(
        const std::vector<std::vector<int>>& adjacency, int right_count) {
    if (right_count < 0) throw std::invalid_argument("negative right-side size");
    const int left_count = static_cast<int>(adjacency.size());
    BipartiteMatching matching{std::vector<int>(left_count, -1),
                                std::vector<int>(right_count, -1)};
    auto& [left_to_right, right_to_left] = matching;
    std::vector<int> seen(left_count, -1);
    const auto augment = [&](const auto& self, int left, int root) -> bool {
        seen[left] = root;
        for (int right : adjacency[left]) {
            int partner = right_to_left.at(right);
            if (partner == -1 || (seen[partner] != root && self(self, partner, root))) {
                left_to_right[left] = right;
                right_to_left[right] = left;
                return true;
            }
        }
        return false;
    };
    for (int root = 0; root < left_count; ++root) {
        augment(augment, root, root);
    }
    return matching;
}
// docs:end kuhn-recursive

}  // namespace cp

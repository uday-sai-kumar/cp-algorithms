#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {

// Each slot ends a block whose length is the lowest set bit of its index.
class Fenwick {
public:
    explicit Fenwick(const std::vector<std::int64_t>& values)
        : tree_(values.size() + 1) {
        for (std::size_t i = 1; i < tree_.size(); ++i) {
            tree_[i] += values[i - 1];
            const std::size_t parent = i + lowbit(i);
            if (parent < tree_.size()) tree_[parent] += tree_[i];
        }
    }

    void add(std::size_t index, std::int64_t delta) {
        if (index >= tree_.size() - 1) throw std::out_of_range("invalid index");
        for (std::size_t i = index + 1; i < tree_.size(); i += lowbit(i)) {
            tree_[i] += delta;
        }
    }

    // docs:begin prefix-sum-iterative
    std::int64_t prefix_sum(std::size_t end) const {
        if (end >= tree_.size()) throw std::out_of_range("invalid prefix");
        std::int64_t sum = 0;
        for (; end > 0; end -= lowbit(end)) sum += tree_[end];
        return sum;
    }
    // docs:end prefix-sum-iterative

    // docs:begin prefix-sum-recursive
    std::int64_t prefix_sum_recursive(std::size_t end) const {
        if (end >= tree_.size()) throw std::out_of_range("invalid prefix");
        if (end == 0) return 0;
        return tree_[end] + prefix_sum_recursive(end - lowbit(end));
    }
    // docs:end prefix-sum-recursive

    std::int64_t range_sum(std::size_t left, std::size_t right) const {
        if (left > right) throw std::out_of_range("invalid range");
        return prefix_sum(right) - prefix_sum(left);
    }

private:
    static std::size_t lowbit(std::size_t index) {
        return index & (std::size_t{0} - index);
    }

    std::vector<std::int64_t> tree_;
};

}  // namespace cp

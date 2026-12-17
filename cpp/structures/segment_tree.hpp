#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {

class SegmentSum {
public:
    explicit SegmentSum(const std::vector<std::int64_t>& values)
        : size_(values.size()), tree_(2 * size_) {
        std::copy(values.begin(), values.end(), tree_.begin() + size_);
        for (std::size_t node = size_; node > 1;) {
            --node;
            tree_[node] = tree_[2 * node] + tree_[2 * node + 1];
        }
    }

    void set(std::size_t index, std::int64_t value) {
        if (index >= size_) throw std::out_of_range("invalid index");
        std::size_t node = index + size_;
        tree_[node] = value;
        while (node > 1) {
            node /= 2;
            tree_[node] = tree_[2 * node] + tree_[2 * node + 1];
        }
    }

    std::int64_t range_sum(std::size_t left, std::size_t right) const {
        if (left > right || right > size_) throw std::out_of_range("invalid range");
        left += size_;
        right += size_;
        std::int64_t result = 0;
        while (left < right) {
            if (left % 2) result += tree_[left++];
            if (right % 2) result += tree_[--right];
            left /= 2;
            right /= 2;
        }
        return result;
    }

private:
    std::size_t size_;
    std::vector<std::int64_t> tree_;
};

class LazySegmentSum {
public:
    explicit LazySegmentSum(const std::vector<std::int64_t>& values)
        : size_(values.size()) {
        while (base_ < size_) base_ *= 2;
        sums_.assign(2 * base_, 0);
        pending_.assign(2 * base_, 0);
        std::copy(values.begin(), values.end(), sums_.begin() + base_);
        for (std::size_t node = base_; node > 1;) {
            --node;
            sums_[node] = sums_[2 * node] + sums_[2 * node + 1];
        }
    }

    void add(std::size_t left, std::size_t right, std::int64_t delta) {
        check_range(left, right);
        if (left < right) add_impl(1, 0, base_, left, right, delta);
    }

    // docs:begin lazy-range-sum-recursive
    std::int64_t range_sum(std::size_t left, std::size_t right) const {
        check_range(left, right);
        if (left == right) return 0;

        auto sum = [&](auto&& visit, std::size_t node, std::size_t begin,
                       std::size_t end, std::int64_t inherited) -> std::int64_t {
            if (right <= begin || end <= left) return 0;
            if (left <= begin && end <= right) {
                return sums_[node] + inherited * static_cast<std::int64_t>(end - begin);
            }
            const auto mid = begin + (end - begin) / 2;
            inherited += pending_[node];
            return visit(visit, 2 * node, begin, mid, inherited)
                   + visit(visit, 2 * node + 1, mid, end, inherited);
        };
        return sum(sum, 1, 0, base_, 0);
    }
    // docs:end lazy-range-sum-recursive

    // docs:begin lazy-range-sum-iterative
    std::int64_t range_sum_iterative(std::size_t left, std::size_t right) const {
        check_range(left, right);
        if (left == right) return 0;

        struct Frame {
            std::size_t node, begin, end;
            std::int64_t inherited;
        };
        std::vector<Frame> stack{{1, 0, base_, 0}};
        std::int64_t result = 0;
        while (!stack.empty()) {
            auto [node, begin, end, inherited] = stack.back();
            stack.pop_back();
            if (right <= begin || end <= left) continue;
            if (left <= begin && end <= right) {
                result += sums_[node] + inherited * static_cast<std::int64_t>(end - begin);
                continue;
            }
            const auto mid = begin + (end - begin) / 2;
            inherited += pending_[node];
            stack.push_back({2 * node + 1, mid, end, inherited});
            stack.push_back({2 * node, begin, mid, inherited});
        }
        return result;
    }
    // docs:end lazy-range-sum-iterative

private:
    void check_range(std::size_t left, std::size_t right) const {
        if (left > right || right > size_) throw std::out_of_range("invalid range");
    }

    // A node's pending delta applies evenly across the entire node interval.
    // Its own sum includes that delta while its children do not.
    void add_impl(std::size_t node, std::size_t begin, std::size_t end,
                  std::size_t left, std::size_t right, std::int64_t delta) {
        if (right <= begin || end <= left) return;
        if (left <= begin && end <= right) {
            pending_[node] += delta;
            sums_[node] += delta * static_cast<std::int64_t>(end - begin);
            return;
        }
        const auto mid = begin + (end - begin) / 2;
        add_impl(2 * node, begin, mid, left, right, delta);
        add_impl(2 * node + 1, mid, end, left, right, delta);
        sums_[node] = sums_[2 * node] + sums_[2 * node + 1]
                      + pending_[node] * static_cast<std::int64_t>(end - begin);
    }

    std::size_t size_, base_ = 1;
    std::vector<std::int64_t> sums_, pending_;
};

}  // namespace cp

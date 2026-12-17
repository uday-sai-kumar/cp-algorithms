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

    std::int64_t range_sum(std::size_t left, std::size_t right) const {
        check_range(left, right);
        return left == right ? 0 : sum_impl(1, 0, base_, left, right, 0);
    }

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

    std::int64_t sum_impl(std::size_t node, std::size_t begin, std::size_t end,
                          std::size_t left, std::size_t right,
                          std::int64_t inherited) const {
        if (right <= begin || end <= left) return 0;
        if (left <= begin && end <= right) {
            return sums_[node] + inherited * static_cast<std::int64_t>(end - begin);
        }
        const auto mid = begin + (end - begin) / 2;
        inherited += pending_[node];
        return sum_impl(2 * node, begin, mid, left, right, inherited)
               + sum_impl(2 * node + 1, mid, end, left, right, inherited);
    }

    std::size_t size_, base_ = 1;
    std::vector<std::int64_t> sums_, pending_;
};

}  // namespace cp

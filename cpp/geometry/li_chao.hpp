#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct AffineLine {
    std::int64_t slope, intercept;
    std::int64_t at(std::int64_t x) const { return slope * x + intercept; }
};

class LiChaoMin {
public:
    explicit LiChaoMin(std::vector<std::int64_t> xs) : xs_(std::move(xs)) {
        std::ranges::sort(xs_);
        xs_.erase(std::ranges::unique(xs_).begin(), xs_.end());
        if (xs_.empty()) throw std::invalid_argument("need at least one x-coordinate");
        if (xs_.size() > tree_.max_size() / 4) throw std::length_error("too many x-coordinates");
        tree_.resize(4 * xs_.size());
    }

    void add(AffineLine line) { insert(1, 0, xs_.size(), line); }

// docs:begin li-chao-insert-iterative
    void add_iterative(AffineLine line) {
        std::size_t node = 1, left = 0, right = xs_.size();
        while (true) {
            auto& saved = tree_[node];
            if (!saved) {
                saved = line;
                return;
            }
            const auto middle = left + (right - left) / 2;
            const bool better_left = line.at(xs_[left]) < saved->at(xs_[left]);
            const bool better_mid = line.at(xs_[middle]) < saved->at(xs_[middle]);
            if (better_mid) std::swap(line, *saved);
            if (right - left == 1) return;
            if (better_left != better_mid) {
                node *= 2;
                right = middle;
            } else {
                node = node * 2 + 1;
                left = middle;
            }
        }
    }
// docs:end li-chao-insert-iterative

    std::optional<std::int64_t> query(std::int64_t x) const {
        auto it = std::ranges::lower_bound(xs_, x);
        if (it == xs_.end() || *it != x) throw std::invalid_argument("x outside the registered coordinates");
        auto position = static_cast<std::size_t>(it - xs_.begin());
        std::size_t node = 1, left = 0, right = xs_.size();
        std::optional<std::int64_t> best;
        while (true) {
            if (tree_[node]) {
                auto value = tree_[node]->at(x);
                if (!best || value < *best) best = value;
            }
            if (right - left == 1) return best;
            auto middle = left + (right - left) / 2;
            if (position < middle) {
                right = middle;
                node *= 2;
            } else {
                left = middle;
                node = node * 2 + 1;
            }
        }
    }

private:
    std::vector<std::int64_t> xs_;
    std::vector<std::optional<AffineLine>> tree_;

// docs:begin li-chao-insert-recursive
    void insert(std::size_t node, std::size_t left, std::size_t right, AffineLine line) {
        auto& saved = tree_[node];
        if (!saved) {
            saved = line;
            return;
        }
        auto middle = left + (right - left) / 2;
        bool better_left = line.at(xs_[left]) < saved->at(xs_[left]);
        bool better_mid = line.at(xs_[middle]) < saved->at(xs_[middle]);
        if (better_mid) std::swap(line, *saved);
        if (right - left == 1) return;
        if (better_left != better_mid) insert(node * 2, left, middle, line);
        else insert(node * 2 + 1, middle, right, line);
    }
// docs:end li-chao-insert-recursive
};

}  // namespace cp

#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class PlusMinusOneRmq {
public:
    explicit PlusMinusOneRmq(std::vector<long long> values) : values_(std::move(values)) {
        if (values_.empty()) throw std::invalid_argument("RMQ requires values");
        for (std::size_t i = 1; i < values_.size(); ++i) {
            long long a = values_[i - 1], b = values_[i];
            if (!(a < b ? a == b - 1 : b < a && b == a - 1)) {
                throw std::invalid_argument("adjacent values must differ by exactly one");
            }
        }
        width_ = std::max(1, (std::bit_width(values_.size()) - 1) / 2);
        micro_.resize(std::size_t{1} << (width_ - 1));
        std::size_t blocks = (values_.size() - 1) / width_ + 1;
        std::vector<std::size_t> block_minima;
        for (std::size_t block = 0; block < blocks; ++block) {
            std::size_t begin = block * width_;
            std::size_t count = std::min(width_, values_.size() - begin);
            std::size_t mask = 0;
            for (std::size_t offset = 1; offset < count; ++offset) {
                if (values_[begin + offset] > values_[begin + offset - 1]) {
                    mask |= std::size_t{1} << (offset - 1);
                }
            }
            masks_.push_back(mask);
            auto& table = micro_[mask];
            if (table.empty()) table = make_table(mask);
            block_minima.push_back(inside(block, 0, count - 1));
        }
        macro_.push_back(std::move(block_minima));
        for (int level = 1; level < std::bit_width(blocks); ++level) {
            std::size_t half = std::size_t{1} << (level - 1);
            const auto& previous = macro_.back();
            std::vector<std::size_t> row;
            row.reserve(previous.size() - half);
            for (std::size_t i = 0; i + half < previous.size(); ++i) {
                row.push_back(better(previous[i], previous[i + half]));
            }
            macro_.push_back(std::move(row));
        }
    }

    // Return the leftmost minimum in a nonempty half-open interval.
    std::size_t minimum_index(std::size_t left, std::size_t right) const {
        if (left >= right || right > values_.size()) throw std::out_of_range("invalid RMQ interval");
        --right;
        std::size_t first = left / width_, last = right / width_;
        if (first == last) return inside(first, left % width_, right % width_);
        std::size_t answer = better(inside(first, left % width_, width_ - 1),
                                    inside(last, 0, right % width_));
        if (last > first + 1) {
            std::size_t level = std::bit_width(last - first - 1) - 1;
            const auto& row = macro_[level];
            answer = better(answer, better(row[first + 1], row[last - (std::size_t{1} << level)]));
        }
        return answer;
    }

private:
    std::vector<long long> values_;
    std::size_t width_;
    std::vector<std::size_t> masks_;
    std::vector<std::vector<std::size_t>> micro_, macro_;

    std::size_t better(std::size_t a, std::size_t b) const {
        if (values_[a] != values_[b]) return values_[a] < values_[b] ? a : b;
        return std::min(a, b);
    }

    std::size_t inside(std::size_t block, std::size_t left, std::size_t right) const {
        return block * width_ + micro_[masks_[block]][left * width_ + right];
    }

    std::vector<std::size_t> make_table(std::size_t mask) const {
        std::vector<int> height(width_);
        for (std::size_t i = 1; i < width_; ++i) {
            height[i] = height[i - 1] + ((mask >> (i - 1) & 1) != 0 ? 1 : -1);
        }
        std::vector<std::size_t> table(width_ * width_);
        for (std::size_t left = 0; left < width_; ++left) {
            std::size_t best = left;
            for (std::size_t right = left; right < width_; ++right) {
                if (height[right] < height[best]) best = right;
                table[left * width_ + right] = best;
            }
        }
        return table;
    }
};

class FarachColtonBenderLca {
public:
    FarachColtonBenderLca(int n, const std::vector<std::pair<int, int>>& edges, int root = 0) {
        if (n <= 0 || root < 0 || root >= n
                || edges.size() != static_cast<std::size_t>(n - 1)) {
            throw std::invalid_argument("expected a nonempty rooted tree");
        }
        std::vector<std::vector<int>> graph(n);
        for (auto [a, b] : edges) {
            graph.at(a).push_back(b);
            graph.at(b).push_back(a);
        }
        first_.resize(n);
        std::vector<int> depth(n, -1);
        depth[root] = 0;
        int reached = 1;
        tour_.push_back(root);
        std::vector<std::pair<int, std::size_t>> frames{{root, 0}};
        while (!frames.empty()) {
            auto& [vertex, edge] = frames.back();
            if (edge == graph[vertex].size()) {
                frames.pop_back();
                if (!frames.empty()) tour_.push_back(frames.back().first);
            } else {
                int next = graph[vertex][edge++];
                if (depth[next] == -1) {
                    depth[next] = depth[vertex] + 1;
                    ++reached;
                    first_[next] = tour_.size();
                    tour_.push_back(next);
                    frames.emplace_back(next, 0);
                }
            }
        }
        if (reached != n) throw std::invalid_argument("tree must be connected");
        std::vector<long long> tour_depth;
        tour_depth.reserve(tour_.size());
        for (int vertex : tour_) tour_depth.push_back(depth[vertex]);
        rmq_.emplace(std::move(tour_depth));
    }

    int lca(int a, int b) const {
        auto [left, right] = std::minmax(first_.at(a), first_.at(b));
        return tour_[rmq_->minimum_index(left, right + 1)];
    }

private:
    std::vector<std::size_t> first_;
    std::vector<int> tour_;
    std::optional<PlusMinusOneRmq> rmq_;
};

class LinearRangeMinimum {
public:
    explicit LinearRangeMinimum(const std::vector<long long>& values) {
        if (values.empty() || values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
            throw std::invalid_argument("invalid RMQ size");
        }
        const int n = static_cast<int>(values.size());
        std::vector<int> parent(n, -1), spine;
        for (int vertex = 0; vertex < n; ++vertex) {
            int displaced = -1;
            while (!spine.empty() && values[vertex] < values[spine.back()]) {
                displaced = spine.back();
                spine.pop_back();
            }
            if (!spine.empty()) parent[vertex] = spine.back();
            if (displaced != -1) parent[displaced] = vertex;
            spine.push_back(vertex);
        }
        std::vector<std::pair<int, int>> edges;
        edges.reserve(n - 1);
        for (int vertex = 0; vertex < n; ++vertex) {
            if (parent[vertex] != -1) edges.emplace_back(parent[vertex], vertex);
        }
        size_ = n;
        lca_.emplace(n, edges, spine.front());
    }

    int minimum_index(int left, int right) const {
        if (left < 0 || left >= right || right > size_) throw std::out_of_range("invalid RMQ interval");
        return lca_->lca(left, right - 1);
    }

private:
    int size_ = 0;
    std::optional<FarachColtonBenderLca> lca_;
};

}  // namespace cp

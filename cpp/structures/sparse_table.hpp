#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// Immutable range minima. Each level represents all windows of length 2^level.
class SparseMinTable {
public:
    explicit SparseMinTable(const std::vector<std::int64_t>& values)
        : size_(values.size()) {
        if (values.empty()) return;
        levels_.push_back(values);
        for (std::size_t width = 2; width <= size_;) {
            const auto& previous = levels_.back();
            std::vector<std::int64_t> next(size_ - width + 1);
            for (std::size_t i = 0; i < next.size(); ++i) {
                next[i] = std::min(previous[i], previous[i + width / 2]);
            }
            levels_.push_back(std::move(next));
            if (width > size_ / 2) break;
            width *= 2;
        }
    }

    std::int64_t minimum(std::size_t left, std::size_t right) const {
        if (left >= right || right > size_) throw std::out_of_range("invalid range");
        const auto level = std::bit_width(right - left) - 1;
        const auto width = std::size_t{1} << level;
        return std::min(levels_[level][left], levels_[level][right - width]);
    }

private:
    std::size_t size_;
    std::vector<std::vector<std::int64_t>> levels_;
};

}  // namespace cp

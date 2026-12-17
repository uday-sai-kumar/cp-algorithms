#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace cp {

struct ZeroRectangle {
    std::size_t area, top, left, bottom, right;
};

inline ZeroRectangle largest_zero_rectangle(const std::vector<std::vector<int>>& grid) {
    if (grid.empty()) return {};
    const auto width = grid.front().size();
    std::vector<std::size_t> heights(width), stack;
    ZeroRectangle best{};
    for (std::size_t row = 0; row < grid.size(); ++row) {
        if (grid[row].size() != width) throw std::invalid_argument("expected rectangular grid");
        for (std::size_t col = 0; col < width; ++col) {
            const auto cell = grid[row][col];
            if (cell != 0 && cell != 1) throw std::invalid_argument("expected binary cells");
            heights[col] = cell == 0 ? heights[col] + 1 : 0;
        }

        stack.clear();
        for (std::size_t right = 0; right <= width; ++right) {
            const auto height = right == width ? 0 : heights[right];
            while (!stack.empty() && heights[stack.back()] > height) {
                const auto popped_height = heights[stack.back()];
                stack.pop_back();
                const auto left = stack.empty() ? 0 : stack.back() + 1;
                const auto area = (right - left) * popped_height;
                if (area > best.area) best = {area, row + 1 - popped_height, left, row + 1, right};
            }
            if (right < width) stack.push_back(right);
        }
    }
    return best;
}

}  // namespace cp

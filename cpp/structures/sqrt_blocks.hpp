#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {

class SqrtSum {
public:
    explicit SqrtSum(const std::vector<std::int64_t>& values)
        : values_(values),
          width_(1 + static_cast<std::size_t>(
              std::sqrt(static_cast<long double>(values.size())))),
          sums_(values.size() / width_ + (values.size() % width_ != 0)) {
        for (std::size_t i = 0; i < values_.size(); ++i) {
            sums_[i / width_] += values_[i];
        }
    }

    void set(std::size_t index, std::int64_t value) {
        const auto previous = values_.at(index);
        sums_[index / width_] += value - previous;
        values_[index] = value;
    }

    std::int64_t range_sum(std::size_t left, std::size_t right) const {
        if (left > right || right > values_.size()) throw std::out_of_range("invalid range");
        std::int64_t result = 0;
        while (left < right && left % width_) result += values_[left++];
        while (right - left >= width_) {
            result += sums_[left / width_];
            left += width_;
        }
        while (left < right) result += values_[left++];
        return result;
    }

private:
    std::vector<std::int64_t> values_;
    std::size_t width_;
    std::vector<std::int64_t> sums_;
};

}  // namespace cp

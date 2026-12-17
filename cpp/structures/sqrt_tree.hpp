#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

template<class Value, class Combine>
class SqrtTree {
    struct Between {
        std::size_t blocks;
        std::vector<Value> folds;
    };

    struct Level {
        std::size_t span, block;
        std::vector<Value> prefixes, suffixes;
        std::vector<Between> between;
    };

public:
    SqrtTree(const std::vector<Value>& values, Combine combine)
        : values_(values), combine_(std::move(combine)) {
        if (values.size() <= 1) return;
        auto exponent = std::bit_width(values.size() - 1);
        if (exponent >= std::numeric_limits<std::size_t>::digits) {
            throw std::length_error("array too large for power-of-two blocks");
        }
        by_bit_.resize(exponent);
        while (exponent > 0) {
            const auto child_bits = exponent / 2;
            for (auto bit = child_bits; bit < exponent; ++bit) by_bit_[bit] = levels_.size();
            build_level(std::size_t{1} << exponent, std::size_t{1} << child_bits);
            exponent = child_bits;
        }
    }

    // Preserve operand order so associative noncommutative folds are supported.
    Value query(std::size_t left, std::size_t right) const {
        if (left >= right || right > values_.size()) throw std::out_of_range("invalid range");
        --right;
        if (left == right) return values_[left];

        // This layer puts the endpoints in different blocks of the same segment.
        const auto bit = std::bit_width(left ^ right) - 1;
        const auto& level = levels_[by_bit_[bit]];
        const auto& between = level.between[left / level.span];
        const auto first = left % level.span / level.block;
        const auto last = right % level.span / level.block;
        auto result = level.suffixes[left];
        if (first + 1 < last) {
            result = combine_(result, between.folds[(first + 1) * between.blocks + last - 1]);
        }
        return combine_(result, level.prefixes[right]);
    }

private:
    void build_level(std::size_t span, std::size_t block) {
        Level level{span, block, values_, values_, {}};
        for (std::size_t start = 0; start < values_.size();) {
            const auto length = std::min(span, values_.size() - start);
            const auto stop = start + length;
            const auto blocks = 1 + (length - 1) / block;
            std::vector<Value> totals;
            totals.reserve(blocks);

            for (std::size_t begin = start; begin < stop;) {
                const auto end = begin + std::min(block, stop - begin);
                for (auto i = begin + 1; i < end; ++i) {
                    level.prefixes[i] = combine_(level.prefixes[i - 1], values_[i]);
                }
                for (auto i = end - 1; i > begin; --i) {
                    level.suffixes[i - 1] = combine_(values_[i - 1], level.suffixes[i]);
                }
                totals.push_back(level.prefixes[end - 1]);
                begin = end;
            }

            Between between{blocks, {}};
            if (blocks > between.folds.max_size() / blocks) {
                throw std::length_error("between-block table too large");
            }
            between.folds.assign(blocks * blocks, totals.front());
            for (std::size_t first = 0; first < blocks; ++first) {
                auto result = totals[first];
                for (auto last = first; last < blocks; ++last) {
                    if (last > first) result = combine_(result, totals[last]);
                    between.folds[first * blocks + last] = result;
                }
            }
            level.between.push_back(std::move(between));
            start = stop;
        }
        levels_.push_back(std::move(level));
    }

    std::vector<Value> values_;
    Combine combine_;
    std::vector<std::size_t> by_bit_;
    std::vector<Level> levels_;
};

}  // namespace cp

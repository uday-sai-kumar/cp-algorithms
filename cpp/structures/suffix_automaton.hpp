#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

class SuffixAutomaton {
    static constexpr auto absent_ = std::numeric_limits<std::size_t>::max();

    struct State {
        State() { next.fill(absent_); }
        std::array<std::size_t, 26> next;
        std::size_t length = 0, link = absent_;
    };

public:
    explicit SuffixAutomaton(std::string_view text) {
        for (char c : text) add(letter(c));
    }

    bool contains(std::string_view word) const {
        std::size_t state = 0;
        for (char c : word) {
            state = states_[state].next[letter(c)];
            if (state == absent_) return false;
        }
        return true;
    }

    std::uint64_t distinct_substring_count() const {
        std::uint64_t count = 0;
        for (std::size_t i = 1; i < states_.size(); ++i) {
            const auto added = states_[i].length - states_[states_[i].link].length;
            if (added > std::numeric_limits<std::uint64_t>::max() - count) {
                throw std::overflow_error("substring count exceeds uint64");
            }
            count += added;
        }
        return count;
    }

private:
    static std::size_t letter(char value) {
        if (value < 'a' || value > 'z') throw std::invalid_argument("expected a-z");
        return static_cast<std::size_t>(value - 'a');
    }

    void add(std::size_t symbol) {
        const auto current = states_.size();
        states_.emplace_back();
        states_[current].length = states_[last_].length + 1;
        auto predecessor = last_;
        while (predecessor != absent_ && states_[predecessor].next[symbol] == absent_) {
            states_[predecessor].next[symbol] = current;
            predecessor = states_[predecessor].link;
        }
        if (predecessor == absent_) {
            states_[current].link = 0;
        } else {
            const auto target = states_[predecessor].next[symbol];
            if (states_[predecessor].length + 1 == states_[target].length) {
                states_[current].link = target;
            } else {
                const auto clone = states_.size();
                auto shortened = states_[target];
                shortened.length = states_[predecessor].length + 1;
                states_.push_back(std::move(shortened));
                while (predecessor != absent_ && states_[predecessor].next[symbol] == target) {
                    states_[predecessor].next[symbol] = clone;
                    predecessor = states_[predecessor].link;
                }
                states_[current].link = states_[target].link = clone;
            }
        }
        last_ = current;
    }

    std::vector<State> states_{1};
    std::size_t last_ = 0;
};

}  // namespace cp

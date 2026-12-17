#pragma once

#include <array>
#include <cstddef>
#include <queue>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

class AhoCorasick {
    struct Node {
        std::array<std::size_t, 26> next{};
        std::size_t failure = 0, output_link = 0;
        std::vector<std::size_t> terminal;
    };

public:
    explicit AhoCorasick(const std::vector<std::string>& patterns) {
        for (const auto& pattern : patterns) {
            if (pattern.empty()) throw std::invalid_argument("empty pattern");
            const auto id = lengths_.size();
            lengths_.push_back(pattern.size());
            std::size_t state = 0;
            for (char char_value : pattern) {
                const auto index = letter(char_value);
                if (nodes_[state].next[index] == 0) {
                    const auto child = nodes_.size();
                    nodes_.emplace_back();
                    nodes_[state].next[index] = child;
                }
                state = nodes_[state].next[index];
            }
            nodes_[state].terminal.push_back(id);
        }
        build();
    }

    // Matches are (start, input pattern index), in order of ending position.
    std::vector<std::pair<std::size_t, std::size_t>> matches(std::string_view text) const {
        std::vector<std::pair<std::size_t, std::size_t>> result;
        std::size_t state = 0;
        for (std::size_t i = 0; i < text.size(); ++i) {
            state = nodes_[state].next[letter(text[i])];
            for (auto output = state; output > 0; output = nodes_[output].output_link) {
                for (auto id : nodes_[output].terminal) {
                    result.emplace_back(i + 1 - lengths_[id], id);
                }
            }
        }
        return result;
    }

private:
    static std::size_t letter(char value) {
        if (value < 'a' || value > 'z') throw std::invalid_argument("expected a-z");
        return static_cast<std::size_t>(value - 'a');
    }

    void build() {
        std::queue<std::size_t> pending;
        for (auto child : nodes_[0].next) {
            if (child != 0) pending.push(child);
        }
        while (!pending.empty()) {
            const auto state = pending.front();
            pending.pop();
            const auto suffix = nodes_[state].failure;
            for (std::size_t c = 0; c < 26; ++c) {
                const auto child = nodes_[state].next[c];
                const auto fallback = nodes_[suffix].next[c];
                if (child == 0) {
                    nodes_[state].next[c] = fallback;
                    continue;
                }
                nodes_[child].failure = fallback;
                nodes_[child].output_link = nodes_[fallback].terminal.empty()
                                           ? nodes_[fallback].output_link : fallback;
                pending.push(child);
            }
        }
    }

    std::vector<Node> nodes_{1};
    std::vector<std::size_t> lengths_;
};

}  // namespace cp

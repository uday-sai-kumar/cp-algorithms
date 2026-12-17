#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <string_view>
#include <vector>

namespace cp {

// Ukkonen's online construction, finalized by a symbol outside the byte alphabet.
class UkkonenSuffixTree {
    static constexpr auto open_end_ = std::numeric_limits<std::size_t>::max();
    using Symbol = std::uint16_t;

    struct Node {
        std::size_t start = 0, end = 0;
        std::size_t link = 0, suffix = open_end_;
        std::map<Symbol, std::size_t> next;
    };

public:
    explicit UkkonenSuffixTree(std::string_view bytes) {
        for (auto c : bytes) data_.push_back(symbol(c));
        data_.push_back(0);
        for (std::size_t pos = 0; pos < data_.size(); ++pos) extend(pos);
    }

    bool contains(std::string_view bytes) const {
        std::size_t node = 0, i = 0;
        while (i < bytes.size()) {
            const auto it = nodes_[node].next.find(symbol(bytes[i]));
            if (it == nodes_[node].next.end()) return false;
            node = it->second;
            const auto end = std::min(nodes_[node].end, data_.size());
            for (auto j = nodes_[node].start; j < end && i < bytes.size(); ++j, ++i) {
                if (data_[j] != symbol(bytes[i])) return false;
            }
        }
        return true;
    }

    // docs:begin suffix-order-iterative
    std::vector<std::size_t> suffix_order() const {
        std::vector<std::size_t> starts, stack{0};
        while (!stack.empty()) {
            const auto node = stack.back();
            stack.pop_back();
            const auto start = nodes_[node].suffix;
            if (start < data_.size() - 1) starts.push_back(start);
            const auto& next = nodes_[node].next;
            for (auto it = next.rbegin(); it != next.rend(); ++it) stack.push_back(it->second);
        }
        return starts;
    }
    // docs:end suffix-order-iterative

    // docs:begin suffix-order-recursive
    std::vector<std::size_t> suffix_order_recursive() const {
        std::vector<std::size_t> starts;
        const auto visit = [&](auto&& self, std::size_t node) -> void {
            const auto start = nodes_[node].suffix;
            if (start < data_.size() - 1) starts.push_back(start);
            for (const auto& entry : nodes_[node].next) self(self, entry.second);
        };
        visit(visit, 0);
        return starts;
    }
    // docs:end suffix-order-recursive

private:
    static Symbol symbol(char c) { return static_cast<unsigned char>(c) + 1; }

    std::size_t make_node(std::size_t start, std::size_t end, std::size_t suffix = open_end_) {
        nodes_.push_back(Node{start, end, 0, suffix, {}});
        return nodes_.size() - 1;
    }

    void extend(std::size_t pos) {
        ++remaining_;
        std::size_t pending_link = open_end_;
        while (remaining_ > 0) {
            if (active_length_ == 0) active_edge_ = pos;
            const auto token = data_[active_edge_];
            const auto it = nodes_[active_node_].next.find(token);
            if (it == nodes_[active_node_].next.end()) {
                const auto leaf = make_node(pos, open_end_, pos + 1 - remaining_);
                nodes_[active_node_].next[token] = leaf;
                if (pending_link != open_end_) nodes_[pending_link].link = active_node_;
                pending_link = open_end_;
            } else {
                const auto child = it->second;
                const auto start = nodes_[child].start;
                const auto width = std::min(nodes_[child].end, pos + 1) - start;
                if (active_length_ >= width) {
                    active_edge_ += width;
                    active_length_ -= width;
                    active_node_ = child;
                    continue;
                }
                const auto cut = start + active_length_;
                if (data_[cut] == data_[pos]) {
                    if (pending_link != open_end_) nodes_[pending_link].link = active_node_;
                    ++active_length_;
                    break;
                }

                const auto inner = make_node(start, cut);
                const auto leaf = make_node(pos, open_end_, pos + 1 - remaining_);
                nodes_[active_node_].next[token] = inner;
                nodes_[inner].next[data_[pos]] = leaf;
                nodes_[child].start = cut;
                nodes_[inner].next[data_[cut]] = child;
                if (pending_link != open_end_) nodes_[pending_link].link = inner;
                pending_link = inner;
            }
            --remaining_;
            if (active_node_ == 0 && active_length_ > 0) {
                --active_length_;
                active_edge_ = pos + 1 - remaining_;
            } else if (active_node_ != 0) {
                active_node_ = nodes_[active_node_].link;
            }
        }
    }

    std::vector<Symbol> data_;
    std::vector<Node> nodes_{1};
    std::size_t active_node_ = 0, active_edge_ = 0, active_length_ = 0, remaining_ = 0;
};

}  // namespace cp

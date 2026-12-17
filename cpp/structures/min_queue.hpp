#pragma once

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class MinStack {
public:
    bool empty() const { return entries_.empty(); }

    void push(std::int64_t value) {
        entries_.emplace_back(value, empty() ? value : std::min(value, minimum()));
    }

    std::int64_t pop() {
        const auto value = top();
        entries_.pop_back();
        return value;
    }

    std::int64_t top() const {
        if (empty()) throw std::out_of_range("empty stack");
        return entries_.back().first;
    }

    std::int64_t minimum() const {
        if (empty()) throw std::out_of_range("empty stack");
        return entries_.back().second;
    }

private:
    friend class MinQueue;
    std::vector<std::pair<std::int64_t, std::int64_t>> entries_;
};

class MinQueue {
public:
    bool empty() const { return incoming_.empty() && outgoing_.empty(); }

    void push(std::int64_t value) { incoming_.push(value); }

    std::int64_t front() {
        refill();
        return outgoing_.top();
    }

    std::int64_t pop() {
        refill();
        return outgoing_.pop();
    }

    std::int64_t minimum() const {
        if (incoming_.empty()) return outgoing_.minimum();
        if (outgoing_.empty()) return incoming_.minimum();
        return std::min(incoming_.minimum(), outgoing_.minimum());
    }

private:
    void refill() {
        if (!outgoing_.empty()) return;
        outgoing_.entries_.reserve(incoming_.entries_.size());
        while (!incoming_.empty()) {
            outgoing_.push(incoming_.top());
            incoming_.pop();
        }
    }

    MinStack incoming_, outgoing_;
};

}  // namespace cp

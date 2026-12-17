#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace cp {

// Returns (noncyclic prefix length, cycle length).
template<class State, class Step>
std::pair<std::size_t, std::size_t> floyd_cycle(State start, Step step) {
    auto slow = step(start);
    auto fast = step(step(start));
    while (slow != fast) {
        slow = step(slow);
        fast = step(step(fast));
    }
    std::size_t prefix = 0;
    slow = start;
    while (slow != fast) {
        slow = step(slow);
        fast = step(fast);
        ++prefix;
    }
    std::size_t length = 1;
    for (fast = step(slow); fast != slow; fast = step(fast)) ++length;
    return {prefix, length};
}

namespace cycle_detail {

inline std::size_t rotate_survivor(std::size_t survivor, std::size_t step, std::size_t size) {
    const auto shift = step % size;
    return survivor >= size - shift ? survivor - (size - shift) : survivor + shift;
}

}  // namespace cycle_detail

// docs:begin josephus-iterative
inline std::size_t josephus_survivor(std::size_t count, std::size_t step) {
    if (count == 0 || step == 0) throw std::invalid_argument("count and step must be positive");
    std::size_t survivor = 0;
    for (std::size_t size = 1; size < count;) {
        ++size;
        // Wrap the sum without evaluating an addition above the size bound.
        survivor = cycle_detail::rotate_survivor(survivor, step, size);
    }
    return survivor;
}
// docs:end josephus-iterative

// docs:begin josephus-recursive
inline std::size_t josephus_survivor_recursive(std::size_t count, std::size_t step) {
    if (count == 0 || step == 0) throw std::invalid_argument("count and step must be positive");
    if (count == 1) return 0;
    const auto previous = josephus_survivor_recursive(count - 1, step);
    return cycle_detail::rotate_survivor(previous, step, count);
}
// docs:end josephus-recursive

}  // namespace cp

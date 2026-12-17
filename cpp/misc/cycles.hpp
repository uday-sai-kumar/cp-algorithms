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

inline std::size_t josephus_survivor(std::size_t count, std::size_t step) {
    if (count == 0 || step == 0) throw std::invalid_argument("count and step must be positive");
    std::size_t survivor = 0;
    for (std::size_t size = 1; size < count;) {
        ++size;
        // Wrap the sum without evaluating an addition above the size bound.
        const auto shift = step % size;
        survivor = survivor >= size - shift ? survivor - (size - shift) : survivor + shift;
    }
    return survivor;
}

}  // namespace cp

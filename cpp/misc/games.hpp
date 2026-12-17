#pragma once

#include <algorithm>
#include <cstddef>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
namespace game_detail {

inline auto predecessors(const std::vector<std::vector<std::size_t>>& moves) {
    std::vector<std::vector<std::size_t>> incoming(moves.size());
    std::vector<std::size_t> remaining(moves.size());
    for (std::size_t vertex = 0; vertex < moves.size(); ++vertex) {
        remaining[vertex] = moves[vertex].size();
        for (auto target : moves[vertex]) {
            if (target >= moves.size()) throw std::out_of_range("invalid destination");
            incoming[target].push_back(vertex);
        }
    }
    return std::pair(std::move(incoming), std::move(remaining));
}

inline std::size_t mex(const std::vector<bool>& present) {
    return static_cast<std::size_t>(
        std::find(present.begin(), present.end(), false) - present.begin());
}

}  // namespace game_detail

// docs:begin grundy-iterative
inline std::vector<std::size_t> grundy_numbers(
    const std::vector<std::vector<std::size_t>>& moves) {
    auto [incoming, remaining] = game_detail::predecessors(moves);
    std::queue<std::size_t> ready;
    for (std::size_t i = 0; i < moves.size(); ++i) {
        if (remaining[i] == 0) ready.push(i);
    }
    std::vector<std::size_t> values(moves.size());
    std::size_t computed = 0;
    while (!ready.empty()) {
        const auto vertex = ready.front();
        ready.pop();
        ++computed;
        std::vector<bool> present(moves[vertex].size() + 1, false);
        for (auto target : moves[vertex]) {
            if (values[target] < present.size()) present[values[target]] = true;
        }
        values[vertex] = game_detail::mex(present);
        for (auto source : incoming[vertex]) {
            if (--remaining[source] == 0) ready.push(source);
        }
    }
    if (computed != moves.size()) throw std::invalid_argument("Grundy values require a DAG");
    return values;
}
// docs:end grundy-iterative

// docs:begin grundy-recursive
inline std::vector<std::size_t> grundy_numbers_recursive(
    const std::vector<std::vector<std::size_t>>& moves) {
    enum class Visit { unseen, active, done };
    std::vector<Visit> state(moves.size(), Visit::unseen);
    std::vector<std::size_t> values(moves.size());

    const auto visit = [&](const auto& self, std::size_t vertex) -> std::size_t {
        if (vertex >= moves.size()) throw std::out_of_range("invalid destination");
        if (state[vertex] == Visit::active) throw std::invalid_argument("Grundy values require a DAG");
        if (state[vertex] == Visit::done) return values[vertex];
        state[vertex] = Visit::active;
        std::vector<bool> present(moves[vertex].size() + 1, false);
        for (auto target : moves[vertex]) {
            const auto value = self(self, target);
            if (value < present.size()) present[value] = true;
        }
        state[vertex] = Visit::done;
        return values[vertex] = game_detail::mex(present);
    };
    for (std::size_t vertex = 0; vertex < moves.size(); ++vertex) visit(visit, vertex);
    return values;
}
// docs:end grundy-recursive

enum class GameOutcome { draw, win, lose };

inline std::vector<GameOutcome> game_outcomes(
    const std::vector<std::vector<std::size_t>>& moves) {
    auto [incoming, remaining] = game_detail::predecessors(moves);
    std::vector<GameOutcome> results(moves.size(), GameOutcome::draw);
    std::queue<std::size_t> resolved;
    for (std::size_t vertex = 0; vertex < moves.size(); ++vertex) {
        if (remaining[vertex] == 0) {
            results[vertex] = GameOutcome::lose;
            resolved.push(vertex);
        }
    }
    while (!resolved.empty()) {
        const auto vertex = resolved.front();
        resolved.pop();
        for (auto parent : incoming[vertex]) {
            if (results[parent] != GameOutcome::draw) continue;
            if (results[vertex] == GameOutcome::lose) {
                results[parent] = GameOutcome::win;
            } else if (--remaining[parent] == 0) {
                results[parent] = GameOutcome::lose;
            } else {
                continue;
            }
            resolved.push(parent);
        }
    }
    return results;
}

}  // namespace cp

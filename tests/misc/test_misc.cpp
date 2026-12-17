#include "misc/cycles.hpp"
#include "misc/games.hpp"
#include "misc/puzzle15.hpp"
#include "misc/scheduling.hpp"
#include "misc/sequences.hpp"
#include "misc/stern_brocot.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

void check_sequences_and_cycles() {
    std::mt19937_64 random(91);
    for (std::size_t size = 1; size < 75; ++size) {
        std::vector<std::int64_t> values(size);
        std::vector<std::size_t> successor(size);
        for (auto& value : values) value = static_cast<std::int64_t>(random() % 25) - 12;
        for (auto& next : successor) next = random() % size;
        const auto rank = random() % size;
        auto sorted = values;
        std::sort(sorted.begin(), sorted.end());
        assert(cp::kth_smallest(values, rank) == sorted[rank]);
        assert(cp::quickselect_iterative(values, rank) == sorted[rank]);
        assert(cp::quickselect_recursive(values, rank) == sorted[rank]);
        std::int64_t excluded = 0;
        while (std::find(values.begin(), values.end(), excluded) != values.end()) ++excluded;
        assert(cp::mex(values) == static_cast<std::size_t>(excluded));
        auto largest = values.front();
        for (std::size_t a = 0; a < size; ++a) {
            std::int64_t sum = 0;
            for (std::size_t b = a; b < size; ++b) {
                sum += values[b];
                largest = std::max(largest, sum);
            }
        }
        const auto best = cp::maximum_subarray(values);
        const auto divided = cp::maximum_subarray_recursive(values);
        assert(divided.sum == best.sum && divided.left == best.left && divided.right == best.right);
        assert(best.sum == largest);
        assert(std::accumulate(values.begin() + best.left, values.begin() + best.right,
                               std::int64_t{0}) == best.sum);

        const auto start = random() % size;
        auto vertex = start;
        std::vector<std::size_t> visited(size, size);
        std::size_t steps = 0;
        while (visited[vertex] == size) {
            visited[vertex] = steps++;
            vertex = successor[vertex];
        }
        const auto orbit = cp::floyd_cycle(start, [&](auto v) { return successor[v]; });
        assert(orbit == std::pair(visited[vertex], steps - visited[vertex]));

        std::vector<std::size_t> circle(size);
        std::iota(circle.begin(), circle.end(), std::size_t{0});
        const auto stride = 1 + random() % 10000000;
        std::size_t cursor = 0;
        while (circle.size() > 1) {
            cursor = (cursor + stride - 1) % circle.size();
            circle.erase(circle.begin() + cursor);
        }
        assert(cp::josephus_survivor(size, stride) == circle.front());
        assert(cp::josephus_survivor_recursive(size, stride) == circle.front());
    }
    assert(cp::josephus_survivor(2, std::numeric_limits<std::size_t>::max()) == 1);
    assert(cp::josephus_survivor_recursive(2, std::numeric_limits<std::size_t>::max()) == 1);
}

void check_schedules() {
    std::mt19937 random(93);
    for (int trial = 0; trial < 60; ++trial) {
        const std::size_t count = random() % 7;
        std::vector<std::pair<std::int64_t, std::int64_t>> intervals;
        std::vector<std::pair<std::uint64_t, std::uint64_t>> machines, deadlines;
        std::vector<std::pair<std::uint32_t, std::uint32_t>> weighted;
        for (std::size_t i = 0; i < count; ++i) {
            const auto start = static_cast<std::int64_t>(random() % 13) - 5;
            intervals.emplace_back(start, start + 1 + static_cast<std::int64_t>(random() % 6));
            machines.emplace_back(random() % 10, random() % 10);
            deadlines.emplace_back(random() % 8, 1 + random() % 14);
            weighted.emplace_back(1 + random() % 11, random() % 12);
        }
        const auto compatible = [&](std::vector<std::size_t> order) {
            std::sort(order.begin(), order.end(), [&](auto a, auto b) {
                return intervals[a] < intervals[b];
            });
            for (std::size_t i = 1; i < order.size(); ++i) {
                if (intervals[order[i - 1]].second > intervals[order[i]].first) return false;
            }
            return true;
        };
        const auto feasible = [&](std::vector<std::size_t> order) {
            std::sort(order.begin(), order.end(), [&](auto a, auto b) {
                return deadlines[a].second < deadlines[b].second;
            });
            std::uint64_t elapsed = 0;
            for (auto i : order) {
                elapsed += deadlines[i].first;
                if (elapsed > deadlines[i].second) return false;
            }
            return true;
        };
        std::size_t best_intervals = 0, best_deadlines = 0;
        for (std::size_t mask = 0; mask < (std::size_t{1} << count); ++mask) {
            std::vector<std::size_t> subset;
            for (std::size_t i = 0; i < count; ++i) {
                if (mask & (std::size_t{1} << i)) subset.push_back(i);
            }
            if (compatible(subset)) best_intervals = std::max(best_intervals, subset.size());
            if (feasible(subset)) best_deadlines = std::max(best_deadlines, subset.size());
        }
        const auto selected_intervals = cp::select_intervals(intervals);
        const auto selected_jobs = cp::select_deadline_jobs(deadlines);
        assert(compatible(selected_intervals) && selected_intervals.size() == best_intervals);
        assert(feasible(selected_jobs) && selected_jobs.size() == best_deadlines);

        const auto makespan = [&](const auto& order) {
            std::uint64_t first = 0, second = 0;
            for (auto i : order) {
                first += machines[i].first;
                second = std::max(first, second) + machines[i].second;
            }
            return second;
        };
        const auto waiting = [&](const auto& order) {
            std::uint64_t penalty = 0, elapsed = 0;
            for (auto i : order) {
                penalty += elapsed * weighted[i].second;
                elapsed += weighted[i].first;
            }
            return penalty;
        };
        std::vector<std::size_t> order(count);
        std::iota(order.begin(), order.end(), std::size_t{0});
        auto best_makespan = makespan(order), best_waiting = waiting(order);
        while (std::next_permutation(order.begin(), order.end())) {
            best_makespan = std::min(best_makespan, makespan(order));
            best_waiting = std::min(best_waiting, waiting(order));
        }
        assert(makespan(cp::johnson_order(machines)) == best_makespan);
        assert(waiting(cp::weighted_wait_order(weighted)) == best_waiting);
    }

    const auto last_time = std::numeric_limits<std::uint64_t>::max();
    assert((cp::select_deadline_jobs({{last_time, last_time}, {1, last_time}, {2, last_time}})
            == std::vector<std::size_t>{1, 2}));
}

void check_games_and_arithmetic() {
    std::mt19937 random(94);
    using Outcome = cp::GameOutcome;
    for (int trial = 0; trial < 110; ++trial) {
        const std::size_t count = random() % 15;
        std::vector<std::vector<std::size_t>> moves(count);
        for (auto& outgoing : moves) {
            for (std::size_t child = 0; child < count; ++child) {
                if (random() % 7 == 0) outgoing.push_back(child);
            }
        }
        std::vector<Outcome> expected(count, Outcome::draw);
        bool changed = true;
        while (changed) {
            changed = false;
            for (std::size_t i = 0; i < count; ++i) {
                if (expected[i] != Outcome::draw) continue;
                if (std::any_of(moves[i].begin(), moves[i].end(),
                                [&](auto v) { return expected[v] == Outcome::lose; })) {
                    expected[i] = Outcome::win;
                    changed = true;
                } else if (std::all_of(moves[i].begin(), moves[i].end(),
                                       [&](auto v) { return expected[v] == Outcome::win; })) {
                    expected[i] = Outcome::lose;
                    changed = true;
                }
            }
        }
        assert(cp::game_outcomes(moves) == expected);
        std::vector<std::size_t> nimbers(count);
        for (std::size_t i = count; i > 0;) {
            --i;
            std::erase_if(moves[i], [i](auto v) { return v <= i; });
            std::set<std::size_t> reachable;
            for (auto v : moves[i]) reachable.insert(nimbers[v]);
            while (reachable.contains(nimbers[i])) ++nimbers[i];
        }
        assert(cp::grundy_numbers(moves) == nimbers);
        assert(cp::grundy_numbers_recursive(moves) == nimbers);
    }
    bool rejected_cycle = false;
    try {
        cp::grundy_numbers_recursive({{0}});
    } catch (const std::invalid_argument&) {
        rejected_cycle = true;
    }
    assert(rejected_cycle);
    for (std::uint64_t p = 1; p <= 35; ++p) {
        for (std::uint64_t q = 1; q <= 35; ++q) {
            const auto divisor = std::gcd(p, q);
            const auto path = cp::stern_brocot_path(p, q);
            assert(cp::stern_brocot_path_recursive(p, q) == path);
            assert(cp::stern_brocot_decode(path) == std::pair(p / divisor, q / divisor));
            assert(cp::stern_brocot_decode_recursive(path) == std::pair(p / divisor, q / divisor));
        }
    }
    for (std::uint32_t order = 1; order <= 20; ++order) {
        std::vector<cp::NonnegativeFraction> expected;
        for (std::uint64_t q = 1; q <= order; ++q) {
            for (std::uint64_t p = 0; p <= q; ++p) {
                if (std::gcd(p, q) == 1) expected.emplace_back(p, q);
            }
        }
        std::sort(expected.begin(), expected.end(), [](auto a, auto b) {
            return a.first * b.second < b.first * a.second;
        });
        assert(cp::farey_sequence(order) == expected);
    }
    try {
        cp::stern_brocot_decode({{'R', std::numeric_limits<std::uint64_t>::max()}});
        assert(false);
    } catch (const std::overflow_error&) {
    }
}

void check_puzzle() {
    std::array<int, 16> board;
    std::iota(board.begin(), board.end(), 1);
    board.back() = 0;
    int blank = 15;
    std::mt19937 random(95);
    for (int trial = 0; trial < 160; ++trial) {
        std::vector<int> neighbors;
        if (blank / 4 > 0) neighbors.push_back(blank - 4);
        if (blank / 4 < 3) neighbors.push_back(blank + 4);
        if (blank % 4 > 0) neighbors.push_back(blank - 1);
        if (blank % 4 < 3) neighbors.push_back(blank + 1);
        const auto next = neighbors[random() % neighbors.size()];
        std::swap(board[blank], board[next]);
        blank = next;
        assert(cp::is_15_puzzle_solvable(board));
        auto impossible = board;
        std::iter_swap(std::find(impossible.begin(), impossible.end(), 1),
                       std::find(impossible.begin(), impossible.end(), 2));
        assert(!cp::is_15_puzzle_solvable(impossible));
    }
}

}  // namespace

int main() {
    check_sequences_and_cycles();
    check_schedules();
    check_games_and_arithmetic();
    check_puzzle();
    std::cout << "Miscellaneous algorithms passed.\n";
}

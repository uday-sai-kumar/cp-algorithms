#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {
namespace schedule_detail {

inline std::vector<std::size_t> indices(std::size_t count) {
    std::vector<std::size_t> result(count);
    std::iota(result.begin(), result.end(), std::size_t{0});
    return result;
}

}  // namespace schedule_detail

inline std::vector<std::size_t> select_intervals(
    const std::vector<std::pair<std::int64_t, std::int64_t>>& intervals) {
    auto order = schedule_detail::indices(intervals.size());
    for (auto [begin, end] : intervals) {
        if (begin >= end) throw std::invalid_argument("expected nonempty intervals");
    }
    std::sort(order.begin(), order.end(), [&](auto i, auto j) {
        return std::tie(intervals[i].second, intervals[i].first, i) <
               std::tie(intervals[j].second, intervals[j].first, j);
    });
    std::vector<std::size_t> selected;
    std::optional<std::int64_t> finish;
    for (auto i : order) {
        const auto [begin, end] = intervals[i];
        if (!finish || begin >= *finish) {
            selected.push_back(i);
            finish = end;
        }
    }
    return selected;
}

// Each pair holds the duration on machines 1 and 2 in processing order.
inline std::vector<std::size_t> johnson_order(
    const std::vector<std::pair<std::uint64_t, std::uint64_t>>& jobs) {
    std::vector<std::size_t> first, second;
    for (std::size_t i = 0; i < jobs.size(); ++i) {
        (jobs[i].first <= jobs[i].second ? first : second).push_back(i);
    }
    std::sort(first.begin(), first.end(), [&](auto i, auto j) {
        return std::tie(jobs[i].first, i) < std::tie(jobs[j].first, j);
    });
    std::sort(second.begin(), second.end(), [&](auto i, auto j) {
        const auto a = jobs[i].second, b = jobs[j].second;
        return a == b ? i < j : a > b;
    });
    first.insert(first.end(), second.begin(), second.end());
    return first;
}

// Each pair holds positive duration and nonnegative weight of waiting time.
inline std::vector<std::size_t> weighted_wait_order(
    const std::vector<std::pair<std::uint32_t, std::uint32_t>>& jobs) {
    auto order = schedule_detail::indices(jobs.size());
    for (const auto& job : jobs) {
        if (job.first == 0) throw std::invalid_argument("duration must be positive");
    }
    std::sort(order.begin(), order.end(), [&](auto i, auto j) {
        const auto [di, wi] = jobs[i];
        const auto [dj, wj] = jobs[j];
        const auto a = std::uint64_t{wi} * dj, b = std::uint64_t{wj} * di;
        return a == b ? i < j : a > b;
    });
    return order;
}

// Each pair holds a duration and deadline. All jobs are available at time zero.
inline std::vector<std::size_t> select_deadline_jobs(
    const std::vector<std::pair<std::uint64_t, std::uint64_t>>& jobs) {
    auto order = schedule_detail::indices(jobs.size());
    auto earlier = [&](auto i, auto j) {
        return std::tie(jobs[i].second, i) < std::tie(jobs[j].second, j);
    };
    std::sort(order.begin(), order.end(), earlier);

    std::priority_queue<std::pair<std::uint64_t, std::size_t>> chosen;
    std::uint64_t elapsed = 0;
    for (auto i : order) {
        const auto [duration, deadline] = jobs[i];
        if (duration > deadline) continue;
        if (elapsed > deadline - duration) {
            if (chosen.empty() || chosen.top().first <= duration) continue;
            elapsed -= chosen.top().first;
            chosen.pop();
        }
        chosen.emplace(duration, i);
        elapsed += duration;
    }
    std::vector<std::size_t> selected;
    while (!chosen.empty()) {
        selected.push_back(chosen.top().second);
        chosen.pop();
    }
    std::sort(selected.begin(), selected.end(), earlier);
    return selected;
}

}  // namespace cp

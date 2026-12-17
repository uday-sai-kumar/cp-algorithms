#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>

namespace cp {
template<class State>
struct AnnealingResult {
    State best;
    double energy;
};

// A proposal receives the current state by const reference and the RNG by reference.
template<class State, class Energy, class Proposal>
AnnealingResult<State> simulated_annealing(
    State current, Energy energy, Proposal proposal, std::size_t steps,
    double start_temperature, double stop_temperature, std::uint64_t seed) {
    if (!std::isfinite(start_temperature) || !std::isfinite(stop_temperature) ||
        stop_temperature <= 0 || start_temperature < stop_temperature) {
        throw std::invalid_argument("need positive finite temperatures in cooling order");
    }
    auto score = static_cast<double>(energy(current));
    if (!std::isfinite(score)) throw std::invalid_argument("initial energy must be finite");
    AnnealingResult<State> result{current, score};
    std::mt19937_64 generator(seed);
    std::uniform_real_distribution<double> uniform(0, 1);
    const auto start = std::log(start_temperature);
    const auto stop = std::log(stop_temperature);
    for (std::size_t step = 0; step < steps; ++step) {
        const auto fraction = steps <= 1 ? 0.0 :
            static_cast<double>(step) / static_cast<double>(steps - 1);
        const auto temperature = std::exp(std::lerp(start, stop, fraction));
        auto candidate = proposal(std::as_const(current), generator);
        const auto candidate_score = static_cast<double>(energy(candidate));
        if (!std::isfinite(candidate_score)) continue;
        if (candidate_score <= score ||
            uniform(generator) < std::exp((score - candidate_score) / temperature)) {
            current = std::move(candidate);
            score = candidate_score;
            if (score < result.energy) result = {current, score};
        }
    }
    return result;
}
}  // namespace cp

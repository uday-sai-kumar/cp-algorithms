#pragma once

#include "modular_power.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {
// Entry n counts simple connected undirected graphs on n labeled vertices.
// The empty graph is assigned zero as a connected-object convention.
inline std::vector<std::uint64_t> connected_graph_counts(std::size_t limit,
                                                          std::uint64_t modulus) {
    if (modulus == 0) throw std::invalid_argument("zero modulus");
    if (limit == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("graph count table size overflow");
    }
    std::vector<std::uint64_t> all(limit + 1), connected(limit + 1), choose(limit + 1);
    all[0] = choose[0] = 1 % modulus;
    std::uint64_t edge_options = 1 % modulus;
    for (std::size_t n = 1; n <= limit; ++n) {
        all[n] = mul_mod(all[n - 1], edge_options, modulus);
        edge_options = math_detail::add_reduced(edge_options, edge_options, modulus);
        std::uint64_t disconnected = 0;
        for (std::size_t k = 1; k < n; ++k) {
            const auto component = mul_mod(choose[k - 1], connected[k], modulus);
            const auto term = mul_mod(component, all[n - k], modulus);
            disconnected = math_detail::add_reduced(disconnected, term, modulus);
        }
        connected[n] = math_detail::subtract_reduced(all[n], disconnected, modulus);
        for (auto k = n; k > 0; --k) {
            choose[k] = math_detail::add_reduced(choose[k], choose[k - 1], modulus);
        }
    }
    return connected;
}
}  // namespace cp

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {

// Non-cryptographic substring fingerprints. Equal hashes can collide.
class RollingHash {
public:
    using Fingerprint = std::array<std::uint64_t, 2>;

    explicit RollingHash(std::string_view bytes)
        : prefix_(bytes.size() + 1), powers_(bytes.size() + 1) {
        powers_[0] = {1, 1};
        for (std::size_t i = 0; i < bytes.size(); ++i) {
            const auto symbol = 1 + static_cast<unsigned char>(bytes[i]);
            for (std::size_t j = 0; j < modulus_.size(); ++j) {
                prefix_[i + 1][j] = (prefix_[i][j] * base_ + symbol) % modulus_[j];
                powers_[i + 1][j] = powers_[i][j] * base_ % modulus_[j];
            }
        }
    }

    Fingerprint hash(std::size_t left, std::size_t right) const {
        if (left > right || right >= prefix_.size()) {
            throw std::out_of_range("invalid range");
        }
        Fingerprint result{};
        for (std::size_t j = 0; j < modulus_.size(); ++j) {
            const auto remove = prefix_[left][j] * powers_[right - left][j] % modulus_[j];
            result[j] = (prefix_[right][j] + modulus_[j] - remove) % modulus_[j];
        }
        return result;
    }

private:
    static constexpr Fingerprint modulus_ = {1'000'000'007, 1'000'000'009};
    static constexpr std::uint64_t base_ = 911'382'323;
    std::vector<Fingerprint> prefix_, powers_;
};

// Verify equal fingerprints so that collisions cannot invent matches.
inline std::vector<std::size_t> rabin_karp_matches(std::string_view text,
                                                   std::string_view pattern) {
    std::vector<std::size_t> positions;
    if (pattern.size() > text.size()) return positions;
    if (pattern.empty()) {
        for (std::size_t i = 0; i < text.size(); ++i) positions.push_back(i);
        positions.push_back(text.size());
        return positions;
    }
    const RollingHash text_hash(text), pattern_hash(pattern);
    const auto target = pattern_hash.hash(0, pattern.size());
    for (std::size_t i = 0; i <= text.size() - pattern.size(); ++i) {
        if (text_hash.hash(i, i + pattern.size()) == target
                && text.substr(i, pattern.size()) == pattern) {
            positions.push_back(i);
        }
    }
    return positions;
}

}  // namespace cp

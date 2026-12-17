#include "math/annealing.hpp"
#include "math/factored_power.hpp"
#include "math/bishop_placements.hpp"
#include "math/connected_graph_counts.hpp"
#include "math/counting_patterns.hpp"
#include "math/balanced_ternary.hpp"
#include "math/continued_fractions.hpp"
#include "math/decimal_arithmetic.hpp"
#include "math/diophantine.hpp"
#include "math/factorial_mod_prime.hpp"
#include "math/garner.hpp"
#include "math/montgomery.hpp"
#include "math/power_series.hpp"
#include "math/prime_field_roots.hpp"
#include "math/combinatorial_counts.hpp"
#include "math/congruences.hpp"
#include "math/convolution.hpp"
#include "math/discrete_log.hpp"
#include "math/divisors.hpp"
#include "math/euclid.hpp"
#include "math/fibonacci.hpp"
#include "math/gaussian.hpp"
#include "math/modular_matrices.hpp"
#include "math/modular_power.hpp"
#include "math/numerical.hpp"
#include "math/primality.hpp"
#include "math/search.hpp"
#include "math/sieves.hpp"
#include "math/subsets.hpp"

#include <cassert>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

namespace {
using u64 = std::uint64_t;
using i64 = std::int64_t;

template<class Exception, class Function>
void require_throw(Function checked) {
    bool threw = false;
    try {
        checked();
    } catch (const Exception&) {
        threw = true;
    }
    assert(threw);
}

void test_scalar_math() {
    constexpr auto mod = std::numeric_limits<u64>::max() - 58;
    assert(cp::mul_mod(mod - 1, mod - 1, mod) == 1);
    assert(cp::pow_mod(mod - 1, 745, mod) == mod - 1);
    assert(cp::pow_mod_recursive(mod - 1, 746, mod) == 1);
    assert(cp::pow_mod(0, 0, 1) == 0);
    require_throw<std::invalid_argument>([] { cp::pow_mod(10, 4, 0); });
    std::mt19937 generator(217);
    for (int i = 0; i < 400; ++i) {
        const i64 a = static_cast<i64>(generator() % 2'000'001) - 1'000'000;
        const i64 b = static_cast<i64>(generator() % 2'000'001) - 1'000'000;
        const auto ua = static_cast<u64>(std::abs(a));
        const auto ub = static_cast<u64>(std::abs(b));
        const auto [g, x, y] = cp::extended_gcd(a, b);
        assert(g == std::gcd(a, b));
        assert(a * x + b * y == g);
        const auto recursive = cp::extended_gcd_recursive(a, b);
        assert(recursive.gcd == g && recursive.x == x && recursive.y == y);
        assert(cp::gcd_euclid(ua, ub) == static_cast<u64>(g));
        assert(cp::gcd_recursive(ua, ub) == static_cast<u64>(g));
        assert(cp::lcm_checked(ua, ub) == std::lcm(ua, ub));
    }
    const auto maximum = std::numeric_limits<i64>::max();
    const auto edge = cp::extended_gcd(maximum, maximum - 1);
    assert(edge.gcd == 1 && edge.x == 1 && edge.y == -1);
    const auto signed_edge = cp::extended_gcd_recursive(-maximum, maximum - 1);
    assert(signed_edge.gcd == 1 && signed_edge.x == -1 && signed_edge.y == -1);
    require_throw<std::invalid_argument>([] { cp::extended_gcd(std::numeric_limits<i64>::min(), 0); });
    require_throw<std::overflow_error>([] { cp::lcm_checked(std::numeric_limits<u64>::max(), 2); });

    assert(cp::mod_inverse(mod - 1, mod) == mod - 1);
    assert(!cp::mod_inverse(2, 4));
    assert((cp::linear_congruence(6, 8, 14) == cp::Congruence{6, 7}));
    assert(!cp::linear_congruence(6, 7, 14));
    assert((cp::crt_pair({2, 6}, {5, 9}) == cp::Congruence{14, 18}));
    assert(!cp::crt_pair({2, 6}, {4, 9}));
    require_throw<std::overflow_error>([&] { cp::crt_pair({0, mod}, {0, 2}); });

    u64 a = 0, b = 1;
    for (u64 i = 0; i < 75; ++i) {
        assert(cp::fibonacci_mod(i, mod) == a);
        assert(cp::fibonacci_mod_iterative(i, mod) == a);
        const auto next = a + b;
        a = b;
        b = next;
    }
    assert(cp::fibonacci_mod(1000, 1) == 0);
    const auto large_index = std::numeric_limits<u64>::max();
    assert(cp::fibonacci_mod_iterative(large_index, mod) == cp::fibonacci_mod(large_index, mod));
}

void test_primes_and_counts() {
    constexpr u64 limit = 2000;
    const auto prime = cp::prime_sieve(limit);
    const auto spf = cp::smallest_prime_factors(limit);
    assert(cp::prime_sieve(0) == std::vector<bool>{false});
    assert(!prime[0] && !prime[1] && spf[0] == 0 && spf[1] == 0);
    for (u64 n = 2; n <= limit; ++n) {
        u64 candidate = 2;
        while (candidate <= n / candidate && n % candidate != 0) ++candidate;
        if (candidate > n / candidate) candidate = n;
        assert(spf[n] == candidate);
        assert(prime[n] == (candidate == n));
        assert(cp::is_prime_u64(n) == prime[n]);
        if (n >= 200) continue;
        u64 product = 1, count = 0, sum = 0, phi = 0;
        for (const auto& [p, e] : cp::factor_trial(n)) {
            assert(cp::is_prime_u64(p));
            for (unsigned k = 0; k < e; ++k) product *= p;
        }
        for (u64 d = 1; d <= n; ++d) {
            phi += std::gcd(d, n) == 1;
            if (n % d == 0) {
                ++count;
                sum += d;
            }
        }
        assert(product == n && cp::totient(n) == phi);
        assert(cp::divisor_count(n) == count && cp::divisor_sum(n) == sum);
    }
    assert(cp::is_prime_u64(18446744073709551557ULL));
    assert(!cp::is_prime_u64(341550071728321ULL));
    assert(cp::factor_trial(1).empty() && cp::totient(1) == 1 && cp::divisor_sum(1) == 1);
    require_throw<std::overflow_error>([] { cp::divisor_sum(std::numeric_limits<u64>::max()); });

    cp::PrimeBinomial chooses(67, 101);
    for (u64 n = 0; n <= 67; ++n) {
        for (u64 k = 0; k <= n + 1; ++k) {
            assert(chooses.choose(n, k) == cp::binomial(n, k) % 101);
        }
    }
    assert(cp::binomial(67, 33) == 14226520737620288370ULL);
    assert(cp::catalan(36) == 11959798385860453492ULL);
    assert(cp::catalan(0) == 1 && cp::factorial_prime_power(100, 5) == 24);
    require_throw<std::overflow_error>([] { cp::binomial(68, 34); });
    require_throw<std::overflow_error>([] { cp::catalan(37); });
    require_throw<std::invalid_argument>([] { cp::PrimeBinomial invalid(7, 7); });
    require_throw<std::out_of_range>([&] { chooses.choose(68, 0); });
}

void test_search_and_masks() {
    for (u64 m = 1; m < 30; ++m) {
        for (u64 a = 0; a < m; ++a) {
            if (std::gcd(a, m) != 1) continue;
            for (u64 x = 0; x < m; ++x) {
                auto value = 1 % m;
                std::optional<u64> answer;
                for (u64 e = 0; e < m; ++e) {
                    if (value == x) {
                        answer = e;
                        break;
                    }
                    value = value * a % m;
                }
                assert(cp::discrete_log_coprime(a, x, m) == answer);
            }
        }
    }
    for (u64 mask = 0; mask < 128; ++mask) {
        assert(cp::gray_decode(cp::gray_encode(mask)) == mask);
        std::vector<u64> expected, observed;
        for (u64 i = mask + 1; i > 0; --i) {
            if (((i - 1) & mask) == i - 1) expected.push_back(i - 1);
        }
        cp::for_each_submask(mask, [&](u64 item) { observed.push_back(item); });
        assert(observed == expected);
    }
    std::vector<std::size_t> pair{0, 1};
    std::vector<std::vector<std::size_t>> observed{pair};
    while (cp::next_combination(pair, 4)) observed.push_back(pair);
    assert((observed == std::vector<std::vector<std::size_t>>{
        {0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}}));
    for (std::size_t n = 0; n < 8; ++n) {
        for (std::size_t k = 0; k <= n + 1; ++k) {
            std::vector<std::vector<std::size_t>> iterative, recursive;
            cp::for_each_combination_iterative(n, k, [&](const auto& next) { iterative.push_back(next); });
            cp::for_each_combination_recursive(n, k, [&](const auto& next) { recursive.push_back(next); });
            assert(iterative == recursive && iterative.size() == cp::binomial(n, k));
            assert(std::ranges::is_sorted(iterative));
        }
    }
    constexpr auto lo = std::numeric_limits<i64>::min();
    constexpr auto hi = std::numeric_limits<i64>::max();
    assert(cp::first_true(lo, hi, [](i64 x) { return x >= -23; }) == -23);
    assert(cp::first_true(lo, hi, [](i64) { return false; }) == hi);
    assert(cp::first_true_recursive(lo, hi, [](i64 x) { return x >= -23; }) == -23);
    assert(cp::first_true_recursive(lo, hi, [](i64) { return false; }) == hi);
    assert(cp::first_true_recursive(lo, hi, [](i64) { return true; }) == lo);
    assert(cp::ternary_min_integer(lo, hi, [](i64 x) {
        return std::abs(static_cast<long double>(x) + 5);
    }) == -5);
    assert(cp::ternary_min_integer(-100, 100, [](i64 x) {
        return std::max({-x - 7, i64{0}, x - 2});
    }) == -7);
    const auto minimized = cp::ternary_min_real(-100, 100, [](double x) {
        return (x - 7) * (x - 7);
    });
    assert(std::abs(minimized - 7) < 1e-8);
}

void test_linear_and_numerical() {
    assert((cp::matrix_multiply_mod({{1, 2, 3}}, {{4}, {5}, {6}}, 29) == cp::ModMatrix{{3}}));
    assert((cp::matrix_power_mod({{1, 1}, {1, 0}}, 10, 101) == cp::ModMatrix{{89, 55}, {55, 34}}));
    assert((cp::matrix_power_mod({{8}}, 0, 1) == cp::ModMatrix{{0}}));
    for (u64 e = 0; e < 42; ++e) {
        assert(cp::matrix_power_mod_recursive({{1, 1}, {1, 0}}, e, 101) ==
               cp::matrix_power_mod({{1, 1}, {1, 0}}, e, 101));
    }
    assert((cp::matrix_power_mod_recursive({{8}}, 0, 1) == cp::ModMatrix{{0}}));
    const cp::RealMatrix matrix{{0, 3}, {1, 2}};
    assert(cp::determinant(matrix) == -3 && cp::determinant({}) == 1);
    assert(cp::matrix_rank({{1, 2}, {2, 4}}) == 1);
    const auto unique = cp::solve_linear(matrix, {12, 10});
    assert((unique.status == cp::LinearStatus::unique && unique.values == std::vector{2.0, 4.0}));
    const auto infinite = cp::solve_linear({{1, 2}, {2, 4}}, {2, 4});
    assert((infinite.status == cp::LinearStatus::infinite && infinite.values == std::vector{2.0, 0.0}));
    const auto inconsistent = cp::solve_linear({{1, 2}, {2, 4}}, {2, 5});
    assert(inconsistent.status == cp::LinearStatus::inconsistent && inconsistent.values.empty());
    require_throw<std::invalid_argument>([] { cp::determinant({{1, 2}, {3}}); });

    const auto f = [](double x) { return x * x - 2; };
    const auto diff = [](double x) { return 2 * x; };
    const auto cubed = [](double x) { return x * x * x; };
    const auto root = cp::newton_root(f, diff, 1);
    assert(root && std::abs(*root - std::sqrt(2.0)) < 1e-8 && !cp::newton_root(f, diff, 0));
    assert(std::abs(cp::bisect_root(f, 0, 2) - std::sqrt(2.0)) < 1e-8);
    assert(std::abs(cp::simpson_integral(cubed, 0, 2, 30) - 4) < 1e-8);
    assert(std::abs(cp::simpson_integral(cubed, 2, 0, 30) + 4) < 1e-8);
    require_throw<std::invalid_argument>([&] { cp::simpson_integral(cubed, 0, 2, 3); });
}

void test_convolutions() {
    std::mt19937 generator(93);
    for (int trial = 0; trial < 50; ++trial) {
        std::vector<u64> a(1 + generator() % 50), b(1 + generator() % 50);
        for (auto& v : a) v = generator() % 500;
        for (auto& v : b) v = generator() % 500;
        std::vector<u64> products(a.size() + b.size() - 1);
        for (std::size_t i = 0; i < a.size(); ++i) {
            for (std::size_t j = 0; j < b.size(); ++j) products[i + j] += a[i] * b[j];
        }
        assert(cp::convolution_ntt(a, b) == products);
        const auto real = cp::convolution_fft({a.begin(), a.end()}, {b.begin(), b.end()});
        const auto recursive = cp::convolution_fft_recursive({a.begin(), a.end()}, {b.begin(), b.end()});
        assert(real.size() == products.size() && recursive.size() == products.size());
        for (std::size_t i = 0; i < real.size(); ++i) {
            assert(std::abs(real[i] - static_cast<double>(products[i])) < 1e-6);
            assert(std::abs(recursive[i] - static_cast<double>(products[i])) < 1e-6);
        }
    }
    assert(cp::convolution_fft({}, {4}).empty());
    assert(cp::convolution_fft_recursive({}, {4}).empty());
    assert(cp::convolution_fft_recursive({3}, {-4}) == std::vector<double>{-12});
    assert(cp::convolution_ntt({5}, {4}) == std::vector<u64>{20});
    assert(cp::convolution_ntt({cp::ntt_modulus - 1}, {cp::ntt_modulus - 1}) == std::vector<u64>{1});
}

void test_expanded_algebra() {
    const auto low = std::numeric_limits<i64>::min();
    const auto high = std::numeric_limits<i64>::max();
    for (const auto v : std::vector<i64>{low, high, -202211, 0, -2, -1, 1, 2, 317284}) {
        assert(cp::from_balanced_ternary(cp::to_balanced_ternary(v)) == v);
    }
    assert(cp::to_balanced_ternary(2) == "1T");
    require_throw<std::overflow_error>([] { cp::from_balanced_ternary(std::string(100, '1')); });
    require_throw<std::invalid_argument>([] { cp::from_balanced_ternary("2"); });

    assert((cp::continued_fraction(43, 19) == std::vector<u64>{2, 3, 1, 4}));
    for (u64 n = 0; n < 23; ++n) {
        for (u64 d = 1; d < 23; ++d) {
            const auto g = std::gcd(n, d);
            assert((cp::convergents(cp::continued_fraction(n, d)).back() == std::pair{n/g, d/g}));
        }
    }
    const auto family = cp::solve_diophantine(-18, 12, 60);
    assert(family && !family->all_pairs);
    assert(-18 * family->x + 12 * family->y == 60);
    assert(-18 * family->dx + 12 * family->dy == 0);
    assert(!cp::solve_diophantine(-18, 12, 5));
    assert(!cp::solve_diophantine(0, 0, 1) && cp::solve_diophantine(0, 0, 0)->all_pairs);
    const auto extreme = cp::solve_diophantine(std::numeric_limits<std::int32_t>::min(), 0, -1);
    assert(!extreme);

    for (u64 p : {2, 3, 5, 19, 101}) {
        const cp::PrimeFactorial table(p);
        u64 unit = 1, exponent = 0;
        for (u64 n = 0; n < 190; ++n) {
            auto value = n == 0 ? 1 : n;
            while (value % p == 0) {
                ++exponent;
                value /= p;
            }
            unit = unit * value % p;
            assert(table.unit(n) == unit && table.exponent(n) == exponent);
        }
    }
    constexpr u64 known = 1000000000000000231ULL;
    std::vector<cp::Congruence> equations;
    for (const u64 modulus : {1000000007, 1000000009, 1000000021}) {
        equations.push_back({known % modulus, modulus});
    }
    assert(cp::garner_mod(equations, 1217) == known % 1217);
    assert(cp::garner_mod(equations, equations[0].modulus) == equations[0].residue);
    require_throw<std::invalid_argument>([] { cp::garner_mod({{0, 4}, {0, 6}}, 10); });

    for (u64 p : {2, 3, 5, 17, 29, 53}) {
        const auto g = cp::primitive_root_prime(p);
        auto value = g;
        for (u64 i = 1; i < p - 1; ++i) {
            assert(value != 1);
            value = value * g % p;
        }
        assert(value == 1);
        for (u64 e = 1; e < 8; ++e) {
            std::vector<bool> possible(p);
            for (u64 root = 0; root < p; ++root) possible[cp::pow_mod(root, e, p)] = true;
            for (u64 target = 0; target < p; ++target) {
                const auto root = cp::discrete_root_prime(e, target, p);
                assert(root.has_value() == possible[target]);
                if (root) assert(cp::pow_mod(*root, e, p) == target);
            }
        }
    }

    std::mt19937_64 generator(809);
    for (const auto modulus : {3U, 15U, 998244353U, (1U << 31) - 1}) {
        const cp::Montgomery32 system(modulus);
        for (int i = 0; i < 300; ++i) {
            const auto a = generator(), b = generator();
            const auto encoded_a = system.encode(a);
            assert(system.decode(encoded_a) == a % modulus);
            assert(system.decode(system.multiply(encoded_a, system.encode(b))) ==
                   (a % modulus) * (b % modulus) % modulus);
        }
    }

    assert(cp::power_series_inverse({1, cp::ntt_modulus - 1}, 13) == std::vector<u64>(13, 1));
    for (std::size_t n : {1, 2, 3, 17, 40}) {
        const std::vector<u64> a{2, cp::ntt_modulus - 3, 1, 9, 3};
        const auto inverse = cp::power_series_inverse(a, n);
        auto product = cp::convolution_ntt(a, inverse);
        product.resize(n);
        assert(product.front() == 1);
        for (std::size_t i = 1; i < n; ++i) assert(product[i] == 0);
    }

    assert(cp::decimal_add("0000001", "999999999999999999999") == "1000000000000000000000");
    assert(cp::decimal_multiply("999999999999999999999", "9") == "8999999999999999999991");
    assert((cp::decimal_divide_small("1000000000000000000000000000001", 10) ==
            std::pair<std::string, std::uint32_t>{"100000000000000000000000000000", 1}));
    for (int i = 0; i < 200; ++i) {
        const auto a = generator() % 1'000'000'000;
        const auto b = generator() % 1'000'000'000 + 1;
        const auto printed_a = std::to_string(a);
        const auto printed_b = std::to_string(b);
        assert(cp::decimal_add(printed_a, printed_b) == std::to_string(a + b));
        assert(cp::decimal_multiply(printed_a, printed_b) == std::to_string(a * b));
        assert((cp::decimal_divide_small(printed_a, static_cast<std::uint32_t>(b)) ==
                std::pair{std::to_string(a / b), static_cast<std::uint32_t>(a % b)}));
    }
}

void test_counting_patterns() {
    for (u64 limit = 0; limit < 100; ++limit) {
        const std::vector<u64> divisors{3, 4, 6, 9, 9, 37};
        u64 brute = 0;
        for (u64 value = 1; value <= limit; ++value) {
            brute += std::ranges::any_of(divisors, [value](u64 divisor) {
                return value % divisor == 0;
            });
        }
        assert(cp::count_multiples(limit, divisors) == brute);
        assert(cp::count_multiples_iterative(limit, divisors) == brute);
    }
    const auto top = std::numeric_limits<u64>::max();
    assert(cp::count_multiples(top, {1, 2, 3, 4, top}) == top);
    assert(cp::count_multiples_iterative(top, {1, 2, 3, 4, top}) == top);
    assert(cp::count_multiples_iterative(top, {top - 2, top}) == 2);
    assert(cp::count_multiples_iterative(top, {top / 2, top}) == 3);
    assert(cp::count_multiples_iterative(top, {}) == 0);
    require_throw<std::invalid_argument>([] { cp::count_multiples_iterative(0, {0}); });
    assert(cp::rotational_necklaces(4, 2, 101) == 6);
    assert(cp::rotational_necklaces(6, 3, 101) == 29);
    require_throw<std::invalid_argument>([] { cp::rotational_necklaces(4, 3, 6); });
    assert(cp::weak_compositions(5, 3) == 21);
    assert(cp::weak_compositions(0, 0) == 1 && cp::weak_compositions(1, 0) == 0);
    assert(cp::positive_compositions(5, 3) == 6 && cp::positive_compositions(2, 3) == 0);
    assert(cp::weak_compositions(top, 1) == 1);
    require_throw<std::overflow_error>([&] { cp::weak_compositions(top, 2); });

    assert((cp::connected_graph_counts(7, 1000000007) ==
            std::vector<u64>{0, 1, 1, 4, 38, 728, 26704, 1866256}));
    assert((cp::connected_graph_counts(5, 16) == std::vector<u64>{0, 1, 1, 4, 6, 8}));
    const std::vector<u64> expected{1, 16, 92, 232, 260, 112, 16, 0, 0};
    for (std::size_t k = 0; k < expected.size(); ++k) {
        assert(cp::bishop_placements(4, k, 1013) == expected[k]);
        assert(cp::bishop_placements(4, k, 16) == expected[k] % 16);
    }
    assert(cp::bishop_placements(0, 0, 7) == 1 && cp::bishop_placements(1, 1, 7) == 1);
}

void test_final_math_topics() {
    for (u64 i = 0; i < 1024; ++i) {
        assert(cp::bit_count(i) == static_cast<unsigned>(std::popcount(i)));
        assert(cp::is_power_of_two(i) == std::has_single_bit(i));
        assert(cp::lowest_set_bit(i) == (i == 0 ? 0 : (u64{1} << std::countr_zero(i))));
    }
    std::mt19937_64 generator(9112);
    for (const auto bits : {3U, 4U, 7U, 15U, 31U, 32U, 63U, 64U}) {
        const cp::FactoredPowerOfTwo powers(bits);
        const auto mask = bits == 64 ? std::numeric_limits<u64>::max() : (u64{1} << bits) - 1;
        for (int trial = 0; trial < 320; ++trial) {
            auto base = generator() | 1;
            auto remaining = generator();
            auto expected = generator();
            const auto actual = powers.power(expected, base, remaining);
            while (remaining != 0) {
                if ((remaining & 1) != 0) expected *= base;
                base *= base;
                remaining >>= 1;
            }
            assert(actual == (expected & mask));
        }
        require_throw<std::invalid_argument>([&] { powers.power(1, 2, 3); });
    }
    for (std::size_t size = 0; size < 6; ++size) {
        for (int trial = 0; trial < 100; ++trial) {
            cp::RealMatrix matrix(size, std::vector<double>(size));
            for (auto& row : matrix) {
                for (auto& value : row) value = static_cast<double>(generator() % 8) - 4;
            }
            assert(std::abs(cp::determinant_crout(matrix) - cp::determinant(matrix)) < 1e-7);
        }
    }
    const auto energy = [](int x) { return (x - 7) * (x - 7); };
    const auto proposal = [](int x, auto& rng) { return x + ((rng() & 1) == 0 ? -1 : 1); };
    const auto best = cp::simulated_annealing(-20, energy, proposal, 500, 2.0, 0.01, 703);
    assert(best.best == 7 && best.energy == 0);
    const auto initial = cp::simulated_annealing(-20, energy, proposal, 0, 2.0, 0.01, 703);
    assert(initial.best == -20 && initial.energy == 729);
}
}  // namespace

int main() {
    test_scalar_math();
    test_primes_and_counts();
    test_search_and_masks();
    test_linear_and_numerical();
    test_convolutions();
    test_expanded_algebra();
    test_counting_patterns();
    test_final_math_topics();
    std::cout << "Math C++ reference tests passed\n";
}

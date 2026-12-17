#include "structures/aho_corasick.hpp"
#include "structures/bracket_sequences.hpp"
#include "structures/disjoint_set.hpp"
#include "structures/divide_conquer_dp.hpp"
#include "structures/expression.hpp"
#include "structures/fenwick.hpp"
#include "structures/knuth_dp.hpp"
#include "structures/knapsack.hpp"
#include "structures/lis.hpp"
#include "structures/lyndon.hpp"
#include "structures/manacher.hpp"
#include "structures/min_queue.hpp"
#include "structures/pattern_matching.hpp"
#include "structures/profile_dp.hpp"
#include "structures/randomized_heap.hpp"
#include "structures/rollback_dsu.hpp"
#include "structures/rolling_hash.hpp"
#include "structures/segment_tree.hpp"
#include "structures/sequence_dp.hpp"
#include "structures/sparse_table.hpp"
#include "structures/sqrt_blocks.hpp"
#include "structures/suffix_array.hpp"
#include "structures/suffix_automaton.hpp"
#include "structures/treap.hpp"
#include "structures/zero_matrix.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

void check_sums() {
    std::mt19937 random(7);
    for (std::size_t n = 0; n < 28; ++n) {
        std::vector<std::int64_t> values(n);
        for (auto& value : values) value = static_cast<int>(random() % 19) - 9;
        cp::SparseMinTable sparse(values);
        for (std::size_t a = 0; a < n; ++a) {
            for (std::size_t b = a + 1; b <= n; ++b) {
                assert(sparse.minimum(a, b) ==
                       *std::min_element(values.begin() + a, values.begin() + b));
            }
        }
        cp::Fenwick fenwick(values);
        cp::SegmentSum segment(values);
        cp::LazySegmentSum lazy(values);
        cp::SqrtSum blocks(values);
        for (int trial = 0; trial < 65; ++trial) {
            std::size_t left = random() % (n + 1), right = random() % (n + 1);
            if (left > right) std::swap(left, right);
            const auto sum = std::accumulate(values.begin() + left, values.begin() + right,
                                             std::int64_t{0});
            assert(fenwick.range_sum(left, right) == sum);
            assert(fenwick.prefix_sum_recursive(right) == fenwick.prefix_sum(right));
            assert(segment.range_sum(left, right) == sum);
            assert(lazy.range_sum(left, right) == sum);
            assert(lazy.range_sum_iterative(left, right) == sum);
            assert(blocks.range_sum(left, right) == sum);

            const auto delta = static_cast<std::int64_t>(random() % 11) - 5;
            lazy.add(left, right, delta);
            for (auto i = left; i < right; ++i) {
                values[i] += delta;
                fenwick.add(i, delta);
                segment.set(i, values[i]);
                blocks.set(i, values[i]);
            }
        }
    }
    try {
        cp::Fenwick empty({});
        empty.add(0, 1);
        assert(false);
    } catch (const std::out_of_range&) {
    }
}

void check_sets_and_queue() {
    cp::MinStack stack;
    cp::MinQueue queue;
    for (int value : {3, 1, 1, 4}) {
        stack.push(value);
        queue.push(value);
    }
    assert(stack.pop() == 4 && stack.minimum() == 1);
    assert(queue.pop() == 3);
    queue.push(2);
    assert(queue.minimum() == 1);
    for (int value : {1, 1, 4, 2}) assert(queue.pop() == value);
    assert(queue.empty());

    cp::DisjointSet groups(5);
    assert(groups.unite(0, 2) && groups.unite(2, 4));
    assert(!groups.unite(0, 4));
    assert(groups.component_size(2) == 3 && groups.components() == 3);
    cp::DisjointSet balanced(16);
    for (std::size_t step : {1, 2, 4, 8}) {
        for (std::size_t root = 0; root < 16; root += 2 * step) {
            assert(balanced.unite(root, root + step));
        }
    }
    for (std::size_t vertex = 16; vertex > 0; --vertex) {
        const auto root = balanced.find_recursive(vertex - 1);
        assert(root == balanced.find(vertex - 1));
    }

    cp::TreapSet treap(9);
    std::set<std::int64_t> reference;
    std::mt19937 random(13);
    for (int trial = 0; trial < 600; ++trial) {
        const auto key = static_cast<std::int64_t>(random() % 81) - 40;
        if (random() % 2) assert(treap.insert(key) == reference.insert(key).second);
        else assert(treap.erase(key) == (reference.erase(key) != 0));
        assert(treap.size() == reference.size());
        assert(treap.contains(key) == reference.contains(key));
        std::size_t rank = 0;
        for (auto value : reference) {
            assert(treap.kth(rank) == value);
            assert(treap.kth_recursive(rank) == value);
            ++rank;
        }
    }
}

void check_dp() {
    assert(cp::knapsack({{2, 3}, {4, 5}}, 6) == 8);
    assert(cp::knapsack({{2, 3}, {4, 5}}, 6, true) == 9);
    assert(cp::knapsack({{1, -2}}, 3) == 0);
    assert(cp::edit_distance("kitten", "sitting") == 3);
    assert(cp::edit_distance("", "abc") == 3);
    assert(cp::lcs_length("banana", "cabana") == 4);
    assert(cp::lcs_length("abc", "") == 0);
    assert(cp::domino_tilings(2, 5) == 8);
    assert(cp::domino_tilings(4, 4) == 36);
    assert(cp::domino_tilings(4, 4, 13) == 10);
    assert(cp::domino_tilings(3, 3) == 0);
    assert(cp::domino_tilings(0, 4) == 1);
    constexpr std::uint32_t moduli[] = {1, 13, std::numeric_limits<std::uint32_t>::max()};
    for (std::size_t height = 0; height < 8; ++height) {
        for (std::size_t width = 0; width < 8; ++width) {
            for (auto modulus : moduli) {
                assert(cp::domino_tilings_iterative(height, width, modulus) ==
                       cp::domino_tilings(height, width, modulus));
            }
        }
    }

    std::mt19937 random(23);
    for (int trial = 0; trial < 100; ++trial) {
        std::vector<cp::KnapsackItem> items(random() % 9);
        for (auto& [weight, value] : items) {
            weight = 1 + random() % 7;
            value = static_cast<std::int64_t>(random() % 15) - 5;
        }
        const std::size_t capacity = random() % 17;
        for (bool unbounded : {false, true}) {
            assert(cp::knapsack_recursive(items, capacity, unbounded) ==
                   cp::knapsack(items, capacity, unbounded));
        }
        std::string a(random() % 8, 'a'), b(random() % 8, 'a');
        for (auto& c : a) c += random() % 3;
        for (auto& c : b) c += random() % 3;
        assert(cp::edit_distance_recursive(a, b) == cp::edit_distance(a, b));
        assert(cp::lcs_length_recursive(a, b) == cp::lcs_length(a, b));
    }
    for (int trial = 0; trial < 150; ++trial) {
        const std::size_t size = random() % 24;
        std::vector<std::int64_t> values(size), prefix(size + 1);
        for (std::size_t i = 0; i < size; ++i) {
            values[i] = random() % 8;
            prefix[i + 1] = prefix[i] + values[i];
        }
        for (bool strict : {false, true}) {
            auto ordered = [strict](auto a, auto b) { return strict ? a < b : a <= b; };
            std::vector<std::size_t> lengths(size, 1);
            std::size_t longest = 0;
            for (std::size_t i = 0; i < size; ++i) {
                for (std::size_t j = 0; j < i; ++j) {
                    if (ordered(values[j], values[i])) {
                        lengths[i] = std::max(lengths[i], lengths[j] + 1);
                    }
                }
                longest = std::max(longest, lengths[i]);
            }
            const auto indices = cp::lis_indices(values, strict);
            assert(indices.size() == longest);
            assert(cp::lis_length_iterative(values, strict) == longest);
            assert(cp::lis_length_recursive(values, strict) == longest);
            for (std::size_t i = 1; i < indices.size(); ++i) {
                assert(indices[i - 1] < indices[i]);
                assert(ordered(values[indices[i - 1]], values[indices[i]]));
            }
        }
        const auto cost = [&](std::size_t a, std::size_t b) {
            const auto sum = prefix[b] - prefix[a];
            return sum * sum;
        };
        std::vector<std::int64_t> previous(size + 1), next(size + 1);
        for (std::size_t i = 1; i <= size; ++i) previous[i] = cost(0, i);
        for (std::size_t groups = 1; groups <= size; ++groups) {
            if (groups > 1) {
                for (std::size_t end = groups; end <= size; ++end) {
                    next[end] = std::numeric_limits<std::int64_t>::max();
                    for (std::size_t split = groups - 1; split < end; ++split) {
                        next[end] = std::min(next[end], previous[split] + cost(split, end));
                    }
                }
                previous.swap(next);
            }
            assert(cp::partition_cost(size, groups, cost) == previous[size]);
            assert(cp::partition_cost_iterative(size, groups, cost) == previous[size]);
        }
    }
}

bool palindrome(std::string_view text) {
    return std::equal(text.begin(), text.end(), text.rbegin());
}

void check_strings() {
    std::mt19937 random(17);
    for (int trial = 0; trial < 220; ++trial) {
        std::string text(random() % 27, 'a');
        for (auto& c : text) c = static_cast<char>('a' + random() % 3);
        const std::string_view view(text);
        const auto prefix = cp::prefix_function(text);
        const auto z = cp::z_function(text);
        const auto radii = cp::palindrome_radii(text);
        for (std::size_t i = 0; i < text.size(); ++i) {
            std::size_t border = 0;
            for (std::size_t k = 1; k <= i; ++k) {
                if (view.substr(0, k) == view.substr(i + 1 - k, k)) border = k;
            }
            assert(prefix[i] == border);
            std::size_t matching = 0;
            if (i != 0) {
                while (matching < text.size() - i && text[matching] == text[i + matching]) {
                    ++matching;
                }
            }
            assert(z[i] == matching);

            std::size_t odd = 1, even = 0;
            for (std::size_t k = 1; k <= std::min(i + 1, text.size() - i); ++k) {
                if (palindrome(view.substr(i - k + 1, 2 * k - 1))) odd = k;
            }
            for (std::size_t k = 1; k <= std::min(i, text.size() - i); ++k) {
                if (palindrome(view.substr(i - k, 2 * k))) even = k;
            }
            assert(radii.odd[i] == odd && radii.even[i] == even);
        }
        auto reference = cp::suffix_array(text);
        std::iota(reference.begin(), reference.end(), std::size_t{0});
        std::sort(reference.begin(), reference.end(), [&](auto a, auto b) {
            return view.substr(a) < view.substr(b);
        });
        const auto order = cp::suffix_array(text);
        assert(order == reference);
        const auto lcp = cp::lcp_array(text, order);
        for (std::size_t i = 0; i < lcp.size(); ++i) {
            auto a = view.substr(order[i]), b = view.substr(order[i + 1]);
            std::size_t length = 0;
            while (length < a.size() && length < b.size() && a[length] == b[length]) ++length;
            assert(lcp[i] == length);
        }

        const std::vector<std::string> patterns = {"ab", "b", "abab", "ab", "aca"};
        auto found = cp::AhoCorasick(patterns).matches(text);
        std::sort(found.begin(), found.end());
        std::vector<std::pair<std::size_t, std::size_t>> expected;
        std::vector<std::size_t> kmp_expected;
        for (std::size_t i = 0; i < text.size(); ++i) {
            for (std::size_t j = 0; j < patterns.size(); ++j) {
                if (view.substr(i).starts_with(patterns[j])) {
                    expected.emplace_back(i, j);
                    if (j == 0) kmp_expected.push_back(i);
                }
            }
        }
        assert(found == expected);
        assert(cp::kmp_matches(text, patterns[0]) == kmp_expected);
    }

    assert((cp::kmp_matches("aba", "") == std::vector<std::size_t>{0, 1, 2, 3}));
    assert((cp::kmp_matches("aaaa", "aa") == std::vector<std::size_t>{0, 1, 2}));
    const cp::RollingHash hash(std::string_view("a\0za\0", 5));
    assert(hash.hash(0, 2) == hash.hash(3, 5));
    assert(hash.hash(0, 2) != hash.hash(2, 4));
}


void check_advanced() {
    cp::RollbackDisjointSet groups(6);
    const auto beginning = groups.snapshot();
    assert(groups.unite(0, 1));
    const auto checkpoint = groups.snapshot();
    assert(groups.unite(2, 3) && groups.unite(1, 3) && !groups.unite(0, 2));
    assert(groups.component_size(0) == 4);
    groups.rollback(checkpoint);
    assert(groups.component_size(0) == 2 && groups.component_size(2) == 1);
    assert(groups.unite(0, 4));
    groups.rollback(beginning);
    assert(groups.components() == 6);

    for (std::size_t length = 0; length <= 10; length += 2) {
        std::vector<std::string> words;
        for (std::size_t bits = 0; bits < (std::size_t{1} << length); ++bits) {
            std::string word(length, '(');
            for (std::size_t i = 0; i < length; ++i) {
                if (bits & (std::size_t{1} << (length - 1 - i))) word[i] = ')';
            }
            if (cp::balanced_parentheses(word)) words.push_back(word);
        }
        for (std::size_t i = 0; i + 1 < words.size(); ++i) {
            assert(cp::next_balanced_parentheses(words[i]) == words[i + 1]);
        }
        assert(!cp::next_balanced_parentheses(words.back()));
    }

    std::mt19937 random(17);
    for (int trial = 0; trial < 200; ++trial) {
        std::string text(random() % 20, 'a');
        for (auto& c : text) c = static_cast<char>('a' + random() % 3);
        const std::string_view view(text);
        const auto doubled = text + text;
        const std::string_view rotations(doubled);
        std::size_t best = 0;
        for (std::size_t i = 1; i < text.size(); ++i) {
            if (rotations.substr(i, text.size()) < rotations.substr(best, text.size())) best = i;
        }
        assert(cp::minimum_rotation(text) == best);
        const auto factors = cp::lyndon_factors(text);
        std::string_view prior;
        std::size_t offset = 0;
        for (auto [left, right] : factors) {
            assert(left == offset && left < right);
            const auto factor = view.substr(left, right - left);
            if (left != 0) assert(prior >= factor);
            for (std::size_t i = 1; i < factor.size(); ++i) {
                assert(factor < factor.substr(i));
            }
            prior = factor;
            offset = right;
        }
        assert(offset == text.size());

        std::set<std::string_view> substrings;
        for (std::size_t a = 0; a < text.size(); ++a) {
            for (std::size_t b = a + 1; b <= text.size(); ++b) {
                substrings.insert(view.substr(a, b - a));
            }
        }
        const cp::SuffixAutomaton automaton(text);
        assert(automaton.distinct_substring_count() == substrings.size());
        assert(automaton.contains(""));
        for (auto substring : substrings) assert(automaton.contains(substring));
        std::string pattern(random() % 7, 'a');
        for (auto& c : pattern) c = static_cast<char>('a' + random() % 3);
        assert(automaton.contains(pattern) == view.contains(pattern));
        assert(cp::rabin_karp_matches(text, pattern) == cp::kmp_matches(text, pattern));
    }
}


void check_extra_articles() {
    std::mt19937 random(82);
    std::vector<std::int64_t> values(250);
    for (auto& value : values) value = static_cast<int>(random() % 41) - 20;
    auto expected_order = values;
    std::sort(expected_order.begin(), expected_order.end());
    for (auto meld : {&cp::RandomizedHeap::meld, &cp::RandomizedHeap::meld_iterative}) {
        cp::RandomizedHeap first, second(2);
        for (std::size_t i = 0; i < values.size(); ++i) {
            (i % 2 ? first : second).push(values[i]);
        }
        (first.*meld)(first);
        (first.*meld)(second);
        assert(second.empty());
        (second.*meld)(first);
        assert(first.empty());
        (second.*meld)(first);
        for (auto value : expected_order) assert(second.pop() == value);
        assert(second.empty());
    }

    for (int trial = 0; trial < 110; ++trial) {
        const std::size_t h = random() % 7, w = random() % 7;
        std::vector<std::vector<int>> grid(h, std::vector<int>(w));
        for (auto& row : grid) {
            for (auto& cell : row) cell = random() % 2;
        }
        std::size_t best = 0;
        for (std::size_t top = 0; top < h; ++top) {
            for (std::size_t bottom = top + 1; bottom <= h; ++bottom) {
                for (std::size_t left = 0; left < w; ++left) {
                    for (std::size_t right = left + 1; right <= w; ++right) {
                        bool zero = true;
                        for (auto r = top; r < bottom; ++r) {
                            for (auto c = left; c < right; ++c) zero = zero && grid[r][c] == 0;
                        }
                        if (zero) best = std::max(best, (bottom - top) * (right - left));
                    }
                }
            }
        }
        const auto rectangle = cp::largest_zero_rectangle(grid);
        assert(rectangle.area == best);
        assert(rectangle.area == (rectangle.bottom - rectangle.top)
                                 * (rectangle.right - rectangle.left));

        const std::size_t n = random() % 17;
        std::vector<std::int64_t> prefix(n + 1);
        for (std::size_t j = 1; j <= n; ++j) prefix[j] = prefix[j - 1] + random() % 9;
        const auto cost = [&](auto a, auto b) { return prefix[b] - prefix[a]; };
        std::vector expected(n + 1, std::vector<std::int64_t>(n + 1));
        for (std::size_t length = 2; length <= n; ++length) {
            for (std::size_t a = 0; a <= n - length; ++a) {
                const auto b = a + length;
                auto merge = std::numeric_limits<std::int64_t>::max();
                for (std::size_t k = a + 1; k < b; ++k) {
                    merge = std::min(merge, expected[a][k] + expected[k][b]);
                }
                expected[a][b] = merge + cost(a, b);
            }
        }
        assert(cp::knuth_merge_cost(n, cost) == expected[0][n]);

        const int a = static_cast<int>(random() % 41) - 20;
        const int b = static_cast<int>(random() % 41) - 20;
        const int c = static_cast<int>(random() % 41) - 20;
        const int d = static_cast<int>(random() % 41) - 20;
        const auto expression = "(" + std::to_string(a) + " - " + std::to_string(b)
                                + ") * -(" + std::to_string(c) + " + " + std::to_string(d) + ")";
        assert(cp::evaluate_expression(expression) == -(a - b) * (c + d));
    }

    assert(cp::evaluate_expression("2 + 3 * 4") == 14);
    assert(cp::evaluate_expression("20 / 3 / 2") == 3);
    assert(cp::evaluate_expression("12 / -5 - 2") == -4);
    assert(cp::evaluate_expression("-+-(-1)") == -1);
    assert(cp::evaluate_expression("-9223372036854775807 - 1")
           == std::numeric_limits<std::int64_t>::min());
    for (auto bad : {"", "1 2", "(+)", "(3", "2(3)", "1)", "x+1", "1+"}) {
        try {
            cp::evaluate_expression(bad);
            assert(false);
        } catch (const std::invalid_argument&) {
        }
    }
    for (auto bad : {"9223372036854775808", "9223372036854775807+1",
                     "(-9223372036854775807-1)/-1", "-9223372036854775807*-2"}) {
        try {
            cp::evaluate_expression(bad);
            assert(false);
        } catch (const std::overflow_error&) {
        }
    }
}

}  // namespace

int main() {
    check_sums();
    check_sets_and_queue();
    check_dp();
    check_strings();
    check_advanced();
    check_extra_articles();
    std::cout << "Data structures, dynamic programming, and strings passed.\n";
}

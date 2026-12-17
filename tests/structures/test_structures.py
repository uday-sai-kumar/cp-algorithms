import itertools
from random import Random
import unittest

from structures_algorithms.aho_corasick import AhoCorasick
from structures_algorithms.bracket_sequences import balanced_parentheses, next_balanced_parentheses
from structures_algorithms.disjoint_set import DisjointSet
from structures_algorithms.divide_conquer_dp import partition_cost, partition_cost_iterative
from structures_algorithms.expression import evaluate_expression
from structures_algorithms.fenwick import Fenwick
from structures_algorithms.knuth_dp import knuth_merge_cost
from structures_algorithms.knapsack import knapsack, knapsack_recursive
from structures_algorithms.lis import lis_indices, lis_length_iterative, lis_length_recursive
from structures_algorithms.lyndon import lyndon_factors, minimum_rotation
from structures_algorithms.manacher import palindrome_radii
from structures_algorithms.min_queue import MinQueue, MinStack
from structures_algorithms.pattern_matching import kmp_matches, prefix_function, z_function
from structures_algorithms.profile_dp import domino_tilings, domino_tilings_iterative
from structures_algorithms.randomized_heap import RandomizedHeap
from structures_algorithms.rollback_dsu import RollbackDisjointSet
from structures_algorithms.rolling_hash import RollingHash, rabin_karp_matches
from structures_algorithms.segment_tree import LazySegmentSum, SegmentSum
from structures_algorithms.sequence_dp import (
    edit_distance, edit_distance_recursive, lcs_length, lcs_length_recursive,
)
from structures_algorithms.sparse_table import SparseMinTable
from structures_algorithms.sqrt_blocks import SqrtSum
from structures_algorithms.suffix_array import lcp_array, suffix_array
from structures_algorithms.suffix_automaton import SuffixAutomaton
from structures_algorithms.treap import TreapSet
from structures_algorithms.zero_matrix import largest_zero_rectangle


class StructuresTests(unittest.TestCase):
    def test_running_minima(self):
        stack, queue = MinStack(), MinQueue()
        for number in [3, 1, 1, 4]:
            stack.push(number)
            queue.push(number)
        self.assertEqual(stack.pop(), 4)
        self.assertEqual(stack.minimum(), 1)
        self.assertEqual(queue.pop(), 3)
        queue.push(2)
        self.assertEqual(queue.minimum(), 1)
        self.assertEqual([queue.pop() for _ in range(4)], [1, 1, 4, 2])
        with self.assertRaises(IndexError):
            queue.minimum()

    def test_sums_and_static_minima(self):
        random = Random(7)
        for n in range(22):
            values = [random.randrange(-9, 10) for _ in range(n)]
            sparse = SparseMinTable(values)
            for left in range(n):
                for right in range(left + 1, n + 1):
                    self.assertEqual(sparse.minimum(left, right), min(values[left:right]))
            fenwick = Fenwick(values)
            mutable = [SegmentSum(values), SqrtSum(values)]
            lazy = LazySegmentSum(values)
            for _ in range(75):
                left, right = sorted(random.choices(range(n + 1), k=2))
                expected = sum(values[left:right])
                for tree in [fenwick, lazy, *mutable]:
                    self.assertEqual(tree.range_sum(left, right), expected)
                self.assertEqual(fenwick.prefix_sum_recursive(right), sum(values[:right]))
                self.assertEqual(lazy.range_sum_iterative(left, right), expected)
                delta = random.randrange(-5, 6)
                lazy.add(left, right, delta)
                for i in range(left, right):
                    values[i] += delta
                    fenwick.add(i, delta)
                    for tree in mutable:
                        tree.set(i, values[i])
        with self.assertRaises(IndexError):
            Fenwick([1]).add(-1, 4)
        with self.assertRaises(IndexError):
            LazySegmentSum([]).add(0, 1, 4)
        with self.assertRaises(IndexError):
            LazySegmentSum([0]).range_sum_iterative(1, 0)
        with self.assertRaises(IndexError):
            Fenwick([]).prefix_sum_recursive(-1)

    def test_dsu_and_treap(self):
        groups = DisjointSet(5)
        self.assertTrue(groups.unite(0, 2))
        self.assertTrue(groups.unite(2, 4))
        self.assertFalse(groups.unite(0, 4))
        self.assertEqual(groups.component_size(2), 3)
        self.assertEqual(groups.components(), 3)

        balanced = DisjointSet(16)
        for step in (1, 2, 4, 8):
            for root in range(0, 16, 2 * step):
                balanced.unite(root, root + step)
        for vertex in reversed(range(16)):
            self.assertEqual(balanced.find_recursive(vertex), balanced.find(vertex))
        with self.assertRaises(IndexError):
            balanced.find_recursive(16)

        random = Random(13)
        treap, reference = TreapSet(), set()
        for _ in range(500):
            key = random.randrange(-40, 41)
            if random.randrange(2):
                self.assertEqual(treap.insert(key), key not in reference)
                reference.add(key)
            else:
                self.assertEqual(treap.erase(key), key in reference)
                reference.discard(key)
            self.assertEqual(key in treap, key in reference)
            self.assertEqual([treap.kth(i) for i in range(len(treap))], sorted(reference))
            self.assertEqual([treap.kth_recursive(i) for i in range(len(treap))], sorted(reference))
        with self.assertRaises(IndexError):
            treap.kth(len(reference))
        with self.assertRaises(IndexError):
            treap.kth_recursive(-1)


class DynamicProgrammingTests(unittest.TestCase):
    def test_knapsack_and_comparisons(self):
        items = [(2, 3), (4, 5)]
        self.assertEqual(knapsack(items, 6), 8)
        self.assertEqual(knapsack(items, 6, unbounded=True), 9)
        self.assertEqual(knapsack([(1, -2)], 3), 0)
        with self.assertRaises(ValueError):
            knapsack([(0, 4)], 2)
        self.assertEqual(edit_distance("kitten", "sitting"), 3)
        self.assertEqual(edit_distance("", "abc"), 3)
        self.assertEqual(lcs_length("banana", "cabana"), 4)
        self.assertEqual(lcs_length("abc", ""), 0)

        random = Random(35)
        for _ in range(100):
            items = [(random.randrange(1, 8), random.randrange(-5, 10))
                     for _ in range(random.randrange(9))]
            capacity = random.randrange(17)
            for unbounded in (False, True):
                self.assertEqual(knapsack_recursive(iter(items), capacity, unbounded),
                                 knapsack(items, capacity, unbounded))
            a, b = ("".join(random.choices("abé", k=random.randrange(8))) for _ in range(2))
            self.assertEqual(edit_distance_recursive(a, b), edit_distance(a, b))
            self.assertEqual(lcs_length_recursive(a, b), lcs_length(a, b))
        with self.assertRaises(ValueError):
            knapsack_recursive([(0, 4)], 0)
        with self.assertRaises(ValueError):
            knapsack_recursive([], -1)

    def test_lis_against_quadratic(self):
        random = Random(4)
        for _ in range(175):
            data = random.choices(range(-4, 5), k=random.randrange(25))
            for strict in (True, False):
                def ordered(a, b):
                    return a < b if strict else a <= b

                lengths = []
                for i, value in enumerate(data):
                    lengths.append(1 + max(
                        (lengths[j] for j in range(i) if ordered(data[j], value)),
                        default=0,
                    ))
                indices = lis_indices(data, strict)
                expected = max(lengths, default=0)
                self.assertEqual(len(indices), expected)
                self.assertEqual(lis_length_iterative(data, strict), expected)
                self.assertEqual(lis_length_recursive(data, strict), expected)
                for a, b in zip(indices, indices[1:]):
                    self.assertLess(a, b)
                    self.assertTrue(ordered(data[a], data[b]))

    def test_partition_and_profiles(self):
        self.assertEqual(domino_tilings(2, 5), 8)
        self.assertEqual(domino_tilings(4, 4), 36)
        self.assertEqual(domino_tilings(4, 4, modulus=13), 10)
        self.assertEqual(domino_tilings(3, 3), 0)
        self.assertEqual(domino_tilings(0, 12), 1)
        for height, width in itertools.product(range(8), repeat=2):
            for modulus in (1, 13, (1 << 32) - 1):
                self.assertEqual(domino_tilings_iterative(height, width, modulus),
                                 domino_tilings(height, width, modulus))

        random = Random(23)
        for _ in range(40):
            values = random.choices(range(10), k=random.randrange(1, 9))
            prefix = [0, *itertools.accumulate(values)]

            def cost(left, right):
                return (prefix[right] - prefix[left]) ** 2

            for groups in range(1, len(values) + 1):
                expected = min(
                    sum(cost(left, right) for left, right in zip((0, *splits),
                                                                (*splits, len(values))))
                    for splits in itertools.combinations(range(1, len(values)), groups - 1)
                )
                self.assertEqual(partition_cost(len(values), groups, cost), expected)
                self.assertEqual(partition_cost_iterative(len(values), groups, cost), expected)


class StringTests(unittest.TestCase):
    def test_differential_algorithms(self):
        random = Random(17)
        for _ in range(250):
            text = "".join(random.choices("abc", k=random.randrange(22)))
            patterns = ["".join(random.choices("abc", k=random.randrange(1, 5)))
                        for _ in range(6)]
            self.assertEqual(kmp_matches(text, patterns[0]), [
                i for i in range(len(text)) if text.startswith(patterns[0], i)
            ])
            self.assertEqual(sorted(AhoCorasick(patterns).matches(text)), [
                (i, j) for i in range(len(text))
                for j, pattern in enumerate(patterns) if text.startswith(pattern, i)
            ])
            order = suffix_array(text)
            self.assertEqual(order, sorted(range(len(text)), key=lambda i: text[i:]))
            expected_lcp = []
            for a, b in zip(order, order[1:]):
                expected_lcp.append(next((i for i, (x, y) in enumerate(zip(text[a:], text[b:]))
                                          if x != y), len(text) - max(a, b)))
            self.assertEqual(lcp_array(text, order), expected_lcp)
            prefix, z = prefix_function(text), z_function(text)
            odd, even = palindrome_radii(text)
            for i in range(len(text)):
                self.assertEqual(prefix[i], max(
                    k for k in range(i + 1) if text[:k] == text[i + 1 - k:i + 1]
                ))
                if i > 0:
                    self.assertEqual(z[i], max(k for k in range(len(text) - i + 1)
                                               if text[:k] == text[i:i + k]))
                self.assertEqual(odd[i], max(
                    k for k in range(1, min(i + 1, len(text) - i) + 1)
                    if (part := text[i - k + 1:i + k]) == part[::-1]
                ))
                self.assertEqual(even[i], max(
                    k for k in range(min(i, len(text) - i) + 1)
                    if (part := text[i - k:i + k]) == part[::-1]
                ))

    def test_empty_and_hash(self):
        self.assertEqual(kmp_matches("aba", ""), [0, 1, 2, 3])
        self.assertEqual(kmp_matches("aaaa", "aa"), [0, 1, 2])
        self.assertEqual(suffix_array(""), [])
        self.assertEqual(lcp_array("", []), [])
        self.assertEqual(palindrome_radii(""), ([], []))
        hashing = RollingHash(b"a\x00za\x00")
        self.assertEqual(hashing.hash(0, 2), hashing.hash(3, 5))
        self.assertNotEqual(hashing.hash(0, 2), hashing.hash(2, 4))
        with self.assertRaises(ValueError):
            AhoCorasick([""])
        with self.assertRaises(ValueError):
            lcp_array("ab", [0, 0])


class AdvancedTests(unittest.TestCase):
    def test_rollback_connectivity(self):
        groups = RollbackDisjointSet(6)
        beginning = groups.snapshot()
        self.assertTrue(groups.unite(0, 1))
        checkpoint = groups.snapshot()
        self.assertTrue(groups.unite(2, 3))
        self.assertTrue(groups.unite(1, 3))
        self.assertFalse(groups.unite(0, 2))
        self.assertEqual(groups.component_size(0), 4)
        groups.rollback(checkpoint)
        self.assertEqual(groups.component_size(0), 2)
        self.assertEqual(groups.component_size(2), 1)
        self.assertTrue(groups.unite(4, 0))
        groups.rollback(beginning)
        self.assertEqual(groups.components(), 6)
        with self.assertRaises(IndexError):
            groups.rollback(1)

    def test_lexical_successors(self):
        for count in range(6):
            words = [
                "".join(chars) for chars in itertools.product("()", repeat=2 * count)
                if balanced_parentheses("".join(chars))
            ]
            for word, successor in zip(words, [*words[1:], None]):
                self.assertEqual(next_balanced_parentheses(word), successor)
        self.assertFalse(balanced_parentheses("())"))
        with self.assertRaises(ValueError):
            next_balanced_parentheses("a")

    def test_lyndon_automaton_and_hash_search(self):
        random = Random(17)
        for _ in range(220):
            text = "".join(random.choices("abc", k=random.randrange(20)))
            rotations = [text[i:] + text[:i] for i in range(len(text))]
            self.assertEqual(minimum_rotation(text),
                             min(range(len(text)), key=rotations.__getitem__) if rotations else 0)
            factors = [text[a:b] for a, b in lyndon_factors(text)]
            self.assertEqual("".join(factors), text)
            self.assertEqual(factors, sorted(factors, reverse=True))
            for factor in factors:
                self.assertTrue(all(factor < factor[i:] + factor[:i]
                                    for i in range(1, len(factor))))

            reference = {text[a:b] for a in range(len(text)) for b in range(a + 1, len(text) + 1)}
            automaton = SuffixAutomaton(text)
            self.assertEqual(automaton.distinct_substring_count(), len(reference))
            self.assertTrue(all(automaton.contains(word) for word in reference))
            self.assertTrue(automaton.contains(""))
            pattern = "".join(random.choices("abc", k=random.randrange(7)))
            self.assertEqual(automaton.contains(pattern), pattern in text)
            self.assertEqual(rabin_karp_matches(text.encode(), pattern.encode()),
                             kmp_matches(text, pattern))


class ExtraArticlesTests(unittest.TestCase):
    def test_randomized_heap_meld(self):
        random = Random(82)
        values = random.choices(range(-20, 21), k=250)
        for meld in (RandomizedHeap.meld, RandomizedHeap.meld_iterative):
            left, right = RandomizedHeap(), RandomizedHeap(2)
            for i, value in enumerate(values):
                (left if i % 2 else right).push(value)
            meld(left, left)
            meld(left, right)
            self.assertFalse(right)
            meld(right, left)
            self.assertFalse(left)
            meld(right, left)
            self.assertEqual([right.pop() for _ in values], sorted(values))
            with self.assertRaises(IndexError):
                right.minimum()

    def test_histograms_match_exhaustive_rectangles(self):
        random = Random(83)
        for _ in range(95):
            h, w = random.randrange(7), random.randrange(7)
            grid = [random.choices((0, 1), k=w) for _ in range(h)]
            expected = max(
                ((bottom - top) * (right - left)
                 for top in range(h) for bottom in range(top + 1, h + 1)
                 for left in range(w) for right in range(left + 1, w + 1)
                 if all(grid[i][j] == 0 for i in range(top, bottom)
                        for j in range(left, right))),
                default=0,
            )
            rect = largest_zero_rectangle(grid)
            self.assertEqual(rect.area, expected)
            self.assertEqual(rect.area, (rect.bottom - rect.top) * (rect.right - rect.left))
            self.assertTrue(all(grid[i][j] == 0 for i in range(rect.top, rect.bottom)
                                for j in range(rect.left, rect.right)))

    def test_knuth_matches_cubic_dp(self):
        random = Random(84)
        for _ in range(75):
            size = random.randrange(19)
            prefix = [0, *itertools.accumulate(random.choices(range(9), k=size))]

            def cost(left, right):
                return prefix[right] - prefix[left]

            expected = [[0] * (size + 1) for _ in range(size + 1)]
            for length in range(2, size + 1):
                for left in range(size - length + 1):
                    right = left + length
                    expected[left][right] = cost(left, right) + min(
                        expected[left][k] + expected[k][right]
                        for k in range(left + 1, right)
                    )
            self.assertEqual(knuth_merge_cost(size, cost), expected[0][size])

    def test_expression_against_arithmetic(self):
        cases = {
            "2 + 3 * 4": 14, "12 / -5 - 2": -4, "-+-(-1)": -1,
            "20 / 3 / 2": 3, "-9223372036854775807 - 1": -(1 << 63),
            ("(" * 2000) + "1" + (")" * 2000): 1,
        }
        for text, value in cases.items():
            self.assertEqual(evaluate_expression(text), value)
        for text in ("", "1 2", "(+)", "(3", "2(3)", "1)", "x+1", "1+"):
            with self.assertRaises(ValueError):
                evaluate_expression(text)
        for text in ("9223372036854775808", "9223372036854775807+1",
                     "(-9223372036854775807-1)/-1", "-9223372036854775807*-2"):
            with self.assertRaises(OverflowError):
                evaluate_expression(text)
        with self.assertRaises(ZeroDivisionError):
            evaluate_expression("4/(2-2)")
        random = Random(85)
        for _ in range(200):
            a, b, c, d = [random.randrange(-20, 21) for _ in range(4)]
            self.assertEqual(evaluate_expression(f"({a} - {b}) * -({c} + {d})"),
                             -(a - b) * (c + d))


if __name__ == "__main__":
    unittest.main()

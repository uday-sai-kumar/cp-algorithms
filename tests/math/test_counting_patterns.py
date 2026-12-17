import itertools
import math
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "python"))

from math_algorithms.bishop_placements import bishop_placements
from math_algorithms.connected_graph_counts import connected_graph_counts
from math_algorithms.counting_patterns import (
    count_multiples, count_multiples_iterative,
    positive_compositions,
    rotational_necklaces,
    weak_compositions,
)


class CountingPatterns(unittest.TestCase):
    def test_inclusion_exclusion(self):
        for size in range(6):
            for divisors in itertools.combinations(range(1, 9), size):
                for limit in (0, 12, 47):
                    expected = sum(any(n % d == 0 for d in divisors)
                                   for n in range(1, limit + 1))
                    self.assertEqual(count_multiples(limit, list(divisors)), expected)
                    self.assertEqual(count_multiples_iterative(limit, list(divisors)), expected)

        maximum = (1 << 64) - 1
        for variant in (count_multiples, count_multiples_iterative):
            self.assertEqual(variant(maximum, [1, 2, 2, 3, 4]), maximum)
            self.assertEqual(variant(maximum, [maximum - 2, maximum]), 2)
            self.assertEqual(variant(maximum, [maximum // 2, maximum]), 3)
            self.assertEqual(variant(maximum, []), 0)
            with self.assertRaises(ValueError):
                variant(0, [0])
            with self.assertRaises(ValueError):
                variant(-1, [1])

    def test_burnside_and_compositions(self):
        for beads in range(1, 7):
            for colors in range(4):
                words = itertools.product(range(colors), repeat=beads)
                orbits = {min(word[i:] + word[:i] for i in range(beads)) for word in words}
                for modulus in (1, 10, 997):
                    if math.gcd(beads, modulus) == 1:
                        self.assertEqual(rotational_necklaces(beads, colors, modulus),
                                         len(orbits) % modulus)
        with self.assertRaises(ValueError):
            rotational_necklaces(4, 3, 6)
        for total in range(7):
            for bins in range(5):
                tuples = [values for values in itertools.product(range(total + 1), repeat=bins)
                          if sum(values) == total]
                self.assertEqual(weak_compositions(total, bins), len(tuples))
                self.assertEqual(positive_compositions(total, bins),
                                 sum(all(values) for values in tuples))

    def test_connected_graphs(self):
        expected = [0]
        for n in range(1, 6):
            edges = list(itertools.combinations(range(n), 2))
            count = 0
            for mask in range(1 << len(edges)):
                component = {0}
                while True:
                    previous = len(component)
                    for i, (u, v) in enumerate(edges):
                        if mask & (1 << i):
                            if u in component or v in component:
                                component.update((u, v))
                    if len(component) == previous:
                        break
                count += len(component) == n
            expected.append(count)
        self.assertEqual(connected_graph_counts(5, 1000), expected)
        self.assertEqual(connected_graph_counts(5, 17), [x % 17 for x in expected])

    def test_chessboard(self):
        for board in range(5):
            squares = list(itertools.product(range(board), repeat=2))
            for count in range(board * board + 1):
                expected = 0
                for placement in itertools.combinations(squares, count):
                    rising = {r + c for r, c in placement}
                    falling = {r - c for r, c in placement}
                    expected += len(rising) == len(falling) == count
                self.assertEqual(bishop_placements(board, count, 1009), expected)
                self.assertEqual(bishop_placements(board, count, 16), expected % 16)

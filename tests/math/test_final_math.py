import itertools
import math
from pathlib import Path
import random
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "python"))

from math_algorithms.annealing import simulated_annealing
from math_algorithms.factored_power import FactoredPowerOfTwo
from math_algorithms.gaussian import determinant_crout
from math_algorithms.subsets import bit_count, is_power_of_two, lowest_set_bit


class FinalMath(unittest.TestCase):
    def test_bit_operations(self):
        for value in range(1000):
            positions = [1 << i for i in range(10) if value >> i & 1]
            self.assertEqual(bit_count(value), len(positions))
            self.assertEqual(is_power_of_two(value), len(positions) == 1)
            self.assertEqual(lowest_set_bit(value), positions[0] if positions else 0)
        self.assertEqual(bit_count((1 << 500) - 1), 500)

    def test_factored_power(self):
        rng = random.Random(731)
        for bits in [3, 4, 7, 15, 31, 32, 63, 64]:
            power = FactoredPowerOfTwo(bits)
            modulus = 1 << bits
            cases = [(1, 1, 0), (1, -1, 0), (-1, -1, 3)]
            cases += [(rng.randrange(-1 << 64, 1 << 64),
                       rng.randrange(-1 << 64, 1 << 64) | 1, rng.randrange(1 << 64))
                      for _ in range(250)]
            for scalar, base, exponent in cases:
                self.assertEqual(power.power(scalar, base, exponent),
                                 scalar * pow(base, exponent, modulus) % modulus)
            with self.assertRaises(ValueError):
                power.power(1, 2, 3)

    def test_crout_against_permutations(self):
        rng = random.Random(88)
        for size in range(6):
            permutations = list(itertools.permutations(range(size)))
            for _ in range(40):
                matrix = [[rng.randrange(-3, 4) for _ in range(size)] for _ in range(size)]
                expected = 0
                for order in permutations:
                    inversions = sum(order[i] > order[j] for i in range(size)
                                     for j in range(i + 1, size))
                    expected += (-1)**inversions * math.prod(matrix[i][j]
                                                               for i, j in enumerate(order))
                self.assertAlmostEqual(determinant_crout(matrix), expected)

    def test_annealing(self):
        def energy(x):
            return (x - 7) ** 2

        def proposal(current, rng):
            return current + rng.choice((-1, 1))

        result = simulated_annealing(-20, energy, proposal, 500, 2.0, 0.01, 703)
        self.assertEqual(result, (7, 0))
        self.assertEqual(simulated_annealing(-20, energy, proposal, 0, 2.0, 0.01, 703),
                         (-20, 729))
        self.assertEqual(simulated_annealing(7, energy, lambda x, _: x + 1, 10, 2, 0.1, 1),
                         (7, 0))
        with self.assertRaises(ValueError):
            simulated_annealing(0, energy, proposal, 20, 1, 0, 703)

import itertools
import math
from pathlib import Path
import random
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "python"))

from math_algorithms.combinatorial_counts import PrimeBinomial, binomial, catalan, factorial_prime_power
from math_algorithms.congruences import crt_pair, linear_congruence, mod_inverse
from math_algorithms.convolution import NTT_MODULUS, convolution_fft, convolution_fft_recursive, convolution_ntt
from math_algorithms.discrete_log import discrete_log_coprime
from math_algorithms.divisors import divisor_count, divisor_sum, factor_trial, totient
from math_algorithms.euclid import extended_gcd, extended_gcd_recursive, gcd_euclid, gcd_recursive, lcm_checked
from math_algorithms.fibonacci import fibonacci_mod, fibonacci_mod_recursive
from math_algorithms.gaussian import determinant, matrix_rank, solve_linear
from math_algorithms.modular_matrices import matrix_multiply_mod, matrix_power_mod, matrix_power_mod_recursive
from math_algorithms.modular_power import mul_mod, pow_mod, pow_mod_recursive
from math_algorithms.numerical import bisect_root, newton_root, simpson_integral
from math_algorithms.primality import is_prime_u64
from math_algorithms.search import first_true, first_true_recursive, ternary_min_integer, ternary_min_real
from math_algorithms.sieves import prime_sieve, smallest_prime_factors
from math_algorithms.subsets import combinations_iterative, combinations_recursive, gray_decode, gray_encode, next_combination, submasks


class MathAlgorithms(unittest.TestCase):
    def test_power_and_euclid(self):
        rng = random.Random(318)
        for _ in range(100):
            a, b = [rng.randrange(-(1 << 63), 1 << 63) for _ in range(2)]
            m = rng.randrange(1, 1 << 64)
            e = rng.randrange(1 << 64)
            self.assertEqual(mul_mod(a, b, m), a * b % m)
            self.assertEqual(pow_mod(a, e, m), pow(a, e, m))
            self.assertEqual(pow_mod_recursive(a, e, m), pow(a, e, m))
            g, x, y = extended_gcd(a, b)
            self.assertEqual(g, math.gcd(a, b))
            self.assertEqual(g, gcd_euclid(a, b))
            self.assertEqual(g, gcd_recursive(a, b))
            self.assertEqual(a * x + b * y, g)
            self.assertEqual(extended_gcd_recursive(a, b), (g, x, y))
            self.assertEqual(lcm_checked(a, b), math.lcm(a, b))
        self.assertEqual(pow_mod(0, 0, 1), 0)
        self.assertEqual(extended_gcd(0, 0)[0], 0)
        with self.assertRaises(ValueError):
            pow_mod(2, -1, 7)

    def test_congruences(self):
        for m in range(1, 13):
            for a in range(m):
                inverse = mod_inverse(a, m)
                if math.gcd(a, m) == 1:
                    self.assertEqual(a * inverse % m, 1 % m)
                else:
                    self.assertIsNone(inverse)
                for b in range(m):
                    actual = linear_congruence(a, b, m)
                    expected = [x for x in range(m) if (a * x - b) % m == 0]
                    if actual is None:
                        self.assertFalse(expected)
                    else:
                        residue, period = actual
                        self.assertEqual(list(range(residue, m, period)), expected)
                for n in range(1, 8):
                    for b in range(n):
                        limit = math.lcm(m, n)
                        expected = next(
                            (x for x in range(limit) if x % m == a and x % n == b), None
                        )
                        self.assertEqual(crt_pair((a, m), (b, n)),
                                         None if expected is None else (expected, limit))

    def test_fibonacci_and_primes(self):
        modulus = (1 << 64) - 59
        a, b = 0, 1
        for n in range(500):
            self.assertEqual(fibonacci_mod(n, modulus), a % modulus)
            self.assertEqual(fibonacci_mod_recursive(n, modulus), a % modulus)
            a, b = b, a + b
        self.assertEqual(fibonacci_mod(999, 1), 0)
        self.assertEqual(fibonacci_mod_recursive(999, 1), 0)
        large = (1 << 64) - 1
        self.assertEqual(fibonacci_mod_recursive(large, modulus), fibonacci_mod(large, modulus))

        limit = 2000
        primes = prime_sieve(limit)
        spf = smallest_prime_factors(limit)
        self.assertEqual(prime_sieve(0), [False])
        self.assertEqual(spf[:2], [0, 0])
        for n in range(2, limit + 1):
            trial = next((p for p in range(2, math.isqrt(n) + 1) if n % p == 0), n)
            self.assertEqual(spf[n], trial)
            self.assertEqual(primes[n], trial == n)
            self.assertEqual(is_prime_u64(n), trial == n)
        self.assertTrue(is_prime_u64(18446744073709551557))
        self.assertFalse(is_prime_u64(341550071728321))
        with self.assertRaises(ValueError):
            is_prime_u64(1 << 64)

    def test_divisors_and_discrete_log(self):
        for n in range(1, 200):
            factors = factor_trial(n)
            self.assertTrue(all(is_prime_u64(p) for p, _ in factors))
            self.assertEqual(math.prod(p**e for p, e in factors), n)
            expected = [p for p in range(1, n + 1) if n % p == 0]
            self.assertEqual(divisor_count(n), len(expected))
            self.assertEqual(divisor_sum(n), sum(expected))
            self.assertEqual(totient(n), sum(math.gcd(i, n) == 1 for i in range(1, n + 1)))
        with self.assertRaises(ValueError):
            factor_trial(0)

        for m in range(1, 32):
            for a in range(m):
                if math.gcd(a, m) != 1:
                    continue
                seen = {}
                for e in range(m):
                    seen.setdefault(pow(a, e, m), e)
                for target in range(m):
                    self.assertEqual(discrete_log_coprime(a, target, m), seen.get(target))
        with self.assertRaises(ValueError):
            discrete_log_coprime(2, 3, 4)

    def test_combinatorics_and_subsets(self):
        prime = 101
        table = PrimeBinomial(80, prime)
        for n in range(81):
            for k in range(n + 2):
                self.assertEqual(binomial(n, k), math.comb(n, k))
                self.assertEqual(table.choose(n, k), math.comb(n, k) % prime)
            self.assertEqual(catalan(n), math.comb(2 * n, n) // (n + 1))
        self.assertEqual(factorial_prime_power(100, 5), 24)
        with self.assertRaises(ValueError):
            PrimeBinomial(101, 101)
        with self.assertRaises(IndexError):
            table.choose(81, 1)

        for mask in range(128):
            self.assertEqual(gray_decode(gray_encode(mask)), mask)
            self.assertEqual(list(submasks(mask)),
                             [i for i in range(mask, -1, -1) if i & mask == i])
        for n in range(7):
            for k in range(n + 1):
                selection = list(range(k))
                observed = [tuple(selection)]
                while next_combination(selection, n):
                    observed.append(tuple(selection))
                expected = list(itertools.combinations(range(n), k))
                self.assertEqual(observed, expected)
                self.assertEqual(list(combinations_iterative(n, k)), expected)
                self.assertEqual(list(combinations_recursive(n, k)), expected)
        self.assertEqual(list(combinations_iterative(1, 2)), [])
        self.assertEqual(list(combinations_recursive(1, 2)), [])

    def test_search_and_numerical(self):
        for threshold in range(-10, 13):
            self.assertEqual(first_true(-10, 12, lambda x: x >= threshold), threshold)
            self.assertEqual(first_true_recursive(-10, 12, lambda x: x >= threshold), threshold)
        self.assertEqual(first_true(9, 9, lambda _: False), 9)
        self.assertEqual(first_true_recursive(9, 9, lambda _: False), 9)
        self.assertEqual(ternary_min_integer(-100, 100, lambda x: max(-x - 7, 0, x - 2)), -7)
        self.assertAlmostEqual(ternary_min_real(-100, 100, lambda x: (x - 7) ** 2), 7)
        square_minus_two = lambda x: x * x - 2
        self.assertAlmostEqual(bisect_root(square_minus_two, 0, 2), math.sqrt(2))
        self.assertAlmostEqual(newton_root(square_minus_two, lambda x: 2 * x, 1), math.sqrt(2))
        self.assertIsNone(newton_root(square_minus_two, lambda x: 2 * x, 0))
        self.assertAlmostEqual(simpson_integral(lambda x: x**3, 0, 2, 30), 4)
        self.assertAlmostEqual(simpson_integral(lambda x: x**3, 2, 0, 30), -4)
        with self.assertRaises(ValueError):
            simpson_integral(lambda x: x, 0, 1, 3)
        with self.assertRaises(ValueError):
            bisect_root(square_minus_two, 2, 3)

    def test_matrices(self):
        self.assertEqual(matrix_multiply_mod([[1, 2, 3]], [[4], [5], [6]], 29), [[3]])
        self.assertEqual(matrix_power_mod([[1, 1], [1, 0]], 10, 101), [[89, 55], [55, 34]])
        self.assertEqual(matrix_power_mod([[8]], 0, 1), [[0]])
        rng = random.Random(8231)
        for _ in range(50):
            width = rng.randrange(1, 4)
            base = [[rng.randrange(-20, 21) for _ in range(width)] for _ in range(width)]
            e, m = rng.randrange(100), rng.randrange(1, 31)
            self.assertEqual(matrix_power_mod_recursive(base, e, m), matrix_power_mod(base, e, m))
        with self.assertRaises(ValueError):
            matrix_multiply_mod([[1, 2], [2]], [[1], [3]], 7)
        matrix = [[0, 3], [1, 2]]
        self.assertEqual(determinant(matrix), -3)
        self.assertEqual(determinant([]), 1)
        self.assertEqual(matrix_rank([[1, 2], [2, 4]]), 1)
        self.assertEqual(solve_linear(matrix, [12, 10]), ("unique", [2.0, 4.0], 2))
        self.assertEqual(solve_linear([[1, 2], [2, 4]], [2, 4]), ("infinite", [2.0, 0.0], 1))
        self.assertEqual(solve_linear([[1, 2], [2, 4]], [2, 5]), ("inconsistent", [], 1))

    def test_fft_and_ntt(self):
        rng = random.Random(171)
        for _ in range(26):
            a = [rng.randrange(-20, 21) for _ in range(rng.randrange(1, 42))]
            b = [rng.randrange(-20, 21) for _ in range(rng.randrange(1, 42))]
            expected = [0] * (len(a) + len(b) - 1)
            for i, x in enumerate(a):
                for j, y in enumerate(b):
                    expected[i + j] += x * y
            self.assertEqual(convolution_ntt(a, b), [v % NTT_MODULUS for v in expected])
            self.assertEqual([round(v) for v in convolution_fft(a, b)], expected)
            result = convolution_fft_recursive(a, b)
            self.assertEqual(len(result), len(expected))
            for got, want in zip(result, expected):
                self.assertAlmostEqual(got, want, places=7)
        self.assertEqual(convolution_fft([], [4]), [])
        self.assertEqual(convolution_fft_recursive([], [4]), [])
        self.assertEqual(convolution_fft_recursive([3], [-4]), [-12])
        self.assertEqual(convolution_ntt([5], [4]), [20])

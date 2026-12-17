import math
from pathlib import Path
import random
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "python"))

from math_algorithms.balanced_ternary import from_balanced_ternary, to_balanced_ternary
from math_algorithms.continued_fractions import continued_fraction, convergents
from math_algorithms.congruences import crt_pair
from math_algorithms.convolution import NTT_MODULUS, convolution_ntt
from math_algorithms.decimal_arithmetic import decimal_add, decimal_divide_small, decimal_multiply
from math_algorithms.diophantine import solve_diophantine
from math_algorithms.factorial_mod_prime import PrimeFactorial
from math_algorithms.garner import garner_mod
from math_algorithms.montgomery import Montgomery32
from math_algorithms.power_series import power_series_inverse
from math_algorithms.prime_field_roots import discrete_root_prime, primitive_root_prime


class MathExtensions(unittest.TestCase):
    def test_repr_and_decimal(self):
        rng = random.Random(980)
        for value in [0, -1, 2, -(1 << 63), (1 << 63) - 1, 1 << 128]:
            self.assertEqual(from_balanced_ternary(to_balanced_ternary(value)), value)
        self.assertEqual(to_balanced_ternary(2), "1T")
        for _ in range(100):
            a, b = [rng.randrange(10**70) for _ in range(2)]
            self.assertEqual(decimal_add("00" + str(a), str(b)), str(a + b))
            self.assertEqual(decimal_multiply(str(a), str(b)), str(a * b))
            divisor = rng.randrange(1, 1 << 32)
            q, r = decimal_divide_small(str(a), divisor)
            self.assertEqual((int(q), r), divmod(a, divisor))
        with self.assertRaises(ValueError):
            decimal_multiply("2x", "0")
        with self.assertRaises(ValueError):
            from_balanced_ternary("2")

    def test_fractional_and_diophantine(self):
        self.assertEqual(continued_fraction(43, 19), [2, 3, 1, 4])
        self.assertEqual(convergents([2, 3, 1, 4]), [(2, 1), (7, 3), (9, 4), (43, 19)])
        for n in range(23):
            for d in range(1, 23):
                p, q = convergents(continued_fraction(n, d))[-1]
                g = math.gcd(n, d)
                self.assertEqual((p, q), (n // g, d // g))
        for a in range(-6, 7):
            for b in range(-6, 7):
                for c in range(-6, 7):
                    family = solve_diophantine(a, b, c)
                    g = math.gcd(a, b)
                    if not g:
                        self.assertTrue(family.all_pairs if c == 0 else family is None)
                    elif c % g:
                        self.assertIsNone(family)
                    else:
                        self.assertEqual(a * family.x + b * family.y, c)
                        self.assertEqual(a * family.dx + b * family.dy, 0)
                        self.assertEqual(math.gcd(family.dx, family.dy), 1)

    def test_factorial_and_garner(self):
        for p in (2, 3, 5, 19, 101):
            table = PrimeFactorial(p)
            unit, exponent = 1, 0
            for n in range(200):
                v = n or 1
                while v % p == 0:
                    exponent += 1
                    v //= p
                unit = unit * v % p
                self.assertEqual((table.unit(n), table.exponent(n)), (unit, exponent))
        rng = random.Random(836)
        moduli = [1000000007, 1000000009, 1000000021, 101027]
        for _ in range(30):
            equations = [(rng.randrange(m), m) for m in moduli]
            crt = (0, 1)
            for equation in equations:
                crt = crt_pair(crt, equation)
            for modulus in (1, 17, moduli[0]):
                self.assertEqual(garner_mod(equations, modulus), crt[0] % modulus)
        with self.assertRaises(ValueError):
            garner_mod([(0, 4), (0, 6)], 13)

    def test_prime_roots_and_montgomery(self):
        rng = random.Random(231)
        for p in (2, 3, 5, 17, 29, 53):
            generator = primitive_root_prime(p)
            self.assertEqual(len({pow(generator, k, p) for k in range(p - 1)}), p - 1)
            for exponent in range(1, 8):
                powers = {pow(x, exponent, p) for x in range(p)}
                for target in range(p):
                    root = discrete_root_prime(exponent, target, p)
                    self.assertEqual(root is None, target not in powers)
                    if root is not None:
                        self.assertEqual(pow(root, exponent, p), target)
        for modulus in (3, 15, 998244353, (1 << 31) - 1):
            context = Montgomery32(modulus)
            for _ in range(80):
                a, b = (rng.randrange(1 << 64) for _ in range(2))
                encoded = context.encode(a)
                self.assertEqual(context.decode(encoded), a % modulus)
                result = context.multiply(encoded, context.encode(b))
                self.assertEqual(context.decode(result), a * b % modulus)

    def test_formal_inverse(self):
        rng = random.Random(808)
        self.assertEqual(power_series_inverse([1, -1], 13), [1] * 13)
        self.assertEqual(power_series_inverse([], 0), [])
        with self.assertRaises(ValueError):
            power_series_inverse([NTT_MODULUS], 2)
        for n in (1, 2, 3, 17, 40):
            for _ in range(8):
                a = [rng.randrange(1, NTT_MODULUS)] + [rng.randrange(NTT_MODULUS) for _ in range(10)]
                b = power_series_inverse(a, n)
                self.assertEqual(convolution_ntt(a, b)[:n], [1] + [0] * (n - 1))

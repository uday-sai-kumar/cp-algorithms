from itertools import product
from operator import add
from random import Random
import unittest

from structures_algorithms.main_lorentz import (
    tandem_repetition_groups, tandem_repetition_groups_iterative,
)
from structures_algorithms.sqrt_tree import SqrtTree
from structures_algorithms.suffix_tree import UkkonenSuffixTree


class SqrtTreeTests(unittest.TestCase):
    def test_folds_in_operand_order(self):
        random = Random(6)
        for size in range(1, 135):
            values = [str(i % 10) for i in range(size)]
            tree = SqrtTree(values, add)
            for left in range(size):
                right = random.randrange(left + 1, size + 1)
                self.assertEqual(tree.query(left, right), "".join(values[left:right]))
        with self.assertRaises(IndexError):
            SqrtTree([], min).query(0, 0)


class SuffixTreeTests(unittest.TestCase):
    def test_suffix_order_and_membership(self):
        random = Random(9)
        texts = [b"", b"a" * 256, b"a" * 1000, b"banana", bytes(range(256)),
                 b"\x00\xff\x00\xff"]
        texts += [bytes(random.choices(range(7), k=random.randrange(45)))
                  for _ in range(450)]
        for text in texts:
            tree = UkkonenSuffixTree(text)
            expected = sorted(range(len(text)), key=lambda i: text[i:])
            self.assertEqual(tree.suffix_order(), expected)
            if len(text) <= 256:
                self.assertEqual(tree.suffix_order_recursive(), expected)
            self.assertTrue(tree.contains(b""))
            for _ in range(15):
                sample = bytes(random.choices(range(7), k=random.randrange(6)))
                self.assertEqual(tree.contains(sample), sample in text)
                if text:
                    left = random.randrange(len(text))
                    right = random.randrange(left, len(text) + 1)
                    self.assertTrue(tree.contains(text[left:right]))


class MainLorentzTests(unittest.TestCase):
    def test_compact_groups_against_exhaustive_repetitions(self):
        random = Random(13)
        texts = [bytes(chars) for size in range(10)
                 for chars in product((0, 255), repeat=size)]
        texts += [bytes(random.choices((0, 35, 255), k=random.randrange(60)))
                  for _ in range(150)]
        for text in texts:
            expected = [
                (start, period) for start in range(len(text))
                for period in range(1, (len(text) - start) // 2 + 1)
                if text[start:start + period] == text[start + period:start + 2 * period]
            ]
            groups = tandem_repetition_groups(text)
            self.assertEqual(tandem_repetition_groups_iterative(text), groups)
            actual = sorted((start, period)
                            for first, last, period in groups
                            for start in range(first, last))
            self.assertEqual(actual, expected)


if __name__ == "__main__":
    unittest.main()

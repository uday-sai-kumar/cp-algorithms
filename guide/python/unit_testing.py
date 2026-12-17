from io import StringIO
import sys
import unittest


def clamp_to(value: int, low: int, high: int) -> int:
    if low > high:
        raise ValueError("interval is reversed")
    return min(max(value, low), high)


class ClampTests(unittest.TestCase):
    def test_examples(self) -> None:
        for number, expected in [(-1, 0), (0, 0), (5, 5), (11, 10)]:
            with self.subTest(number=number):
                self.assertEqual(clamp_to(number, 0, 10), expected)

    def test_reversed_interval(self) -> None:
        with self.assertRaises(ValueError):
            clamp_to(2, 3, 1)


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(ClampTests)
    transcript = StringIO()
    result = unittest.TextTestRunner(stream=transcript).run(suite)
    if not result.wasSuccessful():
        sys.stderr.write(transcript.getvalue())
        raise SystemExit(1)
    print("passed=5")

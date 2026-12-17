import itertools
import random
import unittest
from math import hypot, isclose, sqrt

from geometry_algorithms.circles import (
    Circle, CirclePoint, circle_circle_intersection, circle_line_intersection,
    minimum_enclosing_circle, minimum_enclosing_circle_recursive,
)


class CircleTests(unittest.TestCase):
    def test_circle_line(self):
        disk = Circle(CirclePoint(2, 3), 5)
        self.assertEqual(circle_line_intersection(disk, CirclePoint(-1, 3), CirclePoint(0, 3)),
                         [(-3, 3), (7, 3)])
        self.assertEqual(circle_line_intersection(disk, CirclePoint(7, 0), CirclePoint(7, 1)),
                         [(7, 3)])
        self.assertEqual(circle_line_intersection(disk, CirclePoint(8, 0), CirclePoint(8, 1)), [])
        point = CirclePoint(0, 0)
        self.assertEqual(circle_line_intersection(Circle(point, 0), point, CirclePoint(1, 1)), [point])
        with self.assertRaises(ValueError):
            circle_line_intersection(disk, point, point)

    def test_circle_circle(self):
        disk = Circle(CirclePoint(0, 0), 5)
        self.assertIsNone(circle_circle_intersection(disk, disk))
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(0, 0), 4)), [])
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(1, 1), 1)), [])
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(11, 0), 5)), [])
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(10, 0), 5)), [(5, 0)])
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(3, 0), 2)), [(5, 0)])
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(6, 0), 5)),
                         [(3, 4), (3, -4)])
        point = Circle(CirclePoint(0, 0), 0)
        self.assertEqual(circle_circle_intersection(point, point), [point.center])
        self.assertEqual(circle_circle_intersection(disk, Circle(CirclePoint(5, 0), 0)), [(5, 0)])
        near = circle_circle_intersection(disk, Circle(CirclePoint(1e-14, 0), 5))
        self.assertEqual(len(near), 2)
        self.assertTrue(all(isclose(hypot(*p), 5) for p in near))

    def test_minimum_enclosing_circle(self):
        self.assertIsNone(minimum_enclosing_circle([]))
        self.assertIsNone(minimum_enclosing_circle_recursive([]))
        self.assertEqual(minimum_enclosing_circle([CirclePoint(3, 5)] * 5),
                         Circle(CirclePoint(3, 5), 0))
        line = [CirclePoint(i, 4) for i in (3, 0, -3, 1)]
        self.assertEqual(minimum_enclosing_circle(line), Circle(CirclePoint(0, 4), 3))
        triangle = [CirclePoint(-1, 0), CirclePoint(1, 0), CirclePoint(0, sqrt(3))]
        self.assertAlmostEqual(minimum_enclosing_circle(triangle).radius, 2 / sqrt(3))

    def test_enclosing_circle_against_support_enumeration(self):
        rng = random.Random(20)
        for _ in range(100):
            points = [CirclePoint(rng.randrange(-7, 8), rng.randrange(-7, 8))
                      for _ in range(rng.randrange(1, 9))]
            centers = list(points)
            centers.extend(CirclePoint((a.x + b.x) / 2, (a.y + b.y) / 2)
                           for a, b in itertools.combinations(points, 2))
            for a, b, c in itertools.combinations(points, 3):
                a2, b2, c2 = (p.x * p.x + p.y * p.y for p in (a, b, c))
                determinant = 2 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y))
                if determinant:
                    centers.append(CirclePoint(
                        (a2 * (b.y - c.y) + b2 * (c.y - a.y) + c2 * (a.y - b.y)) / determinant,
                        (a2 * (c.x - b.x) + b2 * (a.x - c.x) + c2 * (b.x - a.x)) / determinant,
                    ))
            expected = min(max(hypot(center.x - p.x, center.y - p.y) for p in points)
                           for center in centers)
            seed = rng.randrange(1000)
            for variant in (minimum_enclosing_circle, minimum_enclosing_circle_recursive):
                actual = variant(points, seed=seed)
                self.assertAlmostEqual(actual.radius, expected, places=9)
                self.assertTrue(all(hypot(actual.center.x - p.x, actual.center.y - p.y)
                                    <= actual.radius for p in points))


if __name__ == "__main__":
    unittest.main()

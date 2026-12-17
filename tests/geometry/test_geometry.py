import itertools
import random
import unittest

from geometry_algorithms.closest_pair import closest_pair_squared, closest_pair_squared_iterative
from geometry_algorithms.li_chao import AffineLine, LiChaoMin
from geometry_algorithms.measurements import interval_union_length, lattice_floor_sum, lattice_floor_sum_recursive, manhattan_diameter
from geometry_algorithms.minkowski import minkowski_sum
from geometry_algorithms.planar_faces import planar_face_walks
from geometry_algorithms.points import Point, line_intersection, line_through, segment_intersection, segments_intersect, turn
from geometry_algorithms.polygons import convex_contains, convex_hull, lattice_points, polygon_twice_area


class GeometryTests(unittest.TestCase):
    def test_integer_segments_and_lines(self):
        a, b, c, d = Point(0, 0), Point(4, 4), Point(0, 4), Point(4, 0)
        self.assertTrue(segments_intersect(a, b, c, d))
        self.assertTrue(segments_intersect(a, b, Point(2, 2), Point(9, 9)))
        self.assertFalse(segments_intersect(a, b, Point(5, 5), Point(9, 9)))
        self.assertFalse(segments_intersect(a, a, Point(1, 0), Point(2, 0)))
        self.assertEqual(line_through(b, a), (1, -1, 0))
        self.assertEqual(line_intersection(line_through(a, b), line_through(c, d)), (2.0, 2.0))
        self.assertIsNone(line_intersection((1, -1, 0), (1, -1, 1)))
        self.assertEqual(segment_intersection(a, b, c, d), [(2.0, 2.0)])
        self.assertEqual(segment_intersection(a, b, Point(2, 2), Point(9, 9)), [(2.0, 2.0), (4.0, 4.0)])

    def test_convex_and_lattice(self):
        square = [Point(0, 0), Point(3, 0), Point(3, 3), Point(0, 3)]
        self.assertEqual(convex_hull(square + [Point(1, 1), Point(1, 0)]), square)
        self.assertEqual(polygon_twice_area(square), 18)
        self.assertEqual(lattice_points(square), (4, 12))
        self.assertTrue(convex_contains(square, Point(3, 1)))
        self.assertFalse(convex_contains(square, Point(4, 1)))
        self.assertFalse(convex_contains([], Point(0, 0)))
        self.assertTrue(convex_contains([Point(0, 0), Point(2, 0)], Point(1, 0)))
        walks = planar_face_walks(square, [(0, 1), (1, 2), (2, 3), (3, 0), (0, 2)])
        self.assertEqual(sorted(polygon_twice_area([square[i] for i in walk]) for walk in walks), [-18, 9, 9])

    def test_geometry_against_direct_methods(self):
        rng = random.Random(417)
        for _ in range(145):
            points = [Point(rng.randint(-10, 10), rng.randint(-10, 10)) for _ in range(20)]
            other = [Point(rng.randint(-5, 8), rng.randint(-5, 8)) for _ in range(10)]
            pairs = list(itertools.combinations(points, 2))
            distance = min((a.x-b.x)**2 + (a.y-b.y)**2 for a, b in pairs)
            self.assertEqual(closest_pair_squared(points), distance)
            self.assertEqual(closest_pair_squared_iterative(points), distance)
            self.assertEqual(manhattan_diameter(points),
                             max(abs(a.x-b.x) + abs(a.y-b.y) for a, b in pairs))
            hull = convex_hull(points)
            if len(hull) >= 3:
                for p in other:
                    expected = all(turn(a, b, p) >= 0 for a, b in zip(hull, hull[1:] + hull[:1]))
                    self.assertEqual(convex_contains(hull, p), expected)
            second = convex_hull(other)
            expected = convex_hull(Point(a.x + b.x, a.y + b.y) for a in hull for b in second)
            merged = minkowski_sum(hull, second)
            self.assertEqual(set(merged), set(expected))
            self.assertEqual(len(merged), len(expected))
            self.assertEqual(polygon_twice_area(merged), polygon_twice_area(expected))
        self.assertIsNone(closest_pair_squared([Point(0, 0)]))
        self.assertIsNone(closest_pair_squared_iterative([Point(0, 0)]))
        self.assertEqual(closest_pair_squared([Point(7, 7), Point(7, 7)]), 0)

    def test_union_and_li_chao(self):
        self.assertEqual(interval_union_length([(-2, 1), (0, 3), (5, 8), (8, 8)]), 8)
        self.assertEqual(interval_union_length([]), 0)
        self.assertEqual(interval_union_length([(1, 9), (3, 4), (9, 10)]), 9)
        rng = random.Random(2)
        for _ in range(300):
            n, m, a, b = (rng.randrange(20) for _ in range(4))
            expected = sum((a * i + b) // (m + 1) for i in range(n))
            self.assertEqual(lattice_floor_sum(n, m + 1, a, b), expected)
            self.assertEqual(lattice_floor_sum_recursive(n, m + 1, a, b), expected)
        xs = list(range(-12, 13, 2))
        tree, iterative = LiChaoMin(xs), LiChaoMin(xs)
        self.assertIsNone(tree.query(0))
        with self.assertRaises(ValueError):
            tree.query(1)
        lines = []
        for _ in range(50):
            line = AffineLine(rng.randrange(-25, 26), rng.randrange(-100, 101))
            tree.add(line)
            iterative.add_iterative(line)
            lines.append(line)
            for x in xs:
                expected = min(line.at(x) for line in lines)
                self.assertEqual(tree.query(x), expected)
                self.assertEqual(iterative.query(x), expected)

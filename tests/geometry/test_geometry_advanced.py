import itertools
import random
import unittest

from geometry_algorithms.circles import Circle, CirclePoint
from geometry_algorithms.delaunay import delaunay_empty_circles, voronoi_dual
from geometry_algorithms.half_planes import intersect_half_planes
from geometry_algorithms.point_location import SlabPointLocator
from geometry_algorithms.points import Point, segments_intersect
from geometry_algorithms.segment_sweep import find_intersecting_segments
from geometry_algorithms.tangents import common_tangents
from geometry_algorithms.triangle_union import triangle_union_area
from graph_algorithms.tree_painting import TreePainting


class AdvancedGeometryTests(unittest.TestCase):
    def test_sweep_against_brute_force(self):
        rng = random.Random(80)
        for case in range(1400):
            edges = [(Point(rng.randrange(-7, 8), rng.randrange(-7, 8)),
                      Point(rng.randrange(-7, 8), rng.randrange(-7, 8)))
                     for _ in range(case % 11)]
            brute = any(segments_intersect(*a, *b) for a, b in itertools.combinations(edges, 2))
            witness = find_intersecting_segments(edges)
            self.assertEqual(witness is not None, brute, edges)
            if witness is not None:
                a, b = witness
                self.assertTrue(segments_intersect(*edges[a], *edges[b]))

    def test_point_location(self):
        a, b, c, d = Point(0, 0), Point(6, 0), Point(6, 6), Point(0, 6)
        locator = SlabPointLocator([(a, b), (b, c), (c, d), (d, a), (a, c)])
        self.assertEqual(locator.query(Point(2, 1)), (0, False))
        self.assertEqual(locator.query(Point(2, 2)), (4, True))
        self.assertEqual(locator.query(Point(2, 3)), (4, False))
        self.assertEqual(locator.query(Point(0, 4)), (3, True))
        self.assertEqual(locator.query(Point(6, 4)), (1, True))
        self.assertIsNone(locator.query(Point(3, -1)))
        self.assertIsNone(locator.query(Point(7, 4)))

    def test_circle_tangents_and_half_planes(self):
        first = Circle(CirclePoint(0, 0), 1)
        for distance, count in ((4, 4), (2, 3), (1, 2)):
            second = Circle(CirclePoint(distance, 0), 1)
            lines = common_tangents(first, second)
            self.assertEqual(len(lines), count)
            for a, b, c in lines:
                self.assertAlmostEqual(a*a + b*b, 1)
                self.assertAlmostEqual(abs(a * distance + c), 1)
        self.assertIsNone(common_tangents(first, first))
        self.assertEqual(common_tangents(first, Circle(CirclePoint(0, 0), 2)), [])
        square = [CirclePoint(0, 0), CirclePoint(4, 0), CirclePoint(4, 4), CirclePoint(0, 4)]
        lines = [(CirclePoint(2, 4), CirclePoint(2, 0)), (CirclePoint(4, 3), CirclePoint(0, 3))]
        clipped = intersect_half_planes(square, lines)
        self.assertEqual(set(clipped), {(2, 0), (4, 0), (4, 3), (2, 3)})
        self.assertFalse(intersect_half_planes(square, [(CirclePoint(5, 5), CirclePoint(5, 0))]))

    def test_delaunay_and_vertical_decomposition(self):
        sites = [Point(0, 0), Point(4, 0), Point(3, 4), Point(0, 2)]
        self.assertEqual(len(delaunay_empty_circles(sites)), 2)
        dual = voronoi_dual(sites)
        self.assertEqual((len(dual.segments), len(dual.rays)), (1, 4))
        with self.assertRaises(ValueError):
            delaunay_empty_circles([Point(0, 0), Point(1, 0), Point(1, 1), Point(0, 1)])
        a = Point(0, 0), Point(4, 0), Point(0, 4)
        b = Point(2, 0), Point(6, 0), Point(2, 4)
        self.assertAlmostEqual(triangle_union_area([a, a]), 8)
        self.assertAlmostEqual(triangle_union_area([a, b]), 14)
        self.assertAlmostEqual(triangle_union_area([a, (Point(4, 4), Point(4, 0), Point(0, 4))]), 16)

    def test_tree_painting(self):
        for recursive in (False, True):
            tree = TreePainting(5, [(0, 1), (1, 2), (1, 3), (3, 4)], root=3, recursive=recursive)
            for edge in (0, 2, 3):
                tree.set_painted(edge, True)
            self.assertEqual(tree.path_count(0, 4), 3)
            self.assertEqual(tree.path_count(2, 4), 2)
            tree.set_painted(2, False)
            tree.set_painted(2, False)
            self.assertEqual(tree.path_count(2, 4), 1)
            self.assertEqual(tree.path_count(3, 3), 0)

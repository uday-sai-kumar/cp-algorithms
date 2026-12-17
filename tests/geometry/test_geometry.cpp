#include "geometry/closest_pair.hpp"
#include "geometry/li_chao.hpp"
#include "geometry/measurements.hpp"
#include "geometry/minkowski.hpp"
#include "geometry/planar_faces.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <set>

int main() {
    using namespace cp;
    const Point a{0, 0}, b{4, 4}, c{0, 4}, d{4, 0};
    assert(segments_intersect(a, b, c, d));
    assert(segments_intersect(a, b, {2, 2}, {9, 9}));
    assert(!segments_intersect(a, a, {1, 0}, {2, 0}));
    assert((line_through(b, a) == Line{1, -1, 0}));
    assert((line_intersection(line_through(a, b), line_through(c, d)) ==
            std::pair<long double, long double>{2, 2}));
    assert(!line_intersection({1, 1, 2}, {1, 1, 3}));
    assert(segment_intersection(a, b, c, d).size() == 1);
    assert(segment_intersection(a, b, {2, 2}, {8, 8}).size() == 2);
    assert(segment_intersection(a, a, c, d).empty());

    const std::vector<Point> square{{0, 0}, {3, 0}, {3, 3}, {0, 3}};
    auto [inner, boundary] = lattice_points(square);
    assert(inner == 4 && boundary == 12);
    assert(polygon_twice_area(square) == 18);
    assert(convex_contains(square, {3, 2}) && !convex_contains(square, {4, 2}));
    assert(interval_union_length({{-2, 1}, {0, 3}, {5, 8}, {8, 8}}) == 8);
    assert(interval_union_length({}) == 0);
    assert(lattice_floor_sum(5, 7, 3, 2) == 4);
    assert(lattice_floor_sum_recursive(5, 7, 3, 2) == 4);
    auto faces = planar_face_walks(square, {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}});
    std::vector<std::int64_t> areas;
    for (const auto& face : faces) {
        std::vector<Point> walk;
        for (auto vertex : face) walk.push_back(square[vertex]);
        areas.push_back(polygon_twice_area(walk));
    }
    std::ranges::sort(areas);
    assert((areas == std::vector<std::int64_t>{-18, 9, 9}));

    std::mt19937 rng(419);
    std::uniform_int_distribution<std::int64_t> coordinate(-12, 12);
    for (int test = 0; test < 160; ++test) {
        std::vector<Point> points, other;
        for (int i = 0; i < 20; ++i) points.push_back({coordinate(rng), coordinate(rng)});
        for (int i = 0; i < 10; ++i) other.push_back({coordinate(rng), coordinate(rng)});
        auto best = std::numeric_limits<std::int64_t>::max();
        std::int64_t farthest = 0;
        for (std::size_t i = 0; i < points.size(); ++i) for (std::size_t j = 0; j < i; ++j) {
            auto delta = points[i] - points[j];
            best = std::min(best, dot(delta, delta));
            farthest = std::max(farthest, std::abs(delta.x) + std::abs(delta.y));
        }
        assert(closest_pair_squared(points) == best);
        assert(closest_pair_squared_iterative(points) == best);
        assert(manhattan_diameter(points) == farthest);
        auto left = convex_hull(points), right = convex_hull(other);
        std::vector<Point> sums;
        for (auto p : left) for (auto q : right) sums.push_back(p + q);
        auto expected = convex_hull(std::move(sums));
        auto merged = minkowski_sum(left, right);
        assert(merged.size() == expected.size());
        assert(std::set<Point>(merged.begin(), merged.end()) == std::set<Point>(expected.begin(), expected.end()));
        assert(polygon_twice_area(merged) == polygon_twice_area(expected));
    }
    assert(!closest_pair_squared({{1, 1}}));
    assert(!closest_pair_squared_iterative({{1, 1}}));
    assert(closest_pair_squared_iterative({{7, 7}, {7, 7}}) == 0);
    assert(closest_pair_squared({{7, 7}, {7, 7}}) == 0);

    std::vector<std::int64_t> xs;
    for (int x = -12; x <= 12; x += 2) xs.push_back(x);
    LiChaoMin tree(xs), iterative(xs);
    assert(!tree.query(0));
    std::vector<AffineLine> lines;
    for (int i = 0; i < 100; ++i) {
        AffineLine line{coordinate(rng), coordinate(rng)};
        lines.push_back(line);
        tree.add(line);
        iterative.add_iterative(line);
        for (auto x : xs) {
            auto best = std::numeric_limits<std::int64_t>::max();
            for (auto candidate : lines) best = std::min(best, candidate.at(x));
            assert(tree.query(x) == best);
            assert(iterative.query(x) == best);
        }
    }
}

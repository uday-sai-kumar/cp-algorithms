#include "geometry/delaunay.hpp"
#include "geometry/half_planes.hpp"
#include "geometry/point_location.hpp"
#include "geometry/tangents.hpp"
#include "geometry/triangle_union.hpp"
#include "graph/tree_painting.hpp"

#include <cassert>
#include <cmath>
#include <random>

int main() {
    using namespace cp;
    std::mt19937 rng(41);
    std::uniform_int_distribution<int> coordinate(-8, 8);
    for (int test = 0; test < 2000; ++test) {
        std::vector<SweepSegment> segments;
        for (int i = 0; i < test % 13; ++i) {
            segments.push_back({{coordinate(rng), coordinate(rng)}, {coordinate(rng), coordinate(rng)}});
        }
        bool brute = false;
        for (std::size_t i = 0; i < segments.size(); ++i) for (std::size_t j = 0; j < i; ++j) {
            brute |= segments_intersect(segments[i].a, segments[i].b, segments[j].a, segments[j].b);
        }
        auto result = find_intersecting_segments(segments);
        assert(result.has_value() == brute);
        if (result) {
            auto [i, j] = *result;
            assert(i != j && segments_intersect(segments[i].a, segments[i].b, segments[j].a, segments[j].b));
        }
    }
    Point a{0, 0}, b{6, 0}, c{6, 6}, d{0, 6};
    std::vector<SweepSegment> square{{a, b}, {b, c}, {c, d}, {d, a}, {a, c}};
    SlabPointLocator locator(square);
    assert(locator.query({2, 1})->id == 0 && !locator.query({2, 1})->on_edge);
    assert(locator.query({2, 2})->id == 4 && locator.query({2, 2})->on_edge);
    assert(locator.query({2, 3})->id == 4 && !locator.query({2, 3})->on_edge);
    assert(locator.query({0, 4})->id == 3 && locator.query({0, 4})->on_edge);
    assert(!locator.query({3, -1}));

    const Circle first{{0, 0}, 1};
    for (auto [distance, count] : {std::pair{4, 4}, {2, 3}, {1, 2}}) {
        auto lines = common_tangents(first, {{static_cast<long double>(distance), 0}, 1}).value();
        assert(lines.size() == static_cast<std::size_t>(count));
        for (auto [nx, ny, constant] : lines) {
            assert(std::abs(nx*nx + ny*ny - 1) < 1e-9L);
            assert(std::abs(std::abs(nx * distance + constant) - 1) < 1e-9L);
        }
    }
    assert(!common_tangents(first, first));
    assert(common_tangents(first, {{0, 0}, 2})->empty());
    std::vector<CirclePoint> box{{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    auto clipped = intersect_half_planes(box, {{{2, 4}, {2, 0}}, {{4, 3}, {0, 3}}});
    assert(clipped.size() == 4);
    for (auto p : clipped) assert((p.x == 2 || p.x == 4) && (p.y == 0 || p.y == 3));
    assert(intersect_half_planes(box, {{{5, 5}, {5, 0}}}).empty());

    std::vector<Point> sites{{0, 0}, {4, 0}, {3, 4}, {0, 2}};
    assert(delaunay_empty_circles(sites).size() == 2);
    auto dual = voronoi_dual(sites);
    assert(dual.segments.size() == 1 && dual.rays.size() == 4);
    const IntegerTriangle t0{{{0, 0}, {4, 0}, {0, 4}}}, t1{{{2, 0}, {6, 0}, {2, 4}}};
    assert(std::abs(triangle_union_area({t0, t0}) - 8) < 1e-9L);
    assert(std::abs(triangle_union_area({t0, t1}) - 14) < 1e-9L);

    for (bool recursive : {false, true}) {
        TreePainting painter(5, {{0, 1}, {1, 2}, {1, 3}, {3, 4}}, 3, recursive);
        for (auto edge : {0, 2, 3}) painter.set_painted(edge, true);
        assert(painter.path_count(0, 4) == 3);
        assert(painter.path_count(2, 4) == 2);
        painter.set_painted(2, false);
        painter.set_painted(2, false);
        assert(painter.path_count(2, 4) == 1);
        assert(painter.path_count(3, 3) == 0);
    }
}

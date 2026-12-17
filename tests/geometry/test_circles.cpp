#include "geometry/circles.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {

bool equal(cp::CirclePoint point, long double x, long double y) {
    return std::hypot(point.x - x, point.y - y) <= 1e-11L;
}

}  // namespace

int main() {
    cp::Circle disk{{2, 3}, 5};
    auto secant = cp::circle_line_intersection(disk, {-1, 3}, {0, 3});
    assert(secant.size() == 2 && equal(secant[0], -3, 3) && equal(secant[1], 7, 3));
    auto tangent = cp::circle_line_intersection(disk, {7, 0}, {7, 1});
    assert(tangent.size() == 1 && equal(tangent[0], 7, 3));
    assert(cp::circle_line_intersection(disk, {8, 0}, {8, 1}).empty());
    try {
        static_cast<void>(cp::circle_line_intersection(disk, {0, 0}, {0, 0}));
        assert(false);
    } catch (const std::invalid_argument&) {
    }

    cp::Circle origin{{0, 0}, 5};
    assert(!cp::circle_circle_intersection(origin, origin));
    assert(cp::circle_circle_intersection(origin, {{0, 0}, 4})->empty());
    assert(cp::circle_circle_intersection(origin, {{1, 1}, 1})->empty());
    auto external = cp::circle_circle_intersection(origin, {{10, 0}, 5});
    assert(external && external->size() == 1 && equal((*external)[0], 5, 0));
    auto internal = cp::circle_circle_intersection(origin, {{3, 0}, 2});
    assert(internal && internal->size() == 1 && equal((*internal)[0], 5, 0));
    auto overlap = cp::circle_circle_intersection(origin, {{6, 0}, 5});
    assert(overlap && overlap->size() == 2);
    assert(equal((*overlap)[0], 3, 4) && equal((*overlap)[1], 3, -4));
    assert(cp::circle_circle_intersection({{0, 0}, 0}, {{0, 0}, 0})->size() == 1);
    assert(cp::circle_circle_intersection(origin, {{1e-16L, 0}, 5})->size() == 2);

    assert(!cp::minimum_enclosing_circle({}));
    auto single = cp::minimum_enclosing_circle({{1, 2}, {1, 2}});
    assert(single && single->radius == 0 && equal(single->center, 1, 2));
    auto collinear = cp::minimum_enclosing_circle({{3, 4}, {0, 4}, {-3, 4}, {1, 4}});
    assert(collinear && collinear->radius == 3 && equal(collinear->center, 0, 4));
    long double height = std::sqrt(3.0L);
    auto triangle = cp::minimum_enclosing_circle({{-1, 0}, {1, 0}, {0, height}});
    assert(triangle && std::abs(triangle->radius - 2 / height) < 1e-11L);
    std::cout << "C++ circle tests passed\n";
}

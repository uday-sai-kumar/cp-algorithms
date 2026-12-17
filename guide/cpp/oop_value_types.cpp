#include <array>
#include <compare>
#include <iostream>

struct Point {
    int x;
    int y;

    auto operator<=>(const Point&) const = default;

    friend Point operator+(Point a, Point b) {
        return {a.x + b.x, a.y + b.y};
    }

    friend std::ostream& operator<<(std::ostream& out, Point point) {
        return out << "Point(" << point.x << ", " << point.y << ')';
    }
};

int main() {
    const Point p{1, 2};
    const Point q{3, 4};
    const std::array points{p, q, p + q};
    std::cout << points[2] << '\n'
              << "count=" << points.size() << '\n'
              << "ordered=" << (p < q ? "yes" : "no") << '\n'
              << "equal=" << (p == Point{1, 2} ? "yes" : "no") << '\n';
}

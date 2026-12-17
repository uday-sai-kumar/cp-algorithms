from dataclasses import dataclass


@dataclass(frozen=True, order=True)
class Point:
    x: int
    y: int

    def __add__(self, other: object) -> "Point":
        if not isinstance(other, Point):
            return NotImplemented
        return Point(self.x + other.x, self.y + other.y)

    def __str__(self) -> str:
        return f"Point({self.x}, {self.y})"


def main() -> None:
    p = Point(1, 2)
    q = Point(3, 4)
    points = [p, q, p + q]
    print(points[2])
    print(f"count={len(points)}")
    print("ordered=" + ("yes" if p < q else "no"))
    print("equal=" + ("yes" if p == Point(1, 2) else "no"))


if __name__ == "__main__":
    main()

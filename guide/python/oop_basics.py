from copy import copy


class Stock:
    def __init__(self, units: int) -> None:
        if units < 0:
            raise ValueError("negative stock")
        self._units = units

    @property
    def units(self) -> int:
        return self._units

    def take(self, requested: int) -> bool:
        if requested < 0:
            raise ValueError("negative request")
        if requested > self._units:
            return False
        self._units -= requested
        return True


def main() -> None:
    original = Stock(8)
    snapshot = copy(original)
    shared = original

    shared.take(3)
    snapshot.take(1)
    accepted = original.take(6)

    print(f"original={original.units}")
    print(f"snapshot={snapshot.units}")
    print("large request=" + ("accepted" if accepted else "declined"))


if __name__ == "__main__":
    main()

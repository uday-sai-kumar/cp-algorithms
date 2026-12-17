from abc import ABC, abstractmethod


class Rate(ABC):
    @abstractmethod
    def charge(self, units: int) -> int:
        """Return the charge for a nonnegative number of units."""


class PerUnit(Rate):
    def charge(self, units: int) -> int:
        return 4 * units


class Flat(Rate):
    def charge(self, units: int) -> int:
        return 12


class Checkout:
    def __init__(self, rate: Rate) -> None:
        self._rate = rate

    def quote(self, units: int) -> int:
        if units < 0:
            raise ValueError("negative quantity")
        return self._rate.charge(units)


def main() -> None:
    per_unit = Checkout(PerUnit())
    flat = Checkout(Flat())
    print(f"per-unit quote={per_unit.quote(5)}")
    print(f"flat quote={flat.quote(5)}")


if __name__ == "__main__":
    main()

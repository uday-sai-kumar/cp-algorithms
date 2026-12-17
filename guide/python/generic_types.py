from collections.abc import Iterable
from typing import Generic, TypeVar

T = TypeVar("T")


class Batch(Generic[T]):
    def __init__(self, values: Iterable[T]) -> None:
        self._values = tuple(values)

    def at(self, index: int) -> T:
        if not 0 <= index < len(self._values):
            raise IndexError("batch index")
        return self._values[index]

    def __len__(self) -> int:
        return len(self._values)


def main() -> None:
    readings = Batch[int]([5, 8, 13])
    names = Batch[str](["Mina", "Hana"])
    print(len(readings), readings.at(1))
    print(len(names), names.at(1))


if __name__ == "__main__":
    main()

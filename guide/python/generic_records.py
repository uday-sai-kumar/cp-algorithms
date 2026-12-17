from collections.abc import Callable, Iterable
from dataclasses import dataclass
from typing import TypeVar


Item = TypeVar("Item")


@dataclass(frozen=True)
class Result:
    name: str
    score: int


def stable_rank(records: Iterable[Item], score: Callable[[Item], int]) -> list[Item]:
    return sorted(records, key=score, reverse=True)


def main() -> None:
    results = [Result("Iris", 9), Result("Pavel", 6), Result("Mina", 9)]
    for result in stable_rank(results, lambda record: record.score):
        print(result.name, result.score)


if __name__ == "__main__":
    main()

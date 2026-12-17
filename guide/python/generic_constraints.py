from typing import Protocol


class Labelled(Protocol):
    def label(self) -> str:
        ...


class Parcel:
    def label(self) -> str:
        return "parcel"


class Invoice:
    def __init__(self, number: int) -> None:
        self._number = number

    def label(self) -> str:
        return f"invoice {self._number}"


def describe(item: Labelled) -> str:
    return "[" + item.label() + "]"


def main() -> None:
    print(describe(Parcel()))
    print(describe(Invoice(8)))


if __name__ == "__main__":
    main()

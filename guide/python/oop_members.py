class Ticket:
    currency = "USD"

    def __init__(self, label: str, price: int) -> None:
        if not label or price < 0:
            raise ValueError("invalid ticket")
        self._label = label
        self._price = price

    @classmethod
    def standard(cls, label: str) -> "Ticket":
        return cls(label, 18)

    @staticmethod
    def valid_discount(amount: int, price: int) -> bool:
        return 0 <= amount <= price

    def apply_discount(self, amount: int) -> None:
        if not self.valid_discount(amount, self._price):
            raise ValueError("invalid discount")
        self._price -= amount

    @property
    def price(self) -> int:
        return self._price

    @property
    def label(self) -> str:
        return self._label


def main() -> None:
    local = Ticket.standard("Local")
    express = Ticket("Express", 24)
    local.apply_discount(3)
    print(local.label, Ticket.currency, local.price)
    print(express.label, Ticket.currency, express.price)


if __name__ == "__main__":
    main()

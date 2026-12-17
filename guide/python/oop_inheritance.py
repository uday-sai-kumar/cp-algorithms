class Notice:
    def __init__(self, text: str) -> None:
        self._text = text

    def render(self) -> str:
        return self._text


class UrgentNotice(Notice):
    def render(self) -> str:
        return "URGENT " + super().render()


def print_notice(notice: Notice) -> None:
    print(notice.render())


def main() -> None:
    print_notice(Notice("Door open"))
    print_notice(UrgentNotice("Door open"))


if __name__ == "__main__":
    main()

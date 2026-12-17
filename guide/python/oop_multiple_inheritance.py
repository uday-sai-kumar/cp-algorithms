class Common:
    def __init__(self, *, start: str) -> None:
        self.text = start


class Checked(Common):
    def __init__(self, **kwargs: str) -> None:
        super().__init__(**kwargs)
        self.text += "+check"


class Logged(Common):
    def __init__(self, **kwargs: str) -> None:
        super().__init__(**kwargs)
        self.text += "+log"


class Job(Logged, Checked):
    pass


def main() -> None:
    print(Job(start="job").text)


if __name__ == "__main__":
    main()

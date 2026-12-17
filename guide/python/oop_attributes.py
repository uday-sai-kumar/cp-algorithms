class Percentage:
    def __set_name__(self, owner: type, name: str) -> None:
        self._storage_name = "_" + name

    def __get__(self, instance, owner=None):
        if instance is None:
            return self
        return getattr(instance, self._storage_name)

    def __set__(self, instance, value: int) -> None:
        if not 0 <= value <= 100:
            raise ValueError("percentage")
        setattr(instance, self._storage_name, value)


class Progress:
    downloaded = Percentage()
    verified = Percentage()

    def __init__(self, downloaded: int, verified: int) -> None:
        self.downloaded = downloaded
        self.verified = verified


def main() -> None:
    progress = Progress(60, 40)
    progress.verified = 55
    try:
        progress.downloaded = 120
    except ValueError:
        print("rejected")
    print(progress.downloaded, progress.verified)


if __name__ == "__main__":
    main()

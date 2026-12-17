from tempfile import TemporaryFile


def main() -> None:
    with TemporaryFile(mode="w+b") as owner:
        borrowed = owner
        borrowed.write(b"OK")
        borrowed.seek(0)
        print("read", borrowed.read(2).decode("ascii"))
    assert owner.closed
    print("closed")


if __name__ == "__main__":
    main()

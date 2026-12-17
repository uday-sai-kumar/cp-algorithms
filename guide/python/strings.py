def main() -> None:
    text = "north|east|south"
    first = text.find("|")
    if first < 0:
        raise ValueError("missing separator")
    second = text.find("|", first + 1)
    if second < 0:
        raise ValueError("missing separator")

    # Python slicing takes the start and exclusive stop offsets.
    middle = text[first + 1:second]
    fields = (text[:first], middle, text[second + 1:])
    joined = " / ".join(fields)

    south = text.find("south")
    has_west = "west" in text
    print(f"middle={middle}")
    print(f"south_at={south}")
    print(f"west_present={'yes' if has_west else 'no'}")
    print(f"joined={joined}")


if __name__ == "__main__":
    main()

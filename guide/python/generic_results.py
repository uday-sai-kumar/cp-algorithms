from dataclasses import dataclass


@dataclass(frozen=True)
class ParseError:
    message: str


def lookup(key: str) -> int | None:
    return 0 if key == "blue" else None


def parse_score(text: str) -> int | ParseError:
    if not (1 <= len(text) <= 3 and text.isascii() and text.isdecimal()):
        return ParseError("invalid score")
    score = int(text)
    if score > 100:
        return ParseError("invalid score")
    return score


def print_score(text: str) -> None:
    result = parse_score(text)
    if isinstance(result, ParseError):
        print(result.message)
    else:
        print(f"score={result}")


def main() -> None:
    for key in ("blue", "red"):
        value = lookup(key)
        print(f"{key}={-1 if value is None else value}")
    print_score("42")
    print_score("101")


if __name__ == "__main__":
    main()

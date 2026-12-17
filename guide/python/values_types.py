def main() -> None:
    token = "-19"
    parsed = int(token)

    measurement = -3.75
    truncated = int(measurement)
    message = "score"
    print(message, parsed)
    print("truncated", truncated)
    print("letters", len(message))


if __name__ == "__main__":
    main()

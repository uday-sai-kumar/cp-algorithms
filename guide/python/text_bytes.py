def main() -> None:
    text = "caf\u00E9"
    encoded = text.encode("utf-8")
    print("code points", len(text))
    print("UTF-8 bytes", len(encoded))
    print("hex", *(f"{byte:02x}" for byte in encoded))


if __name__ == "__main__":
    main()

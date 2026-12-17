from array import array


if __name__ == "__main__":
    source = array("i", [1, 2, 3])
    snapshot = source[:]
    with memoryview(source) as borrowed:
        borrowed[1] = 9
    print(f"source={source[1]}")
    print(f"snapshot={snapshot[1]}")

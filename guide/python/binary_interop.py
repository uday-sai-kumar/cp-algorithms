import struct


if __name__ == "__main__":
    record = struct.pack(">IH", 0x12345678, 42)
    print(record.hex())

import struct, sys

FLASH_BASE = 0x10000000
FAMILY_RP2040 = 0xE48BFF56

data = open(sys.argv[1], "rb").read()
chunks = [data[i:i+256] for i in range(0, len(data), 256)]

with open(sys.argv[2], "wb") as f:
    for n, chunk in enumerate(chunks):
        chunk = chunk.ljust(256, b"\x00")
        header = struct.pack("<8I",
            0x0A324655, 0x9E5D5157,        # magic start
            0x00002000,                    # flags: family ID present
            FLASH_BASE + n * 256,          # target address
            256,                           # payload size
            n, len(chunks),                # block number, total blocks
            FAMILY_RP2040)
        f.write(header + chunk.ljust(476, b"\x00") + struct.pack("<I", 0x0AB16F30))
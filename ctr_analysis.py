import re, sys

lines = open(sys.argv[1]).readlines()

# Extract 0x33 detailedPosition frames and their seq field
print("=== 0x33 detailedPosition frames: seq field ===")
for line in lines:
    m = re.search(r"FRAME origF (\d+) S>C len=(\d+) ([0-9a-f]+)", line)
    if not m: continue
    fnum = int(m.group(1))
    ln = int(m.group(2))
    b = bytes.fromhex(m.group(3))
    if len(b) < 10: continue
    if b[0] == 0x9c and b[1] == 0x01 and b[6] == 0x33:
        # fr022: len=44, 9c01 65097995 33 02 00000000 c0c54400 00803f00 0097c300 00000000 00000000 04000000 00000001 01
        # layout: [9c][01][key4][33][02][00000000][c0c54400][00803f00][0097c300][00000000][00000000][04000000][00000001][01]
        # = 1+1+4+1+1+4+4+4+4+4+4+4+4+1 = 41 bytes. But len=44. 3 extra.
        # Actually: [9c 01][key 4B][33][02][4B pad][12B pos(3xf32)][4B yaw][4B ?][4B seq][4B ?][1B]
        # Let me just try: seq = u32 LE at b[-9:-5] (before [00 00 00 01][01])
        seq = int.from_bytes(b[-9:-5], "little") if len(b) >= 9 else -1
        print(f"  fr{fnum:3d} len={ln} seq(b[-9:-5])={seq} tail={b[-9:].hex()}")

print()
print("=== 0xed shapeshift frame ===")
for line in lines:
    m = re.search(r"FRAME origF (\d+) S>C len=(\d+) ([0-9a-f]+)", line)
    if not m: continue
    fnum = int(m.group(1))
    b = bytes.fromhex(m.group(3))
    if len(b) < 10: continue
    if b[0] == 0x9c and b[1] == 0x01 and b[6] == 0xed:
        print(f"  fr{fnum:3d} len={len(b)} hex={b.hex()}")
        # fr023: 9c0165097995ed000c020000000200000000000000050000000000000101
        # = [9c][01][65 09 79 95][ed][00][0c][02][00 00 00][02][00 00 00][00][05 00 00 00][00 00 00][01][01]
        # Hmm, let me parse byte by byte
        print(f"         bytes: {' '.join(f'{x:02x}' for x in b)}")

print()
print("=== 0xe7 entity-count frame (fr680) ===")
for line in lines:
    m = re.search(r"FRAME origF (\d+) S>C len=(\d+) ([0-9a-f]+)", line)
    if not m: continue
    fnum = int(m.group(1))
    b = bytes.fromhex(m.group(3))
    if len(b) < 10: continue
    if b[0] == 0x9c and b[1] == 0x01 and b[6] == 0xe7:
        print(f"  fr{fnum:3d} len={len(b)} hex={b.hex()}")
        # fr680: 9c0165097995e70006020000000100910200000000000101
        # = [9c][01][65 09 79 95][e7][00][06][02][00 00 00][01 00][91 02 00 00][00 00 00][01][01]
        # entID = 0x0291 = 657. n = 0x0001 = 1.
        # The Go code says entID = chanseq. chanseq at fr680 = ?
        # counter: 9801(0),9801(1),9801(2),9c01-ack(3), then storm frames...
        # storm: fr022-fr678 = 657 frames (0x33,0xed,0x0c,0x0a alternating)
        # counter at fr680 = 3 + 657 = 660? But entID=657.
        # Wait, fr011-fr021 are non-channel frames (0006,0080,0082,0081,0005,0006,0008,0008,0007,0080)
        # These dont consume channel counter. So:
        # fr005(9801,c=0), fr006(9801,c=1), fr008(9801,c=2), fr010(9c01-ack,c=3)
        # fr022-fr678: storm. How many? fr022 to fr678 = 657 frames. But some are 0006/0080/etc mixed in?
        # No, fr022-fr678 are ALL 9c01 channel frames (0x33,0xed,0x0c,0x0a).
        # So counter at fr678 = 3 + 657 = 660.
        # fr679(9801,c=661), fr680(9c01-e7,c=662). entID=657 != 662.
        # Hmm, entID=657=0x291. Maybe entID is NOT the counter.
        # The Go code comment says "entID = the frame own 0-based channel seq (fr680-685: ent==chanseq 657..662 byte-exact)"
        # But 657 != 662. Let me recount.
        pass

print()
print("=== All 9c01 ieId=0x03 (first ack) and 0x98 (select ack) ===")
for line in lines:
    m = re.search(r"FRAME origF (\d+) S>C len=(\d+) ([0-9a-f]+)", line)
    if not m: continue
    fnum = int(m.group(1))
    b = bytes.fromhex(m.group(3))
    if len(b) < 7: continue
    if b[0] == 0x9c and b[1] == 0x01 and b[6] in (0x03, 0x98):
        print(f"  fr{fnum:3d} ieId=0x{b[6]:02x} ({b[6]}) len={len(b)}")

print()
print("=== Count all S>C 9c01/9801 frames ===")
c9c = 0
c98 = 0
for line in lines:
    m = re.search(r"FRAME origF (\d+) S>C len=\d+ ([0-9a-f]+)", line)
    if not m: continue
    b = bytes.fromhex(m.group(2))
    if len(b) < 2: continue
    if b[0] == 0x9c and b[1] == 0x01: c9c += 1
    if b[0] == 0x98 and b[1] == 0x01: c98 += 1
print(f"  9c01 count={c9c}  9801 count={c98}  total={c9c+c98}")
print(f"  If counter starts at 0 and increments per frame: last counter = {c9c+c98-1}")
print(f"  origF select ack ieId=0x98=152. 152 = {c9c+c98-1}? No, 152 != {c9c+c98-1}")
print(f"  But select ack is fr688, not the last frame. Frames after fr688: fr689-697 = 9 frames.")
print(f"  So counter at fr688 = {c9c+c98-1} - 9 = {c9c+c98-10}")

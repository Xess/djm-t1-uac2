#!/usr/bin/env python3
"""DJM-T1 DJMT1MAIN.UPD pack/unpack.
Format (verified against v3.00): 32-byte ASCII header ("DJM-T1 MAIN     " + "Ver3.00         "),
1 MiB raw big-endian SH-2A flash image (CS0, offset 0 = reset vectors), then a 2-byte
CRC-16/XMODEM (poly 0x1021, init 0x0000, no reflection) over header+image, stored little-endian.
usage: upd.py unpack in.UPD out.bin | upd.py pack in.bin out.UPD [version_string]"""
import sys, struct
def crc16_xmodem(data, crc=0):
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return crc
def unpack(upd):
    assert len(upd) == 0x20 + 0x100000 + 2, hex(len(upd))
    hdr, img, tail = upd[:0x20], upd[0x20:0x100020], upd[0x100020:]
    stored = struct.unpack('<H', tail)[0]; calc = crc16_xmodem(hdr + img)
    return hdr, img, stored, calc
def pack(hdr, img):
    assert len(hdr) == 0x20 and len(img) == 0x100000
    return hdr + img + struct.pack('<H', crc16_xmodem(hdr + img))
if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'unpack':
        hdr, img, s, c = unpack(open(sys.argv[2], 'rb').read())
        print('header:', hdr.decode('ascii', 'replace'), 'stored crc %04x calc %04x %s' % (s, c, 'OK' if s == c else 'MISMATCH'))
        open(sys.argv[3], 'wb').write(img)
    elif cmd == 'pack':
        img = open(sys.argv[2], 'rb').read()
        ver = sys.argv[4] if len(sys.argv) > 4 else 'Ver3.00'
        hdr = b'DJM-T1 MAIN     ' + ver.encode().ljust(16)
        open(sys.argv[3], 'wb').write(pack(hdr, img))

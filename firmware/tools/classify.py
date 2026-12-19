#!/usr/bin/env python3
"""Offline re-implementation of the DJM-T1 emergency updater's image classifier
(FUN_0c02eb9c, emergency v3.00) plus the flash plan it selects.
Usage: classify.py <file.UPD | raw 1MiB .bin>
Returns 0xF1/0xF5 -> PROGRAM (FUN_0c021f2a: erase 0x40000-0xF7FFF, program 0x40000-0xEFFFF)
        0xF2      -> FULLROM (FUN_0c022088: chip erase, program 0x00000-0xFFFFF)
        0xFF      -> rejected (device reports error 0xE3)"""
import sys, struct
REF_HDR = bytes.fromhex('20000800fff90000' '00000000' 'fff90000')   # emerg 0x0C0303D0
EMERG = b'i am emergency program :D'                                 # 0x0C0303E0
MIDP  = b'i am djmMID program :P'                                    # 0x0C0303FC
VERREF = b'DJMMIDversion=3.00'                                       # 0x0C030414
VERTAG = b'DJMMIDversion'                                            # 0x0C030428
FOOT  = b'DJMMIDFootPrint'                                           # 0x0C030438
def u32(b, o): return struct.unpack('>I', b[o:o+4])[0]
def classify(img):
    assert len(img) == 0x100000
    s3c = 0xF0
    for i in range(4):
        if i != 2 and img[i*4:i*4+4] != REF_HDR[i*4:i*4+4]: s3c = 0xFF; break
    s38 = 0xF0 if img[0x5800:0x5800+len(EMERG)] == EMERG else 0xFF
    s34 = 0xF1 if u32(img, 0x3FFFC) == 0x20110422 else 0xF0
    s30 = 0xF0 if img[0x40800:0x40800+len(MIDP)] == MIDP else 0xFF
    v14, ver = 0xFF, 0
    if img[0xEF000:0xEF00D] == VERTAG:
        v14 = 0xF0; ref = VERREF[13:] + b'\0'
        for k, ch in enumerate(img[0xEF00D:0xEF00D+87]):
            if ch == 0: break
            if 0x30 <= ch <= 0x39: ver = ver*10 + ch - 0x30
            if k >= len(ref) or ch != ref[k]: v14 = 0xF1
        if v14 != 0xF1: v14 = 0xF5
    s2c = 0xF0 if u32(img, 0xEFFFC) == 0x19450806 else 0xFF
    v13, fver = (0xF0, 0) if img[0xFC000:0xFC00D] == VERTAG else (0xFF, 0)
    if v13 != 0xFF:
        for ch in img[0xFC00D:0xFC00D+87]:
            if ch == 0: break
            if 0x30 <= ch <= 0x39: fver = fver*10 + ch - 0x30
    s28 = 0xF0 if img[0xFFFF0:0xFFFF0+len(FOOT)] == FOOT else 0xFF
    detail = dict(hdr=s3c, emerg_str=s38, boot_stamp_20110422=s34, main_str=s30,
                  ver_block=v14, ver=ver, endstamp_19450806=s2c, fc000_ver=v13, footprint=s28)
    if s3c == 0xFF: return 0xFF, detail
    if v13 == 0xFF or s28 == 0xFF:
        if s38 != 0xFF and v14 != 0xFF and s2c != 0xFF and s30 != 0xFF and ver != 0:
            r = 0xF2
            if s34 == 0xF1: r = 0xF5 if v14 == 0xF5 else 0xF1
            tag = img[0xFFFF0:0xFFFF7]
            if tag == b'FULLROM': return 0xF2, detail
            if tag == b'PROGRAM': return 0xF1, detail
            return r, detail
        return 0xFF, detail
    return (0xF2 if 0 < fver < 10 else 0xFF), detail
PLAN = {0xF1: 'PROGRAM: erase 0x40000-0xF7FFF, program+verify 0x40000-0xEFFFF (boot/emergency untouched)',
        0xF5: 'PROGRAM (same version tag): erase 0x40000-0xF7FFF, program+verify 0x40000-0xEFFFF (boot/emergency untouched)',
        0xF2: 'FULLROM: CHIP ERASE + program 0x00000-0xFFFFF  *** DANGEROUS ***',
        0xFF: 'REJECTED (device error 0xE3, nothing erased)'}
if __name__ == '__main__':
    d = open(sys.argv[1], 'rb').read()
    img = d[0x20:0x100020] if len(d) == 0x100022 else d
    r, det = classify(img)
    print(f'{sys.argv[1]}: class 0x{r:02X} -> {PLAN[r]}')
    print('  checks:', ', '.join(f'{k}={v:#x}' if isinstance(v,int) and k!='ver' else f'{k}={v}' for k,v in det.items()))
    sys.exit(0 if r in (0xF1, 0xF5) else 1)

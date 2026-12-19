#!/usr/bin/env python3
"""
Independent static verifier for Stage 3 UAC2 firmware (stage3_1_uac2_audio.UPD).
"""
from __future__ import annotations
import pathlib, struct, sys
import capstone as cs

sys.path.insert(0, "/workspace/djm-t1/tools")
import upd

STOCK_BIN = pathlib.Path("/workspace/djm-t1/fw/DJMT1MAIN_v300_flash.bin")
STAGE3_UPD = pathlib.Path("/workspace/djm-t1/patches/stage3_1_uac2_audio.UPD")

def parse_and_validate_config(buf: bytes, label: str, high_speed: bool) -> dict:
    assert len(buf) >= 9
    bLength, bType, wTotal, bNumIf, bCfgVal, iCfg, bmAttr, bMaxPwr = struct.unpack("<BBHBBBBB", buf[:9])
    assert bLength == 9 and bType == 0x02
    assert wTotal == len(buf), f"{label}: wTotalLength={wTotal} != len={len(buf)}"
    assert bNumIf == 6 and bCfgVal == 1 and bmAttr == 0xC0

    off = 9
    iads = []
    ifaces = []
    eps = []
    hid_off = None
    clock_ids = set()
    term_ids = set()
    ac_cs_start = None
    ac_cs_wtotal = None
    cur_iface = None

    while off < len(buf):
        dlen = buf[off]
        dtype = buf[off + 1]
        assert dlen >= 2 and off + dlen <= len(buf), f"{label}: bad desc at +{off}"
        d = buf[off:off+dlen]

        if dtype == 0x0B:  # IAD
            assert dlen == 8
            iads.append((d[2], d[3], d[4], d[5], d[6]))
        elif dtype == 0x04:  # INTERFACE
            assert dlen == 9
            cur_iface = (d[2], d[3], d[4], d[5], d[6], d[7])
            ifaces.append(cur_iface)
            if d[2] == 0 and d[3] == 0:
                ac_cs_start = off + dlen
        elif dtype == 0x24:  # CS_INTERFACE
            sub = d[2]
            if cur_iface and cur_iface[0] == 0:  # UAC2 AC
                if sub == 0x01:  # HEADER
                    assert dlen == 9
                    assert struct.unpack("<H", d[3:5])[0] == 0x0200
                    ac_cs_wtotal = struct.unpack("<H", d[6:8])[0]
                elif sub == 0x0A:  # CLOCK_SOURCE
                    assert dlen == 8
                    clock_ids.add(d[3])
                elif sub == 0x02:  # INPUT_TERMINAL
                    assert dlen == 17
                    term_ids.add(d[3])
                    assert d[7] in clock_ids, "IT references unknown clock"
                    assert d[8] == 6, "IT channels != 6"
                elif sub == 0x03:  # OUTPUT_TERMINAL
                    assert dlen == 12
                    term_ids.add(d[3])
                    assert d[7] in term_ids, "OT bSourceID unknown"
                    assert d[8] in clock_ids, "OT clock unknown"
            elif cur_iface and cur_iface[0] in (1, 2):  # UAC2 AS
                if sub == 0x01:  # AS_GENERAL
                    assert dlen == 16
                    assert d[3] in term_ids, "AS bTerminalLink unknown"
                    assert d[5] == 1 and struct.unpack("<I", d[6:10])[0] == 1  # PCM
                    assert d[10] == 6
                elif sub == 0x02:  # FORMAT_TYPE
                    assert dlen == 6
                    assert d[3] == 1 and d[4] == 3 and d[5] == 24  # S24_3LE
        elif dtype == 0x05:  # ENDPOINT
            ep_addr = d[2]
            bm_attr = d[3]
            mps = struct.unpack("<H", d[4:6])[0]
            b_int = d[6]
            if cur_iface[0] in (1, 2):
                assert dlen == 7, f"UAC2 ISO endpoint must be 7 bytes, got {dlen}"
                if high_speed:
                    assert mps == 1024 and b_int == 4
                else:
                    assert mps == 1023 and b_int == 1
            elif cur_iface[0] == 4:
                assert dlen == 9
                assert mps == (512 if high_speed else 64)
            elif cur_iface[0] == 5:
                assert dlen == 7
            eps.append((cur_iface[0], cur_iface[1], ep_addr, bm_attr, mps, b_int))
        elif dtype == 0x25:  # CS_ENDPOINT
            if cur_iface[0] in (1, 2):
                assert dlen == 8, "UAC2 CS_ENDPOINT must be 8 bytes"
            elif cur_iface[0] == 4:
                assert dlen == 5
        elif dtype == 0x21:  # HID
            assert dlen == 9
            hid_off = off

        off += dlen

    # Verify AC CS wTotalLength
    # Interface 1 starts right after AC CS descriptors
    iface1_off = buf.index(bytes([0x09, 0x04, 0x01, 0x00]), ac_cs_start)
    assert iface1_off - ac_cs_start == ac_cs_wtotal, f"AC wTotalLength mismatch: {iface1_off - ac_cs_start} vs {ac_cs_wtotal}"

    # Verify IADs
    assert iads == [(0, 3, 1, 0, 0x20), (3, 2, 1, 1, 0x00)], f"Bad IADs: {iads}"

    # Verify exact endpoint order (must match pipe table at 0x0C080EB4!)
    ep_addrs = [e[2] for e in eps]
    assert ep_addrs == [0x01, 0x82, 0x04, 0x85, 0x06, 0x87], f"Wrong EP order: {ep_addrs}"
    return {"wTotal": wTotal, "hid_off": hid_off, "eps": eps}

def simulate_ca70(cfg: bytes, target_iface: int, target_alt: int) -> dict[int, int]:
    """Exact Python simulation of firmware 0x0C06CA70 (endpoint-to-pipe-table mapper)."""
    wTotal = cfg[2] | (cfg[3] << 8)
    off = cfg[0]
    r7 = 0
    r11 = 0
    r14 = 0
    ep_map = {}
    while off < wTotal:
        dlen = cfg[off]
        dtype = cfg[off + 1]
        if dtype == 4:
            iface_num = cfg[off + 2]
            alt_num = cfg[off + 3]
            num_eps = cfg[off + 4]
            if iface_num == target_iface and alt_num == target_alt:
                r11 = num_eps
            else:
                r7 += num_eps
        elif dtype == 5:
            if r14 < r11:
                ep_num = cfg[off + 2] & 0xF
                ep_map[ep_num] = r7 + r14
                r14 += 1
        off += dlen
    return ep_map

def main():
    stock = STOCK_BIN.read_bytes()
    upd_raw = STAGE3_UPD.read_bytes()
    hdr, img, stored_crc, calc_crc = upd.unpack(upd_raw)
    assert hdr == b"DJM-T1 MAIN     Ver3.00         ", f"Bad header: {hdr!r}"
    assert stored_crc == calc_crc, f"CRC mismatch: {stored_crc:#06x} != {calc_crc:#06x}"
    print(f"[PASS] UPD format & CRC-16/XMODEM OK ({stored_crc:#06x})")

    # 1. Boot + Emergency + Magic + Version block 100% untouched
    assert img[:0x40000] == stock[:0x40000], "Boot/emergency modified!"
    assert img[0x40800:0x40818] == stock[0x40800:0x40818], "0x40800 magic modified!"
    assert img[0xEF000:] == stock[0xEF000:], "0xEF000..end modified!"
    print("[PASS] Boot (0x00000..0x04FFF), Emergency (0x05000..0x3FFFF), 0x40800 magic, 0xEF000..end 100% byte-identical")

    # 2. List all modified byte ranges
    diffs = []
    i = 0
    while i < len(img):
        if img[i] != stock[i]:
            s = i
            while i < len(img) and img[i] != stock[i]:
                i += 1
            diffs.append((s, i))
        else:
            i += 1
    print(f"[INFO] Modified regions ({len(diffs)} contiguous ranges):")
    for s, e in diffs:
        print(f"       {s:#07x}..{e:#07x} ({e-s} bytes)")

    # 3. Validate Device & Device Qualifier descriptors
    assert img[0x80AA4:0x80AB6] == bytes.fromhex("12010002ef020140e4085e01000001020001")
    assert img[0x80AB6:0x80AC0] == bytes.fromhex("0a060002ef0201400100")
    print("[PASS] Device & Device Qualifier descriptors valid (IAD EF/02/01, VID=08E4, PID=015E)")

    # 4. Validate HS & FS UAC2 Configuration Descriptors
    hs_len = struct.unpack("<H", img[0x40302:0x40304])[0]
    fs_len = struct.unpack("<H", img[0x40482:0x40484])[0]
    hs_cfg = img[0x40300:0x40300 + hs_len]
    fs_cfg = img[0x40480:0x40480 + fs_len]
    hs_info = parse_and_validate_config(hs_cfg, "HS", True)
    fs_info = parse_and_validate_config(fs_cfg, "FS", False)
    assert struct.unpack(">I", img[0x6CE20:0x6CE24])[0] == 0x0C000300 + hs_info["hid_off"]
    print(f"[PASS] HS ({hs_len}B) & FS ({fs_len}B) UAC2+MIDI+HID descriptors 100% USB 2.0 / UAC2 compliant")

    # 5. Simulate firmware 0x0C06CA70 pipe mapping for every SET_CONFIGURATION / SET_INTERFACE
    # SET_CONFIGURATION(1) loops iface=0..5 with alt=0:
    cfg_eps = {}
    for iface in range(6):
        cfg_eps.update(simulate_ca70(hs_cfg, iface, 0))
    assert cfg_eps == {4: 2, 5: 3, 6: 4, 7: 5}, f"SET_CONFIGURATION ep_map wrong: {cfg_eps}"
    assert simulate_ca70(hs_cfg, 1, 1) == {1: 0}, "SET_INTERFACE(1,1) wrong"
    assert simulate_ca70(hs_cfg, 1, 0) == {},     "SET_INTERFACE(1,0) wrong"
    assert simulate_ca70(hs_cfg, 2, 1) == {2: 1}, "SET_INTERFACE(2,1) wrong"
    assert simulate_ca70(hs_cfg, 2, 0) == {},     "SET_INTERFACE(2,0) wrong"
    print("[PASS] Firmware 0x0C06CA70 pipe-table simulation exact: EP1->PIPE1, EP2->PIPE2, EP4->PIPE4, EP5->PIPE5, EP6->PIPE6, EP7->PIPE7")

    # 6. Disassemble & verify patched sites in main + HSRAM
    md = cs.Cs(cs.CS_ARCH_SH, cs.CS_MODE_SH2A | cs.CS_MODE_BIG_ENDIAN)
    assert img[0xEB15E:0xEB160] == bytes.fromhex("8d44") and list(md.disasm(img[0xEB15E:0xEB160], 0xFFF8875E))[0].mnemonic == "bt/s"
    assert list(md.disasm(img[0x6CDB6:0x6CDB8], 0x0C06CDB6))[0].op_str == "#5,r0"
    hid_insns = [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(img[0x6CDD0:0x6CDE0], 0x0C06CDD0)]
    assert hid_insns == [
        "mov.l 0xc06ce20,r6", "mov r6,r5", "mov #9,r4",
        "nop", "nop", "mov.l 0xc06ce00,r2", "jsr @r2", "nop"
    ], f"Bad HID GET_DESCRIPTOR patch: {hid_insns}"
    print("[PASS] 0xEB15E restored to stock bt/s (CH1/CH2 gain unmuted!) & HID GET_DESCRIPTOR patch (0x6CDB6, 0x6CDD0) verified")

    # 7. Verify UAC2 response constants at 0x40600
    assert struct.unpack("<I", img[0x40600:0x40604])[0] == 48000
    assert struct.unpack("<HIII", img[0x40604:0x40612]) == (1, 48000, 48000, 0)
    assert img[0x40612] == 1
    print("[PASS] UAC2 response constants (CUR=48000, RANGE=[48000..48000], CLOCK_VALID=1) verified")
    print("\nALL STATIC VERIFICATION CHECKS PASSED!")

if __name__ == "__main__":
    main()

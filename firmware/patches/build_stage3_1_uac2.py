#!/usr/bin/env python3
"""
Stage 3 UAC2 (USB Audio Class 2.0) firmware patch builder & static verifier
for Pioneer DJM-T1 v3.00.

Builds on top of Stage 1 (verified UPD repack) and Stage 2 (verified MIDI ungate
at 0xEB15E: 8D44 -> 0009).

Output:
  - /workspace/djm-t1/fw/DJMT1MAIN_v300_stage3_1_uac2.bin  (1 MiB raw flash image)
  - /workspace/djm-t1/patches/stage3_1_uac2_audio.UPD      (official updater .UPD)

NEVER touches boot (0x00000..0x04FFF) or emergency updater (0x05000..0x3FFFF)
or the image-classifier magic at 0x40800 ("i am djmMID program :P") or 0xEF000.
"""
from __future__ import annotations
import hashlib, pathlib, struct, sys
import capstone as cs

BASE_BIN = pathlib.Path("/workspace/djm-t1/fw/DJMT1MAIN_v300_flash.bin")
OUT_BIN  = pathlib.Path("/workspace/djm-t1/fw/DJMT1MAIN_v300_stage3_1_uac2.bin")
OUT_UPD  = pathlib.Path("/workspace/djm-t1/patches/stage3_1_uac2_audio.UPD")

# SDRAM addresses inside main_stub (flash 0x40000..0x40FFF -> SDRAM 0x0C000000..0x0C000FFF)
# Verified copied by boot_loader @0x20004064 (0x1000 bytes).
# Unused 0xFF region: 0x0C000259..0x0C0007FF.
CAVE_FLASH_BASE = 0x40000
CAVE_VA_BASE    = 0x0C000000

HS_CFG_VA  = 0x0C000300
FS_CFG_VA  = 0x0C000480
DATA_VA    = 0x0C000600
CODE_VA    = 0x0C000620

# Existing firmware functions & globals (verified via Capstone disassembly)
FN_EP0_SEND      = 0x0C06C4A8  # ep0_send(r4=len, r5=ptr)
FN_EP0_RECV      = 0x0C06C4F6  # ep0_recv(r4=len, r5=buf)
FN_EP0_ACK       = 0xFFF81CE4  # usb_set_pid_buf(r4=pipe)
FN_EP0_STALL     = 0xFFF81E20  # usb_set_pid_stall(r4=pipe)
FN_ORIG_W_DATA   = 0x0C06C132  # stock class write-data (UAC1 EP SET_SAMPLING_FREQ)
FN_ORIG_W_DONE   = 0x0C06C18E  # stock class write-done (UAC1 EP SET_SAMPLING_FREQ)
BUF_EP0_OUT      = 0x0C0CFFA4  # stock 4-byte EP0 OUT scratch buffer

# ---------------------------------------------------------------------------
# 1. Build UAC2 + USB-MIDI 1.0 + HID Configuration Descriptors (HS and FS)
# ---------------------------------------------------------------------------
def build_config_descriptor(high_speed: bool) -> tuple[bytes, int]:
    """
    Returns (config_descriptor_bytes, hid_desc_offset).

    Interface layout (6 interfaces total):
      IAD 0: Audio Function (UAC2, 01/00/20), interfaces 0..2:
        Iface 0: Audio Control (01/01/20), Clock Source ID=1 (48 kHz fixed),
                 IT 2 (USB Stream, 6ch) -> OT 3 (Speaker, 6ch),
                 IT 4 (Line In, 6ch)    -> OT 5 (USB Stream, 6ch)
        Iface 1: Audio Streaming OUT (01/02/20)
                 Alt 0: 0 EPs
                 Alt 1: EP 0x01 OUT (ISO Adaptive, S24_3LE 6ch) [ordinal 0 -> PIPE1]
        Iface 2: Audio Streaming IN  (01/02/20)
                 Alt 0: 0 EPs
                 Alt 1: EP 0x82 IN  (ISO Async,    S24_3LE 6ch) [ordinal 1 -> PIPE2]
      IAD 1: MIDI Function (UAC1/MIDI 1.0, 01/01/00), interfaces 3..4:
        Iface 3: Audio Control (01/01/00), CS Header -> baInterfaceNr(1) = 4
        Iface 4: MIDI Streaming (01/03/00), stock jacks +
                 EP 0x04 OUT Bulk [ordinal 2 -> PIPE4]
                 EP 0x85 IN  Bulk [ordinal 3 -> PIPE5]
      Iface 5: HID (03/00/00), stock HID desc (report len 52) +
                 EP 0x06 OUT Int [ordinal 4 -> PIPE6]
                 EP 0x87 IN  Int [ordinal 5 -> PIPE7]
    """
    iso_mps   = 1024 if high_speed else 1023
    iso_int   = 4    if high_speed else 1
    bulk_mps  = 512  if high_speed else 64
    hid_bcd   = 0x0111 if high_speed else 0x0110
    hid_out_i = 5    if high_speed else 1
    hid_in_i  = 4    if high_speed else 1

    # --- Audio Control CS descriptors (Interface 0) ---
    ac_clock = bytes([
        0x08, 0x24, 0x0A,       # bLength=8, CS_INTERFACE, CLOCK_SOURCE
        0x01,                   # bClockID = 1
        0x01,                   # bmAttributes = 0x01 (Internal Fixed Clock)
        0x07,                   # bmControls = freq RW (11), validity RO (01)
        0x00,                   # bAssocTerminal = 0
        0x00,                   # iClockSource = 0
    ])
    # IT 2: USB Streaming -> Mixer (6 ch playback)
    ac_it_usb = bytes([
        0x11, 0x24, 0x02,       # bLength=17, CS_INTERFACE, INPUT_TERMINAL
        0x02,                   # bTerminalID = 2
        0x01, 0x01,             # wTerminalType = 0x0101 (USB Streaming)
        0x00,                   # bAssocTerminal = 0
        0x01,                   # bCSourceID = 1 (Clock Source 1)
        0x06,                   # bNrChannels = 6
        0x00, 0x00, 0x00, 0x00, # bmChannelConfig = 0 (non-spatial)
        0x00,                   # iChannelNames = 0
        0x00, 0x00,             # bmControls = 0
        0x00,                   # iTerminal = 0
    ])
    # OT 3: Mixer Speaker Out (6 ch playback)
    ac_ot_spk = bytes([
        0x0C, 0x24, 0x03,       # bLength=12, CS_INTERFACE, OUTPUT_TERMINAL
        0x03,                   # bTerminalID = 3
        0x01, 0x03,             # wTerminalType = 0x0301 (Speaker)
        0x00,                   # bAssocTerminal = 0
        0x02,                   # bSourceID = 2 (IT 2)
        0x01,                   # bCSourceID = 1 (Clock Source 1)
        0x00, 0x00,             # bmControls = 0
        0x00,                   # iTerminal = 0
    ])
    # IT 4: Mixer Line In (6 ch capture)
    ac_it_line = bytes([
        0x11, 0x24, 0x02,       # bLength=17, CS_INTERFACE, INPUT_TERMINAL
        0x04,                   # bTerminalID = 4
        0x03, 0x06,             # wTerminalType = 0x0603 (Line Connector)
        0x00,                   # bAssocTerminal = 0
        0x01,                   # bCSourceID = 1 (Clock Source 1)
        0x06,                   # bNrChannels = 6
        0x00, 0x00, 0x00, 0x00, # bmChannelConfig = 0 (non-spatial)
        0x00,                   # iChannelNames = 0
        0x00, 0x00,             # bmControls = 0
        0x00,                   # iTerminal = 0
    ])
    # OT 5: USB Streaming Out (6 ch capture)
    ac_ot_usb = bytes([
        0x0C, 0x24, 0x03,       # bLength=12, CS_INTERFACE, OUTPUT_TERMINAL
        0x05,                   # bTerminalID = 5
        0x01, 0x01,             # wTerminalType = 0x0101 (USB Streaming)
        0x00,                   # bAssocTerminal = 0
        0x04,                   # bSourceID = 4 (IT 4)
        0x01,                   # bCSourceID = 1 (Clock Source 1)
        0x00, 0x00,             # bmControls = 0
        0x00,                   # iTerminal = 0
    ])
    ac_cs_body = ac_clock + ac_it_usb + ac_ot_spk + ac_it_line + ac_ot_usb
    ac_total = 9 + len(ac_cs_body)
    ac_header = bytes([
        0x09, 0x24, 0x01,       # bLength=9, CS_INTERFACE, HEADER
        0x00, 0x02,             # bcdADC = 0x0200 (UAC 2.0)
        0x08,                   # bCategory = 0x08 (I/O Box)
        ac_total & 0xFF, (ac_total >> 8) & 0xFF,
        0x00,                   # bmControls = 0
    ])

    body = bytearray()

    # IAD 0: UAC2 Audio Function (interfaces 0, 1, 2)
    body += bytes([
        0x08, 0x0B,             # bLength=8, INTERFACE_ASSOCIATION
        0x00,                   # bFirstInterface = 0
        0x03,                   # bInterfaceCount = 3
        0x01, 0x00, 0x20,       # Audio, Undefined, AF_VERSION_02_00
        0x02,                   # iFunction = 2 ("PIONEER DJM-T1")
    ])

    # Interface 0: Audio Control (UAC2)
    body += bytes([0x09, 0x04, 0x00, 0x00, 0x00, 0x01, 0x01, 0x20, 0x02])
    body += ac_header + ac_cs_body

    # Interface 1: Audio Streaming OUT (Playback)
    # Alt 0 (zero bandwidth)
    body += bytes([0x09, 0x04, 0x01, 0x00, 0x00, 0x01, 0x02, 0x20, 0x00])
    # Alt 1 (6ch 24-bit 3-byte packed PCM)
    body += bytes([0x09, 0x04, 0x01, 0x01, 0x01, 0x01, 0x02, 0x20, 0x00])
    # CS_INTERFACE: AS_GENERAL (16 bytes)
    body += bytes([
        0x10, 0x24, 0x01,       # bLength=16, CS_INTERFACE, AS_GENERAL
        0x02,                   # bTerminalLink = 2 (IT 2: USB Streaming)
        0x00,                   # bmControls = 0
        0x01,                   # bFormatType = FORMAT_TYPE_I
        0x01, 0x00, 0x00, 0x00, # bmFormats = PCM (bit 0)
        0x06,                   # bNrChannels = 6
        0x00, 0x00, 0x00, 0x00, # bmChannelConfig = 0
        0x00,                   # iChannelNames = 0
    ])
    # CS_INTERFACE: FORMAT_TYPE_I (6 bytes)
    body += bytes([
        0x06, 0x24, 0x02,       # bLength=6, CS_INTERFACE, FORMAT_TYPE
        0x01,                   # bFormatType = FORMAT_TYPE_I
        0x03,                   # bSubslotSize = 3 (S24_3LE)
        0x18,                   # bBitResolution = 24
    ])
    # Standard AS Isochronous Audio Data Endpoint (7 bytes in UAC2!)
    # EP 0x01 OUT, Adaptive (0x09 = ISO | Adaptive | Data) -> ordinal 0 -> PIPE1
    body += struct.pack("<BBBBHB", 7, 0x05, 0x01, 0x09, iso_mps, iso_int)
    # CS_ENDPOINT: EP_GENERAL (8 bytes in UAC2!)
    body += bytes([0x08, 0x25, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00])

    # Interface 2: Audio Streaming IN (Capture)
    # Alt 0 (zero bandwidth)
    body += bytes([0x09, 0x04, 0x02, 0x00, 0x00, 0x01, 0x02, 0x20, 0x00])
    # Alt 1 (6ch 24-bit 3-byte packed PCM)
    body += bytes([0x09, 0x04, 0x02, 0x01, 0x01, 0x01, 0x02, 0x20, 0x00])
    # CS_INTERFACE: AS_GENERAL (16 bytes)
    body += bytes([
        0x10, 0x24, 0x01,
        0x05,                   # bTerminalLink = 5 (OT 5: USB Streaming)
        0x00,
        0x01,                   # FORMAT_TYPE_I
        0x01, 0x00, 0x00, 0x00, # PCM
        0x06,                   # 6 channels
        0x00, 0x00, 0x00, 0x00,
        0x00,
    ])
    # CS_INTERFACE: FORMAT_TYPE_I (6 bytes)
    body += bytes([0x06, 0x24, 0x02, 0x01, 0x03, 0x18])
    # Standard AS Isochronous Audio Data Endpoint (7 bytes in UAC2!)
    # EP 0x82 IN, Asynchronous (0x05 = ISO | Async | Data) -> ordinal 1 -> PIPE2
    body += struct.pack("<BBBBHB", 7, 0x05, 0x82, 0x05, iso_mps, iso_int)
    # CS_ENDPOINT: EP_GENERAL (8 bytes in UAC2!)
    body += bytes([0x08, 0x25, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00])

    # IAD 1: USB-MIDI 1.0 Function (interfaces 3, 4)
    body += bytes([
        0x08, 0x0B,             # bLength=8, INTERFACE_ASSOCIATION
        0x03,                   # bFirstInterface = 3
        0x02,                   # bInterfaceCount = 2
        0x01, 0x01, 0x00,       # Audio, AudioControl, UAC1/MIDI 1.0
        0x04,                   # iFunction = 4 ("PIONEER DJM-T1 MIDI")
    ])

    # Interface 3: UAC1 Audio Control for MIDI (verbatim stock structure, baInterfaceNr=4)
    body += bytes([0x09, 0x04, 0x03, 0x00, 0x00, 0x01, 0x01, 0x00, 0x04])
    body += bytes([0x09, 0x24, 0x01, 0x00, 0x01, 0x09, 0x00, 0x01, 0x04])

    # Interface 4: MIDI Streaming (verbatim stock descriptors + EP 0x04/0x85)
    body += bytes([0x09, 0x04, 0x04, 0x00, 0x02, 0x01, 0x03, 0x00, 0x00])
    body += bytes([0x07, 0x24, 0x01, 0x00, 0x01, 0x41, 0x00]) # MS_HEADER (wTotalLength=65)
    body += bytes([0x06, 0x24, 0x02, 0x01, 0x01, 0x00])       # MIDI_IN_JACK Embedded 1
    body += bytes([0x06, 0x24, 0x02, 0x02, 0x02, 0x00])       # MIDI_IN_JACK External 2
    body += bytes([0x09, 0x24, 0x03, 0x02, 0x03, 0x01, 0x01, 0x01, 0x00]) # MIDI_OUT_JACK Ext 3
    body += bytes([0x09, 0x24, 0x03, 0x01, 0x04, 0x01, 0x02, 0x01, 0x00]) # MIDI_OUT_JACK Emb 4
    # EP 0x04 OUT Bulk (9-byte audio/MIDI endpoint) -> ordinal 2 -> PIPE4
    body += struct.pack("<BBBBHBBB", 9, 0x05, 0x04, 0x02, bulk_mps, 0, 0, 0)
    body += bytes([0x05, 0x25, 0x01, 0x01, 0x01])             # MS_GENERAL (jack 1)
    # EP 0x85 IN Bulk (9-byte audio/MIDI endpoint) -> ordinal 3 -> PIPE5
    body += struct.pack("<BBBBHBBB", 9, 0x05, 0x85, 0x02, bulk_mps, 0, 0, 0)
    body += bytes([0x05, 0x25, 0x01, 0x01, 0x04])             # MS_GENERAL (jack 4)

    # Interface 5: HID (verbatim stock structure + EP 0x06/0x87)
    body += bytes([0x09, 0x04, 0x05, 0x00, 0x02, 0x03, 0x00, 0x00, 0x06])
    hid_desc_offset = 9 + len(body)  # offset from start of Config Descriptor!
    body += struct.pack("<BBHBBBH", 9, 0x21, hid_bcd, 0x00, 0x01, 0x22, 52)
    # EP 0x06 OUT Int (32B) -> ordinal 4 -> PIPE6
    body += struct.pack("<BBBBHB", 7, 0x05, 0x06, 0x03, 32, hid_out_i)
    # EP 0x87 IN  Int (16B) -> ordinal 5 -> PIPE7
    body += struct.pack("<BBBBHB", 7, 0x05, 0x87, 0x03, 16, hid_in_i)

    wTotalLength = 9 + len(body)
    cfg_hdr = struct.pack("<BBHBBBBB",
        9, 0x02, wTotalLength,
        6,      # bNumInterfaces = 6 (0..5)
        1,      # bConfigurationValue = 1
        0,      # iConfiguration = 0
        0xC0,   # bmAttributes = Self-powered
        0,      # bMaxPower = 0
    )
    return bytes(cfg_hdr + body), hid_desc_offset


# ---------------------------------------------------------------------------
# 2. Mini SH-2A Assembler (big-endian) with labels + literal pool
# ---------------------------------------------------------------------------
class SH2AAsm:
    def __init__(self, base_va: int):
        self.base = base_va
        self.buf = bytearray()
        self.labels: dict[str, int] = {}
        self.fixups: list[tuple[int, str, str]] = []  # (offset, kind, target)
        self.pool: list[tuple[str, int]] = []
        self.pool_map: dict[int, str] = {}

    @property
    def pc(self) -> int:
        return self.base + len(self.buf)

    def label(self, name: str):
        assert name not in self.labels, f"duplicate label {name}"
        self.labels[name] = self.pc

    def w16(self, val: int):
        self.buf += struct.pack(">H", val & 0xFFFF)

    def w32(self, val: int):
        self.buf += struct.pack(">I", val & 0xFFFFFFFF)

    def align4(self):
        if len(self.buf) & 2:
            self.w16(0x0009)  # nop

    def lit32(self, val: int) -> str:
        val &= 0xFFFFFFFF
        if val not in self.pool_map:
            name = f"__L_{len(self.pool)}"
            self.pool_map[val] = name
            self.pool.append((name, val))
        return self.pool_map[val]

    # Instructions
    def nop(self): self.w16(0x0009)
    def rts_n(self): self.w16(0x006B)
    def rts(self): self.w16(0x000B)
    def mov_imm(self, imm: int, rn: int):
        assert -128 <= imm <= 127
        self.w16(0xE000 | (rn << 8) | (imm & 0xFF))
    def mov_reg(self, rm: int, rn: int):
        self.w16(0x6003 | (rn << 8) | (rm << 4))
    def extu_b(self, rm: int, rn: int):
        self.w16(0x600C | (rn << 8) | (rm << 4))
    def extu_w(self, rm: int, rn: int):
        self.w16(0x600D | (rn << 8) | (rm << 4))
    def cmp_eq_imm(self, imm: int):
        assert -128 <= imm <= 127
        self.w16(0x8800 | (imm & 0xFF))
    def cmp_eq(self, rm: int, rn: int):
        self.w16(0x3000 | (rn << 8) | (rm << 4))
    def cmp_hs(self, rm: int, rn: int):
        # T = 1 if rn >= rm (unsigned)
        self.w16(0x3002 | (rn << 8) | (rm << 4))
    def cmp_hi(self, rm: int, rn: int):
        # T = 1 if rn > rm (unsigned)
        self.w16(0x3006 | (rn << 8) | (rm << 4))
    def shll8(self, rn: int): self.w16(0x4018 | (rn << 8))
    def or_reg(self, rm: int, rn: int): self.w16(0x200B | (rn << 8) | (rm << 4))
    def jmp(self, rn: int): self.w16(0x402B | (rn << 8))
    def jsr(self, rn: int): self.w16(0x400B | (rn << 8))
    def mov_l_disp_r15_load(self, disp_bytes: int, rn: int):
        assert disp_bytes % 4 == 0 and 0 <= disp_bytes // 4 <= 15
        self.w16(0x5000 | (rn << 8) | (15 << 4) | (disp_bytes // 4))
    def mov_b_disp_load_r0(self, disp: int, rm: int):
        assert 0 <= disp <= 15
        self.w16(0x8400 | (rm << 4) | disp)
    def mov_l_pc(self, target_label: str, rn: int):
        self.fixups.append((len(self.buf), "movl_pc", target_label))
        self.w16(0xD000 | (rn << 8))
    def mov_l_const(self, val: int, rn: int):
        self.mov_l_pc(self.lit32(val), rn)
    def bt(self, lbl: str):
        self.fixups.append((len(self.buf), "br8", lbl))
        self.w16(0x8900)
    def bf(self, lbl: str):
        self.fixups.append((len(self.buf), "br8", lbl))
        self.w16(0x8B00)
    def bra(self, lbl: str):
        self.fixups.append((len(self.buf), "br12", lbl))
        self.w16(0xA000)

    def emit_pool(self):
        self.align4()
        for name, val in self.pool:
            self.label(name)
            self.w32(val)

    def finalize(self) -> bytes:
        for off, kind, target in self.fixups:
            assert target in self.labels, f"undefined label {target}"
            pc = self.base + off
            tva = self.labels[target]
            if kind == "movl_pc":
                base = (pc & ~3) + 4
                disp = tva - base
                assert disp >= 0 and disp % 4 == 0 and disp // 4 <= 255, f"mov.l out of range: {disp}"
                w = struct.unpack(">H", self.buf[off:off+2])[0]
                self.buf[off:off+2] = struct.pack(">H", w | (disp // 4))
            elif kind == "br8":
                disp = (tva - (pc + 4)) // 2
                assert -128 <= disp <= 127, f"br8 out of range: {disp}"
                w = struct.unpack(">H", self.buf[off:off+2])[0]
                self.buf[off:off+2] = struct.pack(">H", w | (disp & 0xFF))
            elif kind == "br12":
                disp = (tva - (pc + 4)) // 2
                assert -2048 <= disp <= 2047, f"br12 out of range: {disp}"
                w = struct.unpack(">H", self.buf[off:off+2])[0]
                self.buf[off:off+2] = struct.pack(">H", w | (disp & 0xFFF))
        return bytes(self.buf)


def build_uac2_code() -> tuple[bytes, dict[str, int]]:
    """
    Assemble the 4 UAC2 EP0 class-request handlers at CODE_VA (0x0C0005A0).
    Calling convention from HSRAM dispatcher (0xFFF82AB6, 2B30, 2BAC, 2D00):
      r4 = bmRequestType (u16)
      r5 = bRequest      (u16)
      r6 = wValue        (u16)
      r7 = wIndex        (u16)
      @(0, r15) = wLength (u32 pushed on stack before jsr!)
    All tail-calls preserve r8..r14, pr, r15 cleanly (zero stack modification!).
    """
    a = SH2AAsm(CODE_VA)

    VA_CUR_FREQ   = DATA_VA + 0x00  # 4 bytes: 80 BB 00 00 (48000 Hz)
    VA_RANGE_FREQ = DATA_VA + 0x04  # 14 bytes: wNumSubRanges=1, 48000..48000, res=0
    VA_CLK_VALID  = DATA_VA + 0x12  # 1 byte: 01

    # --- 1. uac2_class_read (replaces 0x0C06C11A) ---
    # Handles bmRequestType == 0xA1, wIndex == 0x0100 (Clock Source 1 on AC iface 0):
    #   wValue == 0x0100 (CS_SAM_FREQ_CONTROL):
    #     bRequest == 0x01 (CUR):   send 4B @ VA_CUR_FREQ
    #     bRequest == 0x02 (RANGE): send 14B @ VA_RANGE_FREQ
    #   wValue == 0x0200 (CS_CLOCK_VALID_CONTROL):
    #     bRequest == 0x01 (CUR):   send 1B @ VA_CLK_VALID
    # Anything else -> STALL (0xFFF81E20(0)).
    a.label("uac2_class_read")
    a.extu_w(4, 0)                  # r0 = bmRequestType
    a.mov_imm(-95, 1)               # 0xA1 signed = -95
    a.extu_b(1, 1)                  # r1 = 0x00A1
    a.cmp_eq(1, 0)
    a.bf("stall")
    # Check wIndex == 0x0100 (Clock Source ID=1, Iface=0)
    a.extu_w(7, 0)                  # r0 = wIndex
    a.mov_imm(1, 1)
    a.shll8(1)                      # r1 = 0x0100
    a.cmp_eq(1, 0)
    a.bf("stall")
    # Check wValue == 0x0100 (CS_SAM_FREQ_CONTROL)
    a.extu_w(6, 0)                  # r0 = wValue
    a.cmp_eq(1, 0)                  # r1 is still 0x0100
    a.bt("read_sam_freq")
    # Check wValue == 0x0200 (CS_CLOCK_VALID_CONTROL)
    a.mov_imm(2, 1)
    a.shll8(1)                      # r1 = 0x0200
    a.cmp_eq(1, 0)
    a.bf("stall")
    # Must be bRequest == 1 (CUR)
    a.extu_w(5, 0)
    a.cmp_eq_imm(1)
    a.bf("stall")
    a.mov_l_const(VA_CLK_VALID, 5)  # r5 = ptr
    a.mov_imm(1, 4)                 # r4 = max_len = 1
    a.bra("send_min_len")
    a.nop()

    a.label("read_sam_freq")
    a.extu_w(5, 0)                  # r0 = bRequest
    a.cmp_eq_imm(1)                 # CUR?
    a.bt("read_sam_cur")
    a.cmp_eq_imm(2)                 # RANGE?
    a.bf("stall")
    a.mov_l_const(VA_RANGE_FREQ, 5) # r5 = ptr
    a.mov_imm(14, 4)                # r4 = max_len = 14
    a.bra("send_min_len")
    a.nop()

    a.label("read_sam_cur")
    a.mov_l_const(VA_CUR_FREQ, 5)   # r5 = ptr
    a.mov_imm(4, 4)                 # r4 = max_len = 4
    # fall through to send_min_len

    a.label("send_min_len")
    # r4 = descriptor/resp len, r5 = ptr, @(0, r15) = wLength
    a.mov_l_disp_r15_load(0, 1)     # r1 = wLength
    a.extu_w(1, 1)
    a.cmp_hs(4, 1)                  # T = 1 if wLength >= resp_len
    a.bt("do_send")
    a.mov_reg(1, 4)                 # r4 = wLength (smaller)
    a.label("do_send")
    a.mov_l_const(FN_EP0_SEND, 2)
    a.jmp(2)
    a.nop()

    a.label("stall")
    a.mov_l_const(FN_EP0_STALL, 2)
    a.jmp(2)
    a.mov_imm(0, 4)                 # delay slot: r4 = 0 (EP0)

    # --- 2. uac2_class_write_data (replaces 0x0C06C132) ---
    # Handles bmRequestType == 0x21, bRequest == 0x01 (CUR), wValue == 0x0100,
    # wIndex == 0x0100 (Clock Source 1 on AC iface 0), wLength == 4:
    #   receives 4 bytes into BUF_EP0_OUT (0x0C0CFFA4) via FN_EP0_RECV.
    # Otherwise tail-calls FN_ORIG_W_DATA (0x0C06C132) to preserve stock 0x22.
    a.label("uac2_class_write_data")
    a.extu_w(4, 0)
    a.cmp_eq_imm(0x21)
    a.bf("orig_w_data")
    a.extu_w(5, 0)
    a.cmp_eq_imm(1)
    a.bf("stall")
    a.mov_imm(1, 1)
    a.shll8(1)                      # r1 = 0x0100
    a.extu_w(6, 0)
    a.cmp_eq(1, 0)
    a.bf("stall")
    a.extu_w(7, 0)
    a.cmp_eq(1, 0)
    a.bf("stall")
    a.mov_l_disp_r15_load(0, 0)     # r0 = wLength
    a.extu_w(0, 0)
    a.cmp_eq_imm(4)
    a.bf("stall")
    a.mov_imm(4, 4)                 # r4 = 4
    a.mov_l_const(BUF_EP0_OUT, 5)   # r5 = 0x0C0CFFA4
    a.mov_l_const(FN_EP0_RECV, 2)
    a.jmp(2)
    a.nop()

    a.label("orig_w_data")
    a.mov_l_const(FN_ORIG_W_DATA, 2)
    a.jmp(2)
    a.nop()

    # --- 3. uac2_class_write_nodata (replaces 0x0C06C178) ---
    # Same as stock 0x0C06C178, updated for HID interface #5:
    # if bmRequestType == 0x21 and wIndex == 5 -> STALL, else rts/n.
    a.label("uac2_class_write_nodata")
    a.extu_w(4, 0)
    a.cmp_eq_imm(0x21)
    a.bf("nodata_ret")
    a.extu_w(7, 0)
    a.cmp_eq_imm(5)
    a.bt("stall")
    a.label("nodata_ret")
    a.rts_n()

    # --- 4. uac2_class_write_done (replaces 0x0C06C18E) ---
    # Handles completion of 0x21 CUR SET_SAM_FREQ on Clock Source 1:
    # reads 32-bit LE sample rate at BUF_EP0_OUT; if == 48000 (0x0000BB80),
    # calls FN_EP0_ACK(0), else STALL.
    # For non-0x21, tail-calls FN_ORIG_W_DONE (0x0C06C18E).
    a.label("uac2_class_write_done")
    a.extu_w(4, 0)
    a.cmp_eq_imm(0x21)
    a.bf("orig_w_done")
    a.extu_w(5, 0)
    a.cmp_eq_imm(1)
    a.bf("stall")
    a.mov_imm(1, 1)
    a.shll8(1)                      # r1 = 0x0100
    a.extu_w(6, 0)
    a.cmp_eq(1, 0)
    a.bf("stall")
    a.extu_w(7, 0)
    a.cmp_eq(1, 0)
    a.bf("stall")
    # Load 32-bit LE rate from BUF_EP0_OUT (0x0C0CFFA4)
    a.mov_l_const(BUF_EP0_OUT, 4)
    a.mov_b_disp_load_r0(3, 4)      # r0 = b3
    a.extu_b(0, 1)
    a.shll8(1)
    a.mov_b_disp_load_r0(2, 4)      # r0 = b2
    a.extu_b(0, 0)
    a.or_reg(0, 1)
    a.shll8(1)
    a.mov_b_disp_load_r0(1, 4)      # r0 = b1
    a.extu_b(0, 0)
    a.or_reg(0, 1)
    a.shll8(1)
    a.mov_b_disp_load_r0(0, 4)      # r0 = b0
    a.extu_b(0, 0)
    a.or_reg(0, 1)                  # r1 = b0 | (b1<<8) | (b2<<16) | (b3<<24)
    a.mov_l_const(48000, 2)
    a.cmp_eq(2, 1)
    a.bf("stall")
    a.mov_l_const(FN_EP0_ACK, 2)
    a.jmp(2)
    a.mov_imm(0, 4)                 # delay slot: r4 = 0 (EP0)

    a.label("orig_w_done")
    a.mov_l_const(FN_ORIG_W_DONE, 2)
    a.jmp(2)
    a.nop()

    a.emit_pool()
    code = a.finalize()
    return code, a.labels


def main():
    stock = BASE_BIN.read_bytes()
    assert len(stock) == 0x100000
    out = bytearray(stock)

    # 1. Stage 2 MIDI ungate (verified on real hardware!)
    assert out[0xEB15E:0xEB160] == bytes.fromhex("8d44")
    # Keep 0xEB15E = stock 8D44 (bt/s 0xfff887ea) so CH1/CH2 DSP gain is NOT zeroed!

    # 2. Device Descriptor (0x80AA4) and Device Qualifier (0x80AB6): IAD class EF/02/01
    assert out[0x80AA4:0x80AAE] == bytes.fromhex("1201000200000040e408")
    out[0x80AA8:0x80AAB] = bytes([0xEF, 0x02, 0x01])
    assert out[0x80AB6:0x80AC0] == bytes.fromhex("0a060002000000400100")
    out[0x80ABA:0x80ABD] = bytes([0xEF, 0x02, 0x01])

    # 3. Build and place UAC2 HS & FS Config Descriptors in SDRAM cave (0x40300, 0x40440)
    hs_cfg, hs_hid_off = build_config_descriptor(high_speed=True)
    fs_cfg, fs_hid_off = build_config_descriptor(high_speed=False)
    print(f"HS config descriptor: {len(hs_cfg)} bytes (HID desc @ +{hs_hid_off})")
    print(f"FS config descriptor: {len(fs_cfg)} bytes (HID desc @ +{fs_hid_off})")
    assert len(hs_cfg) <= (FS_CFG_VA - HS_CFG_VA), "HS config overlaps FS config"
    assert len(fs_cfg) <= (DATA_VA - FS_CFG_VA),   "FS config overlaps DATA"

    hs_off = CAVE_FLASH_BASE + (HS_CFG_VA - CAVE_VA_BASE)
    fs_off = CAVE_FLASH_BASE + (FS_CFG_VA - CAVE_VA_BASE)
    assert all(b == 0xFF for b in out[hs_off:hs_off + len(hs_cfg)])
    assert all(b == 0xFF for b in out[fs_off:fs_off + len(fs_cfg)])
    out[hs_off:hs_off + len(hs_cfg)] = hs_cfg
    out[fs_off:fs_off + len(fs_cfg)] = fs_cfg

    # 4. Place UAC2 constant response buffers at DATA_VA (0x0C000580)
    uac2_data = (
        struct.pack("<I", 48000) +                       # +0x00: CUR = 48000 (4B)
        struct.pack("<HIII", 1, 48000, 48000, 0) +       # +0x04: RANGE = 1x[48000..48000,0] (14B)
        bytes([0x01, 0x00])                              # +0x12: CLOCK_VALID = 1 (1B + pad)
    )
    assert len(uac2_data) <= (CODE_VA - DATA_VA)
    data_off = CAVE_FLASH_BASE + (DATA_VA - CAVE_VA_BASE)
    assert all(b == 0xFF for b in out[data_off:data_off + len(uac2_data)])
    out[data_off:data_off + len(uac2_data)] = uac2_data

    # 5. Assemble and place SH-2A UAC2 class-request handlers at CODE_VA (0x0C0005A0)
    code_bytes, labels = build_uac2_code()
    code_off = CAVE_FLASH_BASE + (CODE_VA - CAVE_VA_BASE)
    print(f"SH-2A UAC2 code cave: {len(code_bytes)} bytes @ {CODE_VA:#010x}..{CODE_VA+len(code_bytes):#010x}")
    assert CODE_VA + len(code_bytes) <= 0x0C000800, "code cave overlaps 0x40800 magic!"
    assert all(b == 0xFF for b in out[code_off:code_off + len(code_bytes)])
    out[code_off:code_off + len(code_bytes)] = code_bytes

    # 6. Patch speed-dependent config pointers in 0x0C06C6F6 literal pool
    def patch_u32(file_off: int, expect: int, new_val: int, desc: str):
        cur = struct.unpack(">I", out[file_off:file_off+4])[0]
        assert cur == expect, f"{desc} @ {file_off:#x}: got {cur:#x}, expected {expect:#x}"
        out[file_off:file_off+4] = struct.pack(">I", new_val)
        print(f"  patch u32 @ {file_off:#07x}: {expect:#010x} -> {new_val:#010x} ({desc})")

    patch_u32(0x6C7CC, 0x0C080B6A, HS_CFG_VA + 1, "hs_cfg+1 in speed setup")
    patch_u32(0x6C7FC, 0x0C080B69, HS_CFG_VA,     "hs_cfg in speed setup")
    patch_u32(0x6C7E0, 0x0C080AC0, FS_CFG_VA,     "fs_cfg in speed setup")

    # 7. Patch GET_DESCRIPTOR HID interface check (3 -> 5) and HID descriptor ptr
    assert out[0x6CDB6:0x6CDB8] == bytes.fromhex("8803")  # cmp/eq #3, r0
    out[0x6CDB6:0x6CDB8] = bytes.fromhex("8805")          # cmp/eq #5, r0
    print(f"  patch u16 @ 0x06cdb6: 8803 -> 8805 (HID GET_DESCRIPTOR iface 3 -> 5)")

    # At 0x0C06CDD0:
    #   orig: d613 (mov.l 0xc06ce20,r6) 6563 (mov r6,r5) 757f (add #127,r5)
    #         0600 0492 (movu.b @(146,r6),r4) d209 (mov.l 0xc06ce00,r2)
    #         420b (jsr @r2) 7513 (add #19,r5)
    #   new:  d613 (mov.l 0xc06ce20,r6) 6563 (mov r6,r5) e409 (mov #9,r4)
    #         0009 (nop) 0009 (nop) d209 (mov.l 0xc06ce00,r2)
    #         420b (jsr @r2) 0009 (nop)
    orig_hid_seq = bytes.fromhex("d6136563757f046c0092d209420b7513")
    cur_hid_seq = bytes(out[0x6CDD0:0x6CDE0])
    assert cur_hid_seq[:4] == bytes.fromhex("d6136563") and cur_hid_seq[10:] == bytes.fromhex("d209420b7513"), cur_hid_seq.hex()
    new_hid_seq = bytes.fromhex("d6136563e40900090009d209420b0009")
    out[0x6CDD0:0x6CDE0] = new_hid_seq
    patch_u32(0x6CE20, 0x0C080B69, HS_CFG_VA + hs_hid_off, "HID desc ptr in GET_DESCRIPTOR")

    # 8. Redirect HSRAM EP0 Class-Request handler pointers to our UAC2 cave
    # HSRAM VA 0xFFF81600 == flash 0xE4000 (delta = 0xE4000 - 0xFFF81600)
    def hsram_off(va: int) -> int:
        return 0xE4000 + (va - 0xFFF81600)

    patch_u32(hsram_off(0xFFF82C64), 0x0C06C11A, labels["uac2_class_read"],         "EP0 class read")
    patch_u32(hsram_off(0xFFF82C70), 0x0C06C132, labels["uac2_class_write_data"],   "EP0 class write data")
    patch_u32(hsram_off(0xFFF82C7C), 0x0C06C178, labels["uac2_class_write_nodata"], "EP0 class write nodata")
    patch_u32(hsram_off(0xFFF82D80), 0x0C06C18E, labels["uac2_class_write_done"],   "EP0 class write done")

    # 9. Sanity check: boot + emergency (0x00000..0x3FFFF) and 0x40800 magic untouched!
    assert out[:0x40000] == stock[:0x40000], "BOOT/EMERGENCY MODIFIED! ABORTING!"
    assert out[0x40800:0x40818] == stock[0x40800:0x40818], "0x40800 magic modified!"
    assert out[0xEF000:0x100000] == stock[0xEF000:0x100000], "0xEF000..end modified!"

    # Write raw .bin
    OUT_BIN.write_bytes(out)
    print(f"\nWrote {OUT_BIN} (SHA-256: {hashlib.sha256(out).hexdigest()})")

    # Pack .UPD using tools/upd.py
    sys.path.insert(0, "/workspace/djm-t1/tools")
    import upd
    upd_bytes = upd.pack(b'DJM-T1 MAIN     Ver3.00         ', bytes(out))
    OUT_UPD.write_bytes(upd_bytes)
    print(f"Wrote {OUT_UPD} ({len(upd_bytes)} bytes, SHA-256: {hashlib.sha256(upd_bytes).hexdigest()})")

    # Disassemble our entire code cave with Capstone for visual & automated check
    md = cs.Cs(cs.CS_ARCH_SH, cs.CS_MODE_SH2A | cs.CS_MODE_BIG_ENDIAN)
    print("\n=== Capstone Disassembly of SH-2A UAC2 Code Cave ===")
    lbl_by_va = {va: name for name, va in labels.items()}
    off = 0
    while off < len(code_bytes):
        va = CODE_VA + off
        if va in lbl_by_va:
            print(f"{lbl_by_va[va]}:")
        if va in lbl_by_va and lbl_by_va[va].startswith("__L_"):
            val = struct.unpack(">I", code_bytes[off:off+4])[0]
            print(f"  {va:08x}: .long    0x{val:08x}")
            off += 4
            continue
        insns = list(md.disasm(code_bytes[off:off+4], va))
        assert insns, f"Capstone failed to decode at {va:#x}: {code_bytes[off:off+2].hex()}"
        i = insns[0]
        print(f"  {va:08x}: {i.mnemonic:<8} {i.op_str}")
        off += i.size

if __name__ == "__main__":
    main()

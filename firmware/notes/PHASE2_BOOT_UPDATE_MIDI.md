# Phase 2 — Boot, update safety, HID protocol, MIDI gate

Analysis only (Ghidra 12.2 + Capstone on box). No flashing. Sources: `fw/DJMT1MAIN_v300_flash.bin`, Ghidra project `ghidra/project/djmt1`, decomp under `ghidra/out_*.c`, `tools/sh7203_regs.csv`, `evidence/djm-t1-linux/`, SH7203 HWM.

---

## 1. Boot selection and update-mode entry

### Call chain
`boot_reset` → `FUN_00000a24` → `boot_select_mode` (0xB44) → `boot_loader` (0x20004000) → stub at 0x0C000000 → `main_entry` (0x0C058692) or `emerg_entry` (0x0C022F32).

### `boot_select_mode` return codes
| Code | How chosen | What `boot_loader` loads |
|------|------------|---------------------------|
| **1** | Both key-scans `FUN_00000DD4` **and** `FUN_00000D9C` return pressed, **or** integrity fail | **Emergency** stub from flash `0x20005000` |
| 0 (default) | No special keys | Main stub from `0x20040000` |
| 2,3,5,7 | Other key-matrix combos | Still **main** (mode code passed into `main_entry` — likely factory/test; not the updater) |

Integrity force-to-mode-1 (emergency):
- ASCII magic at flash `0xEF000` must be `DJMMID` (six bytes); any mismatch → mode 1.
- Halfwords at `0x40000` / `0x40002` must not be `0xFFFF` (main stub present).
- Halfwords at `0xE4000` / `0xE4002` must not be `0xFFFF` (main HSRAM present).

### Key matrix (unverified physical labels)
Scans drive a column on port F control (`@(0x282,r14)` with `r14=0xFFFE3800` → near PFCR/PFDRL) then read a row bit from `@(159,r14)` ≈ `0xFFFE389F` (PBPRL region).

| Helper | Column bset | Row bit | Role for mode 1 |
|--------|-------------|---------|-----------------|
| `0xDD4` | #1 | #4 | Must both be pressed |
| `0xD9C` | #2 | #2 | Must both be pressed |

Official docs say update mode is **FX2 ON/OFF + SELECT** at power-on (`evidence/DJM-T1_Update_manual_of_the_firmware_E.pdf`). Mapping those names onto the two matrix cells above is **unverified** without the full RRV4196 service manual. What *is* verified: the combo that yields mode 1 is evaluated **in boot ROM code** (`0xB44`), so it still works when the main program image is wiped.

### Recovery verdict
- Corrupted / erased main → automatic emergency (mode 1).
- Key combo → emergency even if main looks valid.
- Emergency image contains the HID firmware updater (see §2).
- Therefore update/recovery survives a bad main program **as long as boot (≈0x00000–0x4FFF) and emergency (≈0x5000–0x3FFFF) stay intact**.

---

## 2. Flash layout and what a `.UPD` rewrites

CFI-style NOR primitives in emergency (and mirrored in main):

| Fn | Addr (emerg SDRAM) | Command sequence |
|----|--------------------|------------------|
| Chip erase | `0x0C022364` | `AA/55/80/AA/55/10` at `0x20000AAA` / `0x20000554` |
| Sector erase | `0x0C022386` | `AA/55/80/AA/55/30` at target |
| Program word | `0x0C022426` | `AA/55/A0` + data |

Sector table at `0x0C02FCE8` (flash `0x1DCE8`):

```
0x00000,0x10000,…,0xF0000, 0xF8000,0xFA000,0xFC000,0x100000
```
(16×64 KiB + 4×8 KiB tail.)

### PROGRAM path — `FUN_0c021f2a` (return code `0xF1` / `0xF5`)
1. Sector-erase indices **4…16** → physical `0x40000` … `0xF8000`.
2. Program words from `0x40000` up to (not including) `0xF0000`.
3. Verify by re-read.

**Does not rewrite** boot (`0x00000–0x4FFF`) or emergency (`0x5000–0x3FFFF`).  
**Does rewrite** main stub/text/data/HSRAM and the `DJMMIDversion` block at `0xEF000`.

### FULLROM path — `FUN_0c022088` (return code `0xF2`)
1. Chip-erase entire device.
2. Program `0x00000–0x100000`.
3. Verify.

**Rewrites boot and emergency.** Interrupting a FULLROM update can brick recovery.

### Image classifier — `FUN_0c02eb9c`
Checks vectors, `"i am emergency program"`, `"i am djmMID program"`, date stamps `0x20110422` / `0x19450806`, `DJMMIDversion` / `DJMMIDFootPrint`, and presence of `FULLROM`/`PROGRAM` markers. Returns:
- `0xF1` / `0xF5` → PROGRAM (boot/emergency look healthy; version/main mismatch)
- `0xF2` → FULLROM (boot damaged → rewrite everything)
- `0xFF` → reject

Official Pioneer `.UPD` for v3.00 is a PROGRAM-class image in practice (main region); the host updater does not expose FULLROM to end users in the UI strings we inspected.

---

## 3. HID update protocol (device side)

> **Correction (stage-1 kit work, 2026-11-29):** the Windows updater uses the **HID path**, cross-checked against `DJMT1UpdateProgram.exe` @0x417FC0. Host sends `F0 01 45 44` (open MAIN; `0x4445` = 17477 packets), and the device answers `F8 01 45 44`. Then come 17477 × `F1 01 <seq_lo> <seq_hi>` + 60 data bytes taken from UPD offset 0x20. Each packet is acked `F9` with the seq echoed; the last packet gets `FB` (data in), and `FC 01` once flash and verify are done (`FD 01` means error). That path has **no 32-bit byte-sum**: only the classifier, the NOR verify, and the host-side CRC-16. The `'A'`/`'@'` 512-byte path with the byte-sum is a separate mode that Pioneer's tool doesn't use, and Pioneer's own v3.00 image fails that sum, since its last 4 bytes are FF. The updater loads `DJMT1MAIN.UPD` from its own folder, checks header prefix + CRC-16, and only displays the version. Offline classifier: `tools/classify.py`. v3.00 stock and the MIDI-ungate image both classify as `0xF5` (PROGRAM).


State machine: `FUN_0c02f042` (emergency). HID IN/OUT reports are **64 bytes** (`0x40`). Transport matches iface 3 (EP `0x06` OUT / `0x87` IN) — same VID/PID `08E4:015E` as runtime; host side uses `pcupdate.dll` `HID_Write` / `HID_Input` (`dl/win/x/pcupdate.dll`).

### Host → device (first byte / framing)
| Phase | Host payload (conceptual) | Device reaction |
|-------|---------------------------|-----------------|
| Open | report starting `0x41` (`'A'`) or `0x40` (`'@'`) | Ack `0x50`, enter state `0x23` |
| Stream | leading `0xF1`: append **0x3C** payload bytes; else append **0x200** (512) byte blocks into SDRAM staging at `0x0C600000` | Ack `0x52` per 512-block; progress counters; timeout ~25000 idle ticks → `0xE5` |
| Commit | byte `0x04` when 1 MiB assembled | Ack `0x53`, state `0x25` |
| Validate | — | 32-bit **byte-sum** LE over image (`FUN_0c02eae6`, last 4 bytes); then `FUN_0c02eb9c` classifier |
| Flash | state `0x80` | Call PROGRAM or FULLROM; progress status `0x58`…`0x5E`; success `0x81` |

### Extra checks beyond UPD CRC-16/XMODEM
1. Per-transfer 32-bit additive checksum on the 1 MiB image in RAM (`FUN_0c02eae6`).
2. Structural classifier (`FUN_0c02eb9c`) — magic strings, date stamps, FULLROM/PROGRAM markers.
3. Post-program NOR verify (read-back compare) inside PROGRAM/FULLROM.
4. Toggle / DQ7 polling with timeout (`FUN_0c0222d0`, ~40e6 ticks).

The 2-byte CRC on the `.UPD` file itself is **host-side only** (`tools/upd.py`); the device never sees the UPD wrapper.

### Status / error nibbles (device → host, report[0])
`0x50` start, `0x52` block, `0x53`–`0x57` validate steps, `0x58`–`0x5E` erase/program/verify, `0x81` OK; `0xE0`…`0xEB` failures (checksum, classify, erase, program, verify, timeout).

---

## 4. MIDI gating and arm handler

### Arm vendor request — `FUN_0c06c2e4` @ `0x0C06C2E4` (flash `0x6C2E4`)
Matches tek-cat capture (`evidence/djm-t1-linux/docs_protocol.md`):

- `bmRequestType=0x40`, `bRequest=3`, `wLength=0`
- `wIndex=0x8002` (`-0x7FFE`):  
  - `wValue=0x1100` → `*(u8*)0xFFF8C130 = 1`; `0x1103` → 0  
  - `wValue=0x2200` → `0xFFF8C131`; `0x2203` → 0  
  - `wValue=0x1306` → `0xFFF8C132 = 2`; `0x2306`→3; `0x0307`→4 … `0x030A`→7  
- `wIndex=0x8003` → `0xFFF8C133`; `0x8004` → `0xFFF8C134`

GET (`0xC0`, bRequest 0, wIndex `0x8002`) handled by `FUN_0c06c1da` — returns status from `0xFFF8C135` / `0xFFF8C136`.

### Related session flags
- `FUN_0c05c4b2` writes `0xFFF8C130.. = {1,1,7,0,0,0,0}` (same end-state as the official arm sequence). Present in a USB/session dispatch table near `main_entry`.
- `FUN_0c052c98` sets `0x0C090238` and `0x0C090239` to 1 — HSRAM MIDI path at `0xEB140` **skips TX** when `0x0C090239 == 0`.
- Control-surface encoder `FUN_0c05fa82` also gates on `0xFFF8A0A0`, `0xFFF8C05C`, `0xFFF8A1E4` and the arm bytes (OR'd into MIDI channel).

Arm alone is necessary but not sufficient (tek-cat whitepaper): HID IN `0x87` must be polled and an audio stream must be live so the session flags stay set. Firmware mirrors surface data to MIDI bulk and HID interrupt together.

### Minimal ungate patch (draft only — do not flash)
See `patches/midi_ungate.py` (also writes `fw/DJMT1MAIN_v300_midiungate.bin` offline).

Applied change: at file `0xEB15E`, replace `bt/s 0xeb1ea` (`8d44`) with `nop` (`0009`). Delay-slot `add r14,r12` kept. Effect: MIDI producer runs whether or not `*0x0C090239` was set by the HID/audio session. Do **not** invert to `bf/s` — that would skip when the flag *is* set.

Not patched (may still matter on some hosts): arm sticky init is already `{1,1,7}` in `FUN_0c05c4b2`; encoder path `FUN_0c05fa82` still consults `0xFFF8A0A0` / `0xFFF8C05C`. This does **not** replace a proper UAC redesign.

---

## 5. USB pipes / audio clock (time-permitted skim)

- USB HS device controller at `0xFFFC1C00` (SH7203 HWM ch.23). PIPE1–7 CTR window at `0xFFFC1C70+`.
- Descriptors (Phase 1): EP `0x01` OUT / `0x82` IN iso audio; `0x04`/`0x85` bulk MIDI; `0x06`/`0x87` int HID. Only PIPE1/PIPE2 are iso-capable on this silicon → those two hold the audio pair; MIDI/HID use bulk/interrupt pipes.
- Exact PIPESEL→EPNUM table not fully tabulated this pass (setup is base+offset heavy); descriptor EP numbers above are authoritative for host-visible mapping.
- **SSI clock:** SSI0–3 at `0xFFFFC000/C800/D000/D800`. Init clears/sets `SSICR` from CPG-derived clocks; **no references** to `FRMNUM` (`0xFFFC1C4C`) / SOF interrupt found in the image's constant pool. **Working conclusion: audio serial clocks are free-running (device-local), not SOF-tied.** Treat as adaptive/async from the USB host's POV. Flag: deeper DMA/period analysis still open.

---

## 6. Ghidra project

- Path: `/workspace/djm-t1/ghidra/project/djmt1`
- Programs: `djmt1_v300_main.bin`, `djmt1_v300_emergency.bin`
- Setup: `ghidra/scripts/DjmSetup.java` (476 CSV labels)
- Helpers: `Decomp.java`, `Xrefs.java`, `run.sh` (JAVA_HOME → JDK 25)
- Decomps: `out_boot.c`, `out_em1.c`–`out_em3.c`, `out_midi.c`, `out_gate.c`

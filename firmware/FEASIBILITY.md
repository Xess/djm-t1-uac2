# Pioneer DJM-T1: making it USB class compliant. Phase 1 feasibility and risk assessment

Status: first pass, 29 Nov 2026 (Asia/Bangkok). Everything here comes from public downloads, datasheets and static analysis of the official v3.00 firmware image on the analysis box. **Nothing has been run on hardware yet.** Each claim is tagged:
**[V]** verified (evidence file or URL given), **[I]** inferred from strong indirect evidence, **[U]** unverified or open.

---

## 0. TL;DR

* **The MCU is not an SH7216, and USB is on-chip.** Peripheral-address fingerprinting of the firmware matches the **Renesas SH7203 group** (SH-2A with FPU, 200 MHz, no on-chip flash). The SH7263 is a near-identical sibling and isn't ruled out. It has an on-chip **USB 2.0 high-speed** host/function controller at `0xFFFC1C00` and four SSI audio ports. [I, strong] The package marking hasn't been seen.
* **The SH-2A is the mixer.** The block diagram shows ADC → SH2A → 8-ch TDM → DAC, with the EQ, faders, crossfader and USB send/return points all inside the SH2A. [V, manual p.31] The firmware has heavy fixed-point MAC code. [I]
* **Effects and the LFO are not audio DSP on the device.** The FX section and the LFO CONTROL function drive **TRAKTOR's** effects over MIDI. LFO CONTROL is firmware that modulates the MIDI values sent to TRAKTOR. [V, manual p.19] Effects survive any approach as long as MIDI works.
* **MIDI is already USB-MIDI 1.0 class compliant.** Interface 2 is Audio/MIDIStreaming with bulk EP 0x04/0x85. [V, descriptors] But the firmware **gates** MIDI output until three things happen: a vendor "arm" request, active polling of the HID endpoint, and a running audio stream. [V, third-party RE: tek-cat/djm-t1-linux] Removing that gate is a small, low-risk patch, and on its own it makes MIDI driverless on every OS.
* **Audio is vendor-class (0xFF), but the transport is already isochronous and asynchronous.** It runs on interface 0 alt 1, EP 0x01 OUT and 0x82 IN, at 48 kHz, S24_3LE, 6 ch, 864 B/ms, high speed. There is no feedback endpoint. [V] The firmware already answers a UAC-style endpoint `SET_CUR sampling-freq` (48000). [V/I] So the hardware is close to UAC already, and the job is mostly descriptors plus class-request plumbing.
* **Hard constraint: the SH7203 USB block has only two isochronous-capable pipes (PIPE1/PIPE2).** Both are used for audio OUT and IN. [V, SH7203 HWM §23] That leaves no free pipe for an **explicit feedback endpoint**, and Windows' in-box `usbaudio2.sys` **requires explicit feedback for asynchronous OUT; it doesn't support implicit feedback.** [V, Microsoft Learn] So a Windows class-compliant build has to declare playback **adaptive or synchronous** and absorb clock drift on the device. Linux handles implicit feedback. macOS is **[U]**.
* **The firmware update path is easy to reuse.** The `.UPD` file is a 32-byte ASCII header, a raw 1 MiB flash image, and a CRC-16/XMODEM. There is no encryption and no signature. I reproduced the CRC exactly and round-tripped the file byte-for-byte. [V] Update mode is a button combo at power-on, and there is a separate "emergency program", so recovery looks plausible. [I]
* **Recommendation:** **patch the existing firmware (approach a), in stages:**
  1. Ungate MIDI.
  2. Add UAC2 audio, with playback declared adaptive plus on-device drift handling, and capture asynchronous.
  3. Optionally add a UAC1 variant.

  Keep a **Linux USB-gadget bridge** (approach d) as a zero-risk fallback. **Full firmware replacement (b)** and an **external USB bridge chip (c)** preserve functions worst and cost the most. (c) is especially poor because the USB audio points sit *inside* the SH2A DSP and all four SSI ports are already in use.

---

## 1. Hardware facts

| Item | Finding | Tag | Evidence |
|---|---|---|---|
| Main processor | Renesas **SH7203 group** SH-2A FPU (SH7263 sibling not excluded). Matches on the reset code's FRQCR write (0xFFFE0010), SDRAM SDCR (0xFFFC004C), RTC RCR2 (0xFFFF201E), deep-standby DSFR (0xFFFF2808), USB at 0xFFFC1C00, SSI0-3 at 0xFFFFC000/C800/D000/D800, DMAC, CMT and ADC addresses. Does **not** fit SH7216 (USB at 0xFFFE7000, FS only, no iso), SH7264/66 (USB at 0xFFFFC000) or SH7269 (0xFFFC1C00 is SPIBSC there). No refs to the SH7263-only SRC, CD-ROM decoder or IEBus blocks. | I (strong) | `evidence/chip_identification.md`, `evidence/const_refs.json`, `datasheets/sh7203.txt` (R01UH0458EJ0400), `datasheets/sh7263.txt` |
| Memory map | Boots from **external CS0 memory** (vectors at 0x20000800, the area-0 mirror). SP is 0xFFF90000, the top of the 64 KB on-chip high-speed RAM. **SDRAM on CS3** (0x0C000000), ~16 MB per the boot's address-line test at 0x2C000000 up to 8 M half-words. The main app is copied to SDRAM (linked 0x0C050000 = flash 0x50000) and some routines run from on-chip RAM (0xFFF81E20, 0xFFF84CC0…). | V/I | `evidence/disasm_boot_*.txt` |
| Flash | 1 MiB image. The SH7203 has no on-chip flash, so this is an external parallel NOR on CS0. **Part number unknown.** No readout protection exists for external NOR. | I | SH7203 HWM §9 (area-0 ROM boot) |
| USB controller | On-chip USB 2.0 **HS** function. 8 KB buffer RAM. PIPE1-2 support bulk or iso (max 1024 B, no high-bandwidth), PIPE3-5 bulk, PIPE6-7 interrupt. Current use: iso OUT and iso IN (pipes 1/2), MIDI bulk (3-5), HID interrupt (6-7). **Every iso pipe is used.** | V (HWM) / I (pipe assignment) | SH7203 HWM §23 lines ~51459-54017 |
| USB identity | VID 0x08E4, PID 0x015E, bcdUSB 2.00, EP0 64 B, a device_qualifier is present (HS capable), 1 config, self-powered. | V | `evidence/usb_descriptors_v300.txt` |
| Interfaces | **#0** vendor 0xFF: alt 0 empty, alt 1 = EP 0x01 OUT iso-async and EP 0x82 IN iso-async (HS: 1024 B, bInterval 4 = 1 ms; FS: 1023 B, 1 ms). These use UAC1-style 9-byte endpoint descriptors. **#1** Audio Control (UAC1 header, collection = iface 2 only). **#2** MIDIStreaming (1 in-jack/1 out-jack pair, bulk 0x04/0x85). **#3** HID (52-byte report, interrupt 0x06/0x87). No IAD. | V | same |
| Audio format | 48 kHz, 24-bit, 6 in / 6 out. S24_3LE; packets were a constant 864 B/ms in both directions in a usbmon capture. | V (spec) / V (3rd party) | manual p.32; `evidence/djm-t1-linux/` |
| Codec / ADC / DAC parts | **Not identified.** The block diagram shows separate ADCs feeding the SH2A and an 8-ch TDM output to a DAC. | U | needs RRV4196 (paid or captcha) or board photos |
| DSP / FPGA | No separate DSP or FPGA in the block diagram; the SH2A does the mixing. | V (diagram) / I | manual p.31 |
| Mixer audio path | CH1/CH2 have a CD/PHONO/USB selector. EQ, ISO, faders, crossfader, master, booth, cue/phones and MIC/AUX are all in the SH2A. The PC inputs are taps: 1/2 = CH1 pre-trim CD/PHONO, 3/4 = CH2, 5/6 = selectable (Rec, MIC/AUX post-EQ, CH1/CH2 post-fader, post-crossfader A/B). | V | manual p.31 |
| Effects | TRAKTOR effects, controlled over MIDI. "External mode" means the T1 mixes; "Internal mode" (fw 3.00) means TRAKTOR mixes. | V | manual p.19; `evidence/DJMT1Ver30SetupGuidev100E.pdf` |
| LFO | "LFO CONTROL": firmware modulates the effect parameter value *sent to TRAKTOR* at a set rate. | V | manual p.19 |
| RTOS | NORTi (MiSPO µITRON), from the string "NORTi(c)MiSPO". | V | strings at 0x620fc / 0x1196c |

## 2. Firmware updates and image format

* Versions: 1.000 (Apr 2010) → 1.07 → **2.00** (6 Sep 2011: ADVANCED SHIFT, version display, "fixed USB 2.0 device" issue) → **3.00** (3 Dec 2012: FLUX mode, FX post-fader routing, Internal mode). It's discontinued with no further updates. [V] Sources: AlphaTheta articles 22713335413401 and 22713130968601, `evidence/DJM-T1-Windows-Firmware-Change-History-Ver300-en.pdf`, and the jpn.pioneer page.
* Update method: hold **FX2 EFFECT ON/OFF + SELECT (B/D side)** at power-on. The unit enters "Update mode" (the top CH2 LED blinks). Then run the PC updater. Check the installed version with UTILITY >1 s, then LOAD A; the LED segment counts give the digits. [V] (`evidence/DJM-T1_Update_manual_of_the_firmware_E.pdf`)
* Updater: Windows `DJMT1UpdateProgram.exe` (32-bit x86, JUCE) plus `pcupdate.dll`. That DLL is a **HID** transport (`HID_Write`, `HID_GetFirmwareVersion`; built from a "ddj-t1" path; knows PIDs 015E/015C/015B/014A/0143/0141/0140). The Mac app is i386/PPC only, so it **won't run on Apple Silicon or macOS ≥ 10.15**. [V] Practical update host: an Intel or ARM Windows VM with USB passthrough, or our own HID flasher once the protocol is decoded. [U]
* `DJMT1MAIN.UPD` (1,048,610 B, identical in the Win and Mac packages):
  * `0x00`: `"DJM-T1 MAIN     Ver3.00         "` (32 B)
  * `0x20`: 1 MiB raw flash image (big-endian SH-2A, offset 0 = vector table)
  * end: 2 B **CRC-16/XMODEM** (poly 0x1021, init 0) over header+image, stored little-endian (0xF6C8). **No encryption or signature.** [V] Tool: `tools/upd.py` (the round trip is byte-identical).
* Flash layout (v3.00) [V Phase 2]:
  * `0x00000-0x02FFF` approx: boot (reset → `boot_select_mode` @0xB44 → `boot_loader` @0x4000)
  * `0x04000-0x04FFF`: boot_loader (copies stub into SDRAM)
  * `0x05000-0x091B8`: emergency stub + HSRAM ("i am emergency program :D")
  * `0x0E000-0x1EB10`: **emergency app** (HID updater lives here)
  * `0x40000-0x40FFF`: main stub; `0x50000-0x80F06`: **main app**; `0xE4000-0xEC4D8`: main HSRAM
  * `0xEF000`: info `DJMMIDversion=3.00…` (integrity magic for boot select)
  * `0xF0000-0xFFFFF`: blank / unused in v3.00 image


## Boot & update safety

Phase 2 Ghidra/Capstone analysis (details: `notes/PHASE2_BOOT_UPDATE_MIDI.md`). No flashing performed.

### Recovery path [V]
* `boot_select_mode` (flash `0xB44`) returns mode **1** when (a) two specific key-matrix cells are both pressed at power-on, or (b) `DJMMID` magic at `0xEF000` is missing, or main stub/HSRAM words at `0x40000`/`0xE4000` read as `0xFFFF`.
* Mode 1 loads the **emergency** stub (`0x5000` → SDRAM); all other modes load **main**. Official "Update mode" (FX2 ON/OFF + SELECT) is this path; exact matrix-cell → panel-label mapping is still [U] without full RRV4196, but the check itself is **in boot code**, so it survives a corrupted main program.
* Emergency app owns the HID firmware updater. Corrupted main → automatic emergency → still recoverable via HID, provided boot+emergency regions are intact.

### What a `.UPD` rewrites [V]
* NOR CFI primitives and a 20-entry sector table (`0`…`0xF0000` ×64 KiB, then `0xF8000/FA000/FC000/100000`) live in emergency.
* **PROGRAM** (`FUN_0c021f2a`, classifier `0xF1`/`0xF5`): erase sectors covering `0x40000`–`0xF8000`, program `0x40000`–`0xF0000`, verify. **Does not touch boot or emergency.**
* **FULLROM** (`FUN_0c022088`, classifier `0xF2`): chip-erase + program entire 1 MiB. **Rewrites boot and emergency.** Interrupt = brick risk.
* Classifier (`FUN_0c02eb9c`) picks PROGRAM vs FULLROM from on-image signatures (`i am emergency…`, `i am djmMID…`, date stamps, `FULLROM`/`PROGRAM` markers). Official end-user updates are PROGRAM-class.

### HID update protocol (device) [V]

> **Correction (stage-1 kit work, 2026-11-29):** the Windows updater uses the **HID path**, cross-checked against `DJMT1UpdateProgram.exe` @0x417FC0. Host sends `F0 01 45 44` (open MAIN; `0x4445` = 17477 packets), and the device answers `F8 01 45 44`. Then come 17477 × `F1 01 <seq_lo> <seq_hi>` + 60 data bytes taken from UPD offset 0x20. Each packet is acked `F9` with the seq echoed; the last packet gets `FB` (data in), and `FC 01` once flash and verify are done (`FD 01` means error). That path has **no 32-bit byte-sum**: only the classifier, the NOR verify, and the host-side CRC-16. The `'A'`/`'@'` 512-byte path with the byte-sum is a separate mode that Pioneer's tool doesn't use, and Pioneer's own v3.00 image fails that sum, since its last 4 bytes are FF. The updater loads `DJMT1MAIN.UPD` from its own folder, checks header prefix + CRC-16, and only displays the version. Offline classifier: `tools/classify.py`. v3.00 stock and the MIDI-ungate image both classify as `0xF5` (PROGRAM).

* 64-byte HID reports on iface 3 (EP `0x06`/`0x87`); host uses `pcupdate.dll`.
* Open with `'A'`/`'@'` → ack `0x50`; stream 512-byte blocks (ack `0x52`) or `0xF1`+0x3C chunks into SDRAM `0x0C600000`; commit `0x04` → `0x53`; then **32-bit byte-sum** check + structural classify + PROGRAM/FULLROM with read-back verify. Progress `0x58`–`0x5E`, success `0x81`, errors `0xE0`–`0xEB`.
* Extra device checks beyond the UPD's CRC-16/XMODEM: additive checksum, classifier, NOR verify, DQ7/timeout poll.

### MIDI gate draft patch [I — not flashed]
* Arm handler at main `0x6C2E4` writes `0xFFF8C130`–`134` per tek-cat `0x40/3/wIndex 8002–8004` sequence [V].
* Session flag `0x0C090239` still gates HSRAM MIDI TX (`bt/s` at file `0xEB15E`). Draft patch `patches/midi_ungate.py` NOPs that branch (output `fw/DJMT1MAIN_v300_midiungate.bin`). Review before any future flash; keep a known-good PROGRAM UPD for recovery.

### Audio clock vs SOF [I]
* SSI0–3 programmed from local CPG clocks; **no** `FRMNUM`/`SOFCFG` constant-pool references found. Working conclusion: SSI is free-running, not SOF-tied (USB async/implicit-feedback matches). Deeper DMA/period proof still open [U].

### Risks
* Flashing a FULLROM-class or truncated image can destroy the recovery region.
* MIDI ungate is a one-instruction experiment; may still need arm flags / encoder-path tweaks on some hosts.
* Physical key labels for mode-1 combo not pin-mapped [U].

## 3. Coupling between the USB stack and the rest of the firmware

What we know [V/I]:
1. **One CPU does everything.** The same SH2A, under NORTi, runs the USB stack, the 4-port SSI audio I/O with DMAC, the mixer DSP, control scanning (ADC/ports), LEDs and MIDI generation. USB audio isn't a separate chip you can swap out.
2. **The USB audio streams are DSP taps, not codec channels.** OUT feeds the "USB" position of the CH1/CH2 selectors. IN carries pre-trim and selectable post-fader taps. The descriptor and class layer sit on top of a firmware-internal buffer interface between the USB pipes and the DSP frame loop.
3. **Clocking:** the endpoints are declared asynchronous with no feedback endpoint, and the host paces playback off the IN stream (implicit feedback). Captures show a constant 864 B (48 frames) every ms in both directions. That points to one of two things [U]:
   * the device keeps exactly 48 frames/ms by slipping or duplicating samples or resampling against its local crystal, or
   * its audio clock is locked to USB SOF.

   Phase 2 found no SOF/`FRMNUM` ties in the firmware constant pool and SSI init from local clocks → free-running is the working conclusion [I]; a long usbmon capture (packet-size jitter / buffer drift) remains the definitive check [U].
4. **MIDI and HID are coupled to audio by design.** MIDI only flows when armed, the HID IN pipe is polled and audio is running. The arm is a vendor request (bmRequestType 0x40, bRequest 3, wIndex 0x8002/8003/8004). Handler `FUN_0c06c2e4` @ main `0x6C2E4` writes `0xFFF8C130`–`134` from wValue/wIndex; GET path @ `0x6C1DA`. Session flag `0x0C090239` additionally gates HSRAM MIDI TX [V].
5. **Descriptors live in RAM and are patched at runtime** for FS/HS (code around 0x6C6FE-0x6C784 rewrites bytes in the SDRAM copy). Changing the descriptor layout means updating those offsets too. [I]

**What changing to class compliance touches:** descriptors (and their runtime patcher), the standard request handler (SET_INTERFACE for new interface numbers, two separate AS interfaces instead of one combined alt), new class requests (UAC2 clock source, Feature Unit if any), the MIDI gate, and possibly the stream start/stop logic. **The SSI/DMA path, DSP, control scan and MIDI generation don't need to change.** The real risk to non-USB features is shared timing (the USB ISR and DSP frame on one CPU) and stream start/stop side effects, not the routing logic.

## 4. Approaches

### (a) Patch the existing firmware (**recommended**)
* Work:
  1. **MIDI ungate**: arm by default, drop the HID-poll and audio-session conditions.
  2. Rebuild the configuration as a UAC2 device:
     * IAD
     * AC interface with a Clock Source (fixed 48 kHz, internal), USB-streaming Input Terminal → Output Terminal (6 ch), and Input Terminal → USB-streaming Output Terminal (6 ch)
     * AS-OUT interface (alt 0/1, EP 0x01, Type I PCM, subslot 3, 24 bit)
     * AS-IN interface (alt 0/1, EP 0x82)
     * MIDIStreaming
     * HID kept as-is for the updater
  3. Handle UAC2 class requests (CS_SAM_FREQ CUR/RANGE, CLOCK_VALID).
  4. Split the single "iface 0 alt 1" stream start into per-direction start/stop.
  5. **Sync type:**
     * Windows needs playback declared **adaptive** (or synchronous), with the device handling drift by resampling or slipping on the SH2A. The FPU has headroom for a cubic or polyphase resampler, 6 ch × 48 k [I], but that needs measuring.
     * Capture can stay asynchronous.
     * Linux-only or macOS-only builds can keep async plus implicit feedback (macOS behaviour [U]).
  6. Put new code in unused flash (plenty of 0xFF space) and make sure the boot loader's copy length or region covers it [U].
  7. Recompute the CRC and flash with the official updater.
* UAC1 variant: fewer descriptor changes (the 9-byte endpoint descriptors and endpoint SET_CUR sampling-freq already exist). It still needs AS interfaces after the AC interface (Windows usbccgp grouping), so interfaces must be renumbered. Windows `usbaudio.sys` on a **high-speed** UAC1 device is **[U]**. UAC1 adds Win7/8 coverage only if HS works.
* Preservation of original functions: **best of all approaches.** The DSP, routing, MIDI map, LFO, ADVANCED SHIFT, Internal/External mode and utility settings are untouched.
* Difficulty: medium-high. Static RE of a ~200 KB SH-2A app plus NORTi; no symbols.
* Brick risk: low-medium. The official update mode plus emergency program, if they survive a bad main app (to verify), make recovery likely. Worst case is reflashing the external NOR (clip or desolder) or using H-UDI/JTAG.

### (b) Full firmware replacement
* You would reimplement everything: clocks, SDRAM, SSI/DMAC, the DSP mixer (3-band ISO EQ curves, fader and crossfader curves, CURVE/REVERSE, MIC EQ, booth, cue mix), metering, pot/fader ADC scanning and debouncing, LEDs, the full MIDI map, SHIFT/ADVANCED SHIFT, the LFO, Generic Controller mode, Internal/External mode, utility settings and storage, update mode, and the USB stack.
* **It does not lift the two-iso-pipe limit,** so Windows still needs adaptive playback.
* Preservation: worst, since every behaviour has to be re-derived. Difficulty: very high (months). Brick risk: high (losing update mode means external flashing).

### (c) Hardware: add a class-compliant USB bridge (XMOS xCORE-200 or similar)
* The USB audio points are **inside the SH2A DSP**, and all four SSI ports are already in use [I]. So a bridge can't just sit on the codec bus without losing the pre-trim and post-fader taps, and feeding USB audio into the mixer still needs SH2A firmware changes, e.g. repurposing an SSI port or bus.
* MIDI could be bridged through a UART tap, but the MIDI originates in SH2A firmware anyway.
* Preservation: poor to medium, and it needs PCB surgery. Difficulty: high (hardware plus firmware on both chips). Brick risk: medium (hardware damage).

### (d) Non-firmware alternatives
* **Host-side drivers:** VJ's macOS driver already exists. On Linux, the open-source **tek-cat/djm-t1-linux** does PipeWire 6×6 audio plus a MIDI bridge. On Windows, Pioneer driver 1.510 is still downloadable (Windows 11 behaviour [U]).
* **Gadget bridge:** a Linux board with USB host plus a device/OTG port (e.g. Raspberry Pi 4/5 USB-C gadget mode, or a CM4) speaks the vendor protocol to the T1 and presents **UAC2 + USB-MIDI gadgets** (f_uac2 supports explicit feedback) to any computer.
  * It preserves 100% of the original firmware and has zero brick risk.
  * Costs: an extra box and power, a few ms of added latency (matters for DVS timecode), and a Pi gadget-mode setup.
  * A Pi Zero 2 W has only one OTG port, so it's unsuitable.

### Feature-risk matrix

| Feature | (a) staged patch | (b) full replacement | (c) bridge chip | (d) gadget bridge |
|---|---|---|---|---|
| LINE/PHONO (CD/PHONO/USB) routing, EQ, faders, crossfader, MIC/AUX, booth, phones | **Low.** Code isn't touched; the risk is only timing side effects from USB ISR changes. | High | Medium | None |
| MIDI (map, LEDs, SHIFT, Generic mode) | **Low.** Already class MIDI; only the gate changes. | High | Medium | None (bridge does the arm and HID poll) |
| LFO CONTROL | **Low** (firmware feature, untouched) | High | Low-Med | None |
| Effects (TRAKTOR FX) | **None** (host-side; needs MIDI only) | None if MIDI is rebuilt | None | None |
| USB audio 6×6 | Medium. New class layer plus Windows sync-type constraint. | High | Medium | Low |
| TRAKTOR "Scratch certified" DVS recognition | **[U]** A changed USB identity or driver might affect TRAKTOR's DVS licensing or detection. Test before committing. | same | same | same |
| Firmware update / recovery | Low-Med (keep boot, emergency and HID intact) | High | Low | None |

## 5. Practical next steps

1. **Ground truth from VJ** (see questions), especially his macOS driver captures: descriptors, packet-size statistics over 10+ minutes, and whether playback drifts.
2. **Disassembly setup:**
   * Use Ghidra with **SuperH:BE:32:SH-2A** (present in upstream Ghidra). Ghidra was **not** found at /opt/ghidra/current on the box, so install it.
   * Load `fw/DJMT1MAIN_v300_flash.bin` three times:
     * boot at 0x00000000 with the 0x20000000 mirror
     * main app slice 0x50000-0x81000 at **0x0C050000**
     * emergency app slice at its link base (to be determined)
   * Add a RAM block at 0xFFF80000 (64 KB) and SDRAM at 0x0C000000.
   * Import `tools/sh7203_regs.csv` (476 register labels).
3. **Map:** the boot image-select logic (0xB44, info block/"DJMMIDFootPrint") and the update-mode entry. This is critical before flashing anything: confirm update mode survives a broken main app. Then map the vector stubs at 0x0C003000, the NORTi task table, the USB ISR (BRDY/BEMP/NRDY), the iso FIFO↔buffer path, SSI/DMAC ISRs, the SET_INTERFACE handler, the MIDI gate flags (0xFFF8C130-36), and the runtime descriptor patcher.
4. **Decode the HID update protocol** (pcupdate.dll) so the update can be driven from macOS/Linux.
5. **Patch 1, MIDI ungate only.** Build it with `tools/upd.py`. First flash a **byte-identical re-pack** of v3.00 to prove the toolchain and recovery loop, then the patch.
6. **Patch 2, UAC2.** Write the descriptors in a C/asm blob linked at a free SDRAM/flash address, then:
   * test on Linux first (`snd-usb-audio` gives verbose errors, `usbmon`, UAC2 compliance via `lsusb -v`)
   * then macOS
   * then Windows `usbaudio2.sys` with adaptive playback
   * measure CPU load and audio quality (null tests through the CD→USB taps).
7. Optional: a UAC1 variant, and a Windows-HS-UAC1 test.

## 6. Questions for VJ

1. What firmware version does the unit show (UTILITY >1 s → LOAD A, then count the LED segments)? Is it 3.00?
2. Do you have any updater files, flash dumps, or the **RRV4196 PDF**? We only have the exploded-view pages; the schematics and IC list are behind a captcha or paywall (elektrotanya or service-manual.pro, US$12.99).
3. From your macOS driver work:
   * full descriptor dumps (`ioreg -lw0 -p IOUSB` / `system_profiler SPUSBDataType`, or `lsusb -v`)
   * the packet format and channel map
   * whether IN packets are **always 864 B** or sometimes 846/882 over long runs
   * how you pace playback
   * any vendor requests you send (arm, sample rate) and your HID handling
4. Can you open the unit and send **clear photos of the main board** (MCU, flash, codec and crystal markings)? Can you solder (test clips on TSOP48 NOR, wires to the H-UDI/JTAG pads)?
5. What debug hardware do you have? For example a Renesas E10A-USB/E1/E2 (which of these support the SH7203 is [U]), a logic analyser, a TSOP48 or universal flash programmer, or a USB protocol analyser.
6. Which target OSes and versions? Windows 10/11, macOS version, Linux? Is Windows class compliance a must, given the Pioneer Windows driver still exists? That decides how hard the adaptive-playback work has to be.
7. Do you need **TRAKTOR DVS** (timecode) with this, and which TRAKTOR version? It affects the latency budget and the certified-interface risk.
8. Is a ~2-5 ms latency gadget-bridge box acceptable as a fallback or interim solution?
9. Do you have a Windows PC or VM with USB passthrough to run the official updater for test flashes?

## 7. Still unverified
* Exact MCU part (SH7203 vs SH7263, and the R5S… marking), flash part, codec/ADC/DAC parts and the crystal/clock tree: need the service manual or board photos.
* Whether the device audio clock is SOF-locked or free-running, and how it reconciles the two (this decides the Windows design).
* Exact pipe↔endpoint assignment in firmware (inferred, not traced).
* Whether update mode and the emergency program survive a bad main app (inferred from strings and boot select).
* Whether the official updater accepts a modified image beyond the CRC check (the "header crc mismatch" string is the only check found so far).
* macOS handling of implicit feedback for UAC2 async playback, and Windows `usbaudio.sys` (UAC1) on high-speed devices.
* TRAKTOR DVS behaviour with a class-compliant identity.
* Debugger support (E10A-USB/E1/E2) for the SH7203 H-UDI.

## 8. Files
* `dl/`: official downloads (updater zip/dmg, driver 1.510, PDFs) and the extracted contents
* `fw/DJMT1MAIN_v300_flash.bin`: the raw 1 MiB image
* `tools/upd.py` (UPD pack/unpack/CRC), `tools/shdis.py` (SH-2A disassembler, Capstone 5, venv `.venv`), `tools/periph_refs.py`, `tools/parse_desc.py`, `tools/sh7203_regs.csv`
* `datasheets/`: Renesas hardware manuals (SH7203, SH7263, SH7216, SH7264, SH7266, SH7269, SH7280) and their text versions
* `evidence/`: descriptor dump, chip-ID table, disassembly excerpts, constant-reference index, support-page snapshots, partial service manual, firmware PDFs, driver INF, the tek-cat djm-t1-linux docs mirror, and `hashes_and_sources.txt` (URLs plus SHA-256)
* `ghidra/`: Ghidra 12.2 project `project/djmt1` (main + emergency maps, 476 CSV labels), `scripts/DjmSetup.java` / `Decomp.java` / `Xrefs.java`, `run.sh`, decomp dumps `out_*.c`
* `notes/PHASE2_BOOT_UPDATE_MIDI.md`: Phase 2 boot/update/HID/MIDI write-up
* `patches/midi_ungate.py` + `fw/DJMT1MAIN_v300_midiungate.bin`: offline draft MIDI-gate NOP (not flashed)

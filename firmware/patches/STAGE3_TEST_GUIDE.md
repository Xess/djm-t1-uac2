# Pioneer DJM-T1 — Stage 3 UAC2 Class-Compliant Audio + MIDI Flash Guide

## What's inside
- `stage3_uac2_audio.UPD` — DJM-T1 v3.00 patched with:
  1. **USB Audio Class 2.0 (UAC2)**: 48 kHz / 24-bit (S24_3LE) 6-in / 6-out driverless audio on macOS, iPadOS, Linux, and Windows 10/11 (`usbaudio2.sys`).
  2. **Stage 2 MIDI ungate** (`0xEB15E: 8D44 -> 0009`): class-compliant MIDI works without any Pioneer driver.
  3. **Original mixer functions preserved**: LINE/PHONO routing, EQ, faders, crossfader, LFO/FX MIDI, and EP0 vendor routing requests untouched.
  4. **Bootloader & Emergency updater 100% untouched** (`0x00000..0x3FFFF` byte-identical to stock v3.00).

## How to flash (same as Stage 1 & Stage 2)
1. Power on the DJM-T1 in **Update Mode** (hold **FX2 ON/OFF + SELECT** while powering on).
2. On your Windows PC, replace `DJMT1MAIN.UPD` in the official updater folder with `stage3_uac2_audio.UPD` (renamed to `DJMT1MAIN.UPD`).
3. Run the official Pioneer updater and wait for it to finish and reboot.

## How to test (macOS / iPadOS)
1. Connect the DJM-T1 directly via USB (no Pioneer driver needed).
2. **macOS**: Open **Audio MIDI Setup** -> verify **PIONEER DJM-T1** appears as a **6-in / 6-out, 48 kHz, 24-bit** USB audio device AND in MIDI Studio.
   - Play audio out to channels 1-2 / 3-4 / 5-6 (set mixer channel input selector to USB).
   - Record/monitor from channels 1-6 (capture).
   - Move faders/knobs to confirm MIDI still works simultaneously.
3. **iPadOS**: Connect to your iPad Air M4 and open **djay Pro** (or GarageBand / AUM) -> verify 6-in/6-out audio + MIDI appear natively.

## Caveats & Recovery
- **Windows PC with Pioneer driver installed**: Because VID/PID stays `08E4:015E` (for TRAKTOR/djay MIDI auto-detection), Windows may still bind Pioneer's legacy driver if it is installed. To use Windows' built-in UAC2 driver (`usbaudio2.sys`), uninstall Pioneer's driver or switch the device driver in Device Manager to "USB Audio 2.0".
- **Recovery**: Hold **FX2 ON/OFF + SELECT** at power-on to enter Emergency Update Mode and flash stock `v3.00` (`DJMT1MAIN.UPD`) at any time.

# Pioneer DJM-T1 — Stage 3.1 UAC2 Class-Compliant Audio + MIDI Flash Guide

## What changed in Stage 3.1
- **Fixed silent CH 1/2 and CH 3/4 playback**:
  - Restored flash offset `0xEB15E` (`0xFFF8875E` in HSRAM) back to stock `8D44` (`bt/s 0xfff887ea`).
  - Disassembly of `0xFFF8870A–0xFFF88E70` proved `0xEB15E` was inside the **CH1 & CH2 audio input-selector DSP init** (not MIDI!). NOPping it caused CH1 (USB 1/2) and CH2 (USB 3/4) gain (`0xFFF8B8EC`) to be reset to `0.0f` on every audio frame, while CH 5/6 (AUX, `0xFFF84040`) bypassed it.
- Keeps full **UAC2 48 kHz / 24-bit 6-in / 6-out** descriptors + EP0 Clock Source handlers + **USB-MIDI 1.0** + **100% untouched boot/emergency updater** (`0x00000..0x3FFFF`).

## How to flash
1. Power on the DJM-T1 in **Update Mode** (hold **FX2 ON/OFF + SELECT** while powering on).
2. On your Windows PC, rename `stage3_1_uac2_audio.UPD` to `DJMT1MAIN.UPD` in the official Pioneer updater folder and run the updater.

## How to test (macOS / iPadOS)
1. Set the DJM-T1 **CH1** and **CH2** top-panel input selector switches to **USB** (and raise CH1/CH2 faders + Master).
2. Connect to Mac mini or iPad Air M4 (no driver needed).
3. Test playback on **USB CH 1/2** (CH1), **USB CH 3/4** (CH2), and **USB CH 5/6** (AUX).
4. Test capture on **USB IN 1–6** and verify **MIDI** controls still work simultaneously.
5. Also test switching CH1/CH2 to **LINE/PHONO** to confirm analog inputs work normally.

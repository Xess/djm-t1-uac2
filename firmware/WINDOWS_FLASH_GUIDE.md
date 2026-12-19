# DJM-T1 test-flash kit: Windows guide

Prepared 2026-11-29 (Asia/Bangkok). These are offline-built files, and nothing has been flashed yet.
**Run Stage 1 first.** Move on to Stage 2 only after Stage 1 passes every check in §4.

| File | What it is | SHA-256 |
|---|---|---|
| `stage1_DJMT1MAIN_v300_stock.UPD` | Pioneer v3.00, rebuilt with `tools/upd.py`. Byte-identical to Pioneer's `DJMT1MAIN.UPD`. | `48895d66d67ef109e46c4c42ac07bb1097881a81080648e4c18b00d71441e7b2` |
| `stage2_DJMT1MAIN_v300_midiungate.UPD` | v3.00 with one 2-byte change: image offset `0xEB15E` goes from `8D44` (`bt/s`) to `0009` (`nop`). This removes the session-flag skip in front of MIDI TX. CRC-16 recomputed (`0x19AC`). | `4b39e1b06e924c9e56243675f37aa0d7bf18eb23d604a56712a0f96cae8993e4` |

Both files classify as **PROGRAM** (class `0xF5`) in our offline copy of the device's own image classifier. That means the device erases `0x40000–0xF7FFF`, programs and verifies `0x40000–0xEFFFF`, and **never touches boot or emergency** (`0x00000–0x3FFFF`). Neither file contains the `FULLROM` marker, and the boot-region stamp `0x20110422` is intact, so the chip-erase path cannot be selected.

---

## 1. What you need
- A Windows PC (7/8/10/11; x64 or ARM). The updater is a 32-bit app from 2011.
- Pioneer's official updater: `updtDJM-T1_3_00.zip` from
  https://downloads.support.alphatheta.com/firmwares/dj-mixers/DJM-T1/updtDJM-T1_3_00.zip
- **7-Zip** (https://www.7-zip.org). Don't run `updtDJM-T1_3_00.exe` directly for the custom files. It is a self-extractor that unpacks its own embedded UPD to a temp folder and runs from there.
- A good, short USB cable plugged straight into the PC (no hub). A cable that drops mid-flash is the main risk.
- **No Pioneer audio driver is needed for flashing.** The updater (`pcupdate.dll`) talks to the mixer through Windows' built-in HID driver. In update mode the mixer still shows up as `VID_08E4 PID_015E`.

## 2. Prepare the updater folder
1. Unzip `updtDJM-T1_3_00.zip`. You get `updtDJM-T1_3_00.exe`.
2. Right-click `updtDJM-T1_3_00.exe`, then 7-Zip → *Extract to "updtDJM-T1_3_00\"*. You get three files:
   `DJMT1UpdateProgram.exe`, `pcupdate.dll`, `DJMT1MAIN.UPD`.
3. Rename Pioneer's `DJMT1MAIN.UPD` to `DJMT1MAIN.UPD.orig` and keep it.
4. Copy the stage file you're flashing into that folder and **rename it to exactly `DJMT1MAIN.UPD`**. The updater only loads that exact file name, from the folder that holds `DJMT1UpdateProgram.exe`.
5. Optional check in PowerShell:
   `Get-FileHash .\DJMT1MAIN.UPD -Algorithm SHA256` should match the table above.

What the updater checks (from static analysis of `DJMT1UpdateProgram.exe`):
- the header must start with `DJM-T1 MAIN     Ver`;
- the CRC-16/XMODEM in the last 2 bytes must match.

It reads the version (`3.00`) **for display only**. We found no comparison against the mixer's installed version, so flashing 3.00 over 3.00 isn't refused. It never looks for a signature. Both stage files pass these checks.

## 3. Flash (same steps for Stage 1 and Stage 2)
1. Close every DJ app (rekordbox, Serato, Traktor, DJM-T1 Setting Utility).
2. Turn the DJM-T1 **off**. Connect USB to the PC.
3. **Hold FX2 EFFECT ON/OFF + SELECT (deck B/D side)** and turn the power **on**. Keep holding until the **top LED of the CH2 level meter blinks**. That blink means update mode.
   (This key check runs in the boot code, so it works even when the main firmware is damaged.)
4. Double-click `DJMT1UpdateProgram.exe`, pick a language, then OK.
5. Check that it shows *Update Version: Ver. 3.00* (true for both stages), then click **Start**.
6. **Don't unplug, power off, sleep the PC or touch the mixer** until the progress bar is full. This takes about 1 minute on Win 7+.
7. When it reports completion, click OK. All CH1 and CH2 meter LEDs light up. Power-cycle the mixer normally (no buttons held).

## 4. Stage 1 pass criteria (all must hold before Stage 2)
- [ ] The updater finished with no error dialog.
- [ ] The mixer boots normally after the power cycle.
- [ ] Version check: hold **UTILITY (WAKE UP)** >1 s, then press **LOAD (DUPLICATE) A**. Expect 3 segments lit on CH1, 0 on master and 0 on CH2 (= 3.00).
- [ ] The mixer works as before: LINE/PHONO, crossfader, FX/LFO, headphones.
- [ ] USB audio and MIDI still work with the Pioneer driver in your usual software.
- [ ] Baseline for Stage 2 (optional but useful): on a PC **without** the Pioneer driver (see §6), open a MIDI monitor and move a fader. Stock firmware is expected to send **nothing**. Write down what you see.

## 5. Stage 2 (MIDI-ungate experiment)
Only after Stage 1 passes. Repeat §2 step 4 with `stage2_DJMT1MAIN_v300_midiungate.UPD` renamed to `DJMT1MAIN.UPD`, then follow §3.
The update version still reads 3.00, so the LED version check can't tell Stage 1 and Stage 2 apart. The difference only shows in MIDI behaviour.

## 6. Testing MIDI after Stage 2 (without the Pioneer driver)
The Pioneer driver (INF `USB\VID_08E4&PID_015E&MI_00`) binds **only the vendor audio interface**. The MIDI interface is always handled by Windows' class driver. The Pioneer driver is what "arms" the mixer and keeps the audio and HID session alive. To test whether the firmware streams MIDI on its own:
1. Remove the driver: *Settings → Apps → "Pioneer DJM-T1 Driver" → Uninstall*, or in Device Manager uninstall **PIONEER DJM-T1** and tick *delete the driver software*. Reboot. A second PC that never had the driver works too.
2. Plug in the mixer and boot it normally. In Device Manager, *Sound, video and game controllers* should list a USB audio/MIDI device for the DJM-T1. A yellow "!" on the vendor audio interface is expected without the driver.
3. Open a MIDI monitor: **MIDI-OX** (http://www.midiox.com) or **Pocket MIDI** (Microsoft Store / https://www.morson.jp). Select the DJM-T1 MIDI input.
4. Move a channel fader, the crossfader and a knob. Press a button.
   - **Pass:** Control Change / Note messages appear, without any Pioneer software running.
   - **Partial:** messages appear only after a Pioneer app or driver has run once since power-up. That would mean the vendor "arm" is still needed. Report it; that's the next patch target.
   - **No messages:** same as stock. Report it; the remaining gate is elsewhere.
5. Also confirm that audio, mixer functions and the Pioneer-driver workflow still behave normally (reinstall the driver for this).

## 7. If something goes wrong (recovery)
- **Updater says no device / can't connect:** the mixer isn't in update mode. Redo §3 step 3; the CH2 top LED must blink. Try another USB port (rear, USB 2.0 if available) and another cable. Run the updater as administrator.
- **Updater says "error in the update file":** the file isn't named exactly `DJMT1MAIN.UPD`, it's in the wrong folder, or it's corrupted. Re-check the SHA-256.
- **Error during flashing, cable dropped, or power lost:** boot and emergency code are never erased in this flash mode, so the mixer stays recoverable.
  1. Power off. Hold FX2 ON/OFF + SELECT, then power on. The CH2 top LED should blink. Even without the keys, a mixer whose main firmware is missing drops into update mode by itself.
  2. Put back Pioneer's original (`DJMT1MAIN.UPD.orig` → `DJMT1MAIN.UPD`, or the Stage 1 file) and flash again.
- **Stage 2 boots but something misbehaves** (audio glitches, freezes, MIDI flood): enter update mode and flash **Stage 1** to return to stock.
- **The mixer won't show the blinking update LED at all** (shouldn't happen with these files): stop and report back. Don't keep power-cycling it during a flash.

## 8. Known limits and risks
- Stage 2 changes a single branch. It may not be enough if the vendor arm flags are also required on your setup (see §6 "Partial").
- The device has a second, non-HID upload mode that checks a 32-bit byte-sum. The Windows updater doesn't use it (it uses the HID `F0/F1` packets), and Pioneer's own v3.00 image doesn't carry a valid byte-sum either, so none was added.
- All findings come from static analysis (Ghidra/Capstone). Nothing has been tested on hardware yet.

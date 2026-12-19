# Pioneer DJM-T1 — class-compliant UAC2 firmware + routing utilities

Makes the **Pioneer DJM-T1** a driverless USB Audio Class 2.0 device and provides small native utilities to set its
USB input routing from macOS and Android.

**Verified on real hardware** — Pioneer DJM-T1 + iPad Air M4 + Mac mini M2 Pro:
all **6-in / 6-out 48 kHz / 24-bit** audio channels, **USB-MIDI**, and **DVS timecode** work natively,
with no Pioneer driver installed.

## Layout

| Folder | What it is |
|---|---|
| [`firmware/`](firmware/) | Stage 3.1 UAC2 firmware patch: Python patcher + verifier scripts, test guide, feasibility study, reverse-engineering notes and evidence |
| [`macos-routing-app/`](macos-routing-app/) | **DJM-T1 Routing** — native macOS menu-bar app (Swift/AppKit/IOKit) that switches CH1/CH2 CD/LINE ↔ PHONO, USB 5/6 source and output level, and re-applies saved settings automatically when the DJM-T1 is plugged in |
| [`android-routing-app/`](android-routing-app/) | **DJM Routing** v1.3 — Android (USB OTG) routing utility for Pioneer DJM mixers, including the DJM-T1. For DJM-T1 + iPad users: set the routing from the phone, then plug the mixer into the iPad |

## Using the DJM-T1 with an iPad (Android utility)

The Android routing utility (`PioneerRouting-1.3.apk`) is **for anyone using the DJM-T1 with an iPad**.
iPadOS does not allow user apps to send vendor USB control transfers, so an iPad app cannot change the DJM-T1's
USB input routing itself. An Android phone can: set the routing from the phone first, then move the mixer to the iPad.

1. Power on the DJM-T1 and plug its USB cable into your **Android phone** (via USB-OTG) running the Android routing app.
2. In the app, select **CD/LINE** or **PHONO** for CH1 / CH2 (plus any USB 5/6 source or output level setting you want).
3. Unplug the USB cable from the Android phone and plug it straight into your **iPad**. You're good to go:
   the mixer keeps the routing while it stays powered on.

> **Power-cycle note:** the DJM-T1 resets its USB input routing back to default every time you turn the mixer off and
> back on. After a power restart, repeat the steps above whenever you need non-default routing (for example **PHONO** for DVS).

On a Mac you don't need the Android app: the macOS menu-bar utility ([`macos-routing-app/`](macos-routing-app/))
sets the routing directly and can re-apply your saved settings automatically when the DJM-T1 is plugged in.

## Downloads (ready to use)

See the [**v1.0 Release**](https://github.com/Xess/djm-t1-uac2/releases/tag/v1.0):

- `djm-t1-stage3-1-uac2-kit.zip` — flashable `stage3_1_uac2_audio.UPD` + test guide
- `DJM-T1-Routing-macOS.zip` — built `DJM-T1 Routing.app` (Apple Silicon, ad-hoc signed)
- `PioneerRouting-1.3.apk` — Android app v1.3

Raw firmware images (`.bin` / `.UPD`) and vendor downloads are intentionally not committed to git.

## Firmware: flashing (short)

1. Download the Stage 3.1 kit from the v1.0 Release.
2. Power on the DJM-T1 in **Update Mode**: hold **FX2 ON/OFF + SELECT** while switching power on (CH2 top LED blinks).
3. On Windows, put `stage3_1_uac2_audio.UPD` into the official Pioneer updater folder renamed to `DJMT1MAIN.UPD` and run the updater.
   Details: [`firmware/WINDOWS_FLASH_GUIDE.md`](firmware/WINDOWS_FLASH_GUIDE.md), [`firmware/patches/STAGE3_1_TEST_GUIDE.md`](firmware/patches/STAGE3_1_TEST_GUIDE.md).

To rebuild the patch from source you need Pioneer's stock v3.00 `DJMT1MAIN.UPD` (from the official updater download);
unpack it with `firmware/tools/upd.py` to `firmware/fw/DJMT1MAIN_v300_flash.bin`, then run
`firmware/patches/build_stage3_1_uac2.py` (requires Python 3 + `capstone`). The scripts use absolute
`/workspace/djm-t1/...` paths from the original analysis box — adjust them for your checkout.

### Emergency recovery

If an update fails or the mixer misbehaves, power off, hold **FX2 ON/OFF + SELECT**, and power on to enter update mode,
then flash Pioneer's stock v3.00 firmware again. The Stage 3.1 patch is a PROGRAM-class update and never touches the
**bootloader / emergency updater region (`0x00000–0x3FFFF`)**, which owns the HID update path — so the mixer stays
recoverable even if the main program is damaged (a mixer with missing main firmware drops into update mode by itself).

## USB routing protocol (verified on hardware)

Vendor control transfer, `bmRequestType 0x40`, `bRequest 0x03`, `wLength 0`, no data payload.

| Setting | wIndex | wValue options |
|---|---|---|
| CH1 (USB 1/2) | `0x8002` | `0x1100` CD/LINE (default), `0x1103` PHONO |
| CH2 (USB 3/4) | `0x8002` | `0x2200` CD/LINE (default), `0x2203` PHONO |
| USB 5/6 | `0x8002` | `0x1306` CH1 Post-Fader, `0x2306` CH2 Post-Fader, `0x0307` Cross Fader A (default), `0x0308` Cross Fader B, `0x0309` MIC/AUX, `0x030A` REC OUT |
| Output Level | `0x8003` | `0x0000` -19 dB (default), `0x0100` -15 dB, `0x0200` -10 dB, `0x0300` -5 dB |

The mixer does not report its routing back, so the utilities show the last value they sent. USB returns are chosen
with the physical CH1/CH2 input selector switches on the top panel.

## Building the utilities

- macOS: `cd macos-routing-app && ./build.sh` (Xcode command-line tools, arm64).
- Android: `cd android-routing-app && ./gradlew assembleRelease`. Release signing reads `keystore.properties`
  from the path in `PIONEER_ROUTING_KEYSTORE_PROPS` (or the project root, git-ignored); without it the release
  build falls back to the debug key. No keystore or password is stored in this repository.

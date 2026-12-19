# DJM Routing for Android

An Android phone talks **directly** to a Pioneer DJ / AlphaTheta DJM mixer over a USB OTG cable and sets the mixer's USB routing: what each USB send carries (LINE / PHONO / DIGITAL / MIX …), the USB output level, and (on mixers that have it) which channel each USB return feeds. It works like Pioneer's DJM Setting Utility. It has no bridge or soldering, and no Pioneer logos.

- **APK:** `out/PioneerRouting.apk` (1.3 MB, release build, R8-minified, signed with a key that stays on the build box)
- **Android 5.0 (API 21) or newer**, phone or tablet, portrait or landscape, dark theme
- **Same routing tables as the iPad app:** up to 1.1, app/src/main/assets/djm_models.json was byte-identical to pioneer-routing-ipad/Shared/Resources/djm_models.json. Since 1.2 the Android copy also has the DJM-T1, and a unit test checks that everything else is still identical.

| Mixer | What the app does |
|---|---|
| DJM-A9, **DJM-S11**, V10, 900NXS2, 750MK2, 450, 250MK2, 750, 850 | **Verified** codes from the Linux driver. Sends. |
| **DJM-T1** (08E4:015E, added in 1.2, Android only) | **Verified** codes from the DJM-T1 v3.00 firmware (FUN_0c06c2e4). Sends. USB 1/2 and 3/4: CD/LINE / PHONO (fixed in 1.3: 0x1100/0x2200 = CD/LINE, 0x1103/0x2203 = PHONO); USB 5/6: CH1/CH2 Post-Fader, Cross Fader A/B, MIC/AUX, REC OUT; USB output level -19/-15/-10/-5 dB. No USB return setting (top-panel switches). |
| DJM-S7, DJM-S9 | **Inferred** (copied from the S11 because the manual lists match). Sends **only** after you turn on *Allow unverified tables*. |
| DJM-S5, DJM-S3, any other 2B73/08E4 device | Shows the model or USB VID:PID and **"Routing not supported yet"**. Sends nothing. |

## Using the DJM-T1 with an iPad

This Android app is **for anyone using the DJM-T1 with an iPad**. iPadOS does not allow user apps to send vendor USB
control transfers, so an iPad app cannot change the DJM-T1's USB input routing itself. Use this app on an Android phone
to set the routing, then move the mixer to the iPad:

1. Power on the DJM-T1 and plug its USB cable into your **Android phone** (via USB-OTG) with this app installed.
2. Select **CD/LINE** or **PHONO** for CH1 / CH2 (plus any USB 5/6 source or output level setting you want).
3. Unplug the USB cable from the Android phone and plug it straight into your **iPad**. You're good to go:
   the mixer keeps the routing while it stays powered on.

> **Power-cycle note:** the DJM-T1 resets its USB input routing back to default every time you turn the mixer off and
> back on. After a power restart, repeat these steps whenever you need non-default routing (for example **PHONO** for DVS).

## 1. What you need

**Phone:** it must support **USB OTG (host mode)**, which most phones from ~2014 on do.
- Some phones (Oppo, Realme, OnePlus, Vivo, some Xiaomi) have an **OTG switch** under Settings › Additional settings / Connected devices › *OTG connection*. Turn it on. It often switches itself off after ~10 minutes of no use.
- If unsure, plug in any USB stick with the OTG adapter. If the phone sees it, OTG works.
- If the phone has no OTG, the app opens in **No USB host** state. Demo mode still works.

**Cable:** the phone end must be the *host* end. Your S11 and S7 have **USB Type-B** computer ports (S11 manual: "USB type B … 2 sets"; S7 manual: "Type B … 2 sets"). The A9 has Type-B or Type-C.

| Your phone's port | Buy / use |
|---|---|
| **USB-C** | A **USB-C (male) to USB-B (male)** cable, the "printer cable" kind (one cable, simplest). Or a **USB-C OTG adapter** (USB-C male → USB-A female) plus the mixer's normal USB-A to USB-B cable. |
| **micro-USB** | A **micro-USB OTG adapter/cable** (micro-B male → USB-A female) plus the mixer's normal USB-A to USB-B cable. A plain micro-USB charging cable will **not** work: OTG cables have the ID pin grounded. |

**Power:** the phone must supply 5 V on the cable (all OTG-capable phones do). The S11 / S7 / A9 run from mains power, so they draw almost nothing from the phone; the 5 V is only how the mixer sees a host. The phone **will not charge** while it is the USB host, so start with a charged battery. (The DJM-S5 is USB-bus-powered from its own power port, and is unsupported anyway.)

## 2. Install the APK

1. Get `PioneerRouting.apk` onto the phone: Google Drive, LINE / Messenger to yourself, a USB cable from a computer (copy into *Download*), or `adb install PioneerRouting.apk`.
2. Allow installing it:
   - **Android 8 and newer:** tap the APK in *Files*. Android asks to allow *Install unknown apps* for that app (Files / Chrome / Drive). Allow it, go back, tap **Install**.
   - **Android 5 – 7:** Settings › Security › **Unknown sources** → on, then tap the APK.
   - If **Play Protect** says "unrecognised developer", tap *More details* → **Install anyway**. The app has no internet permission. Its only permissions are USB (granted per mixer) and an *optional* microphone permission, explained below.
3. Updates must be signed with the same key. Keep using APKs built on the same box.

Via ADB: enable Developer options (tap *Build number* 7×) › **USB debugging**, then `adb install -r out/PioneerRouting.apk`.

## 3. Using it

- **Demo mode** (no mixer): ⚙ › Connection › *Demo*. It simulates an A9, S11, S7 (unverified) and S5 (unsupported). Nothing is sent anywhere.
- **Real mixer:** switch the mixer on and plug the phone in. Android shows *"Open DJM Routing to handle DJM-S11?"*. Tick **"Always open DJM Routing when … is connected"** (*use by default*) and tap OK. The app opens, shows the model and **Connected via USB**. It sends nothing until you tap a setting.
  - **If the "Always" checkbox is missing:** for mixers that have a USB audio *input* interface (e.g. the S11), Android only offers that checkbox if the app holds the microphone permission (AOSP SystemUI `UsbConfirmActivity`: *"Only show the 'always use' checkbox if there is no USB/Record warning"*). Use ⚙ › **Grant microphone permission** once. The app never records audio. Without it, Android asks each time you plug in.
  - On Android 12+, if the **microphone privacy toggle** (quick settings) is on (microphone blocked), Android refuses USB access to devices with audio capture. Unblock it.
- **MIXER OUTPUT:** one box per USB send, with **LINE / PHONO / DIGITAL** quick buttons plus the full pull-down. Fixed pairs (e.g. A9 USB 11/12 FX SEND, S11 USB 7/8 + 9/10 FX SEND) are shown locked. **USB Output Level** is at the bottom.
- **MIXER INPUT:** USB return → channel (750MK2 / 450 / 250MK2). Other mixers set it on the hardware.
- **ABOUT:** USB ID, evidence and sources for the table.
- **There is no read-back.** The mixer cannot report its routing (the Linux driver only writes too). The boxes show what this app **last sent to that model** (stored on the phone), or the Linux defaults. **Send All** re-applies everything after the mixer was power-cycled. **Reset to Defaults** sends the Linux driver defaults.

## 4. First test checklist (do it yourself, at the mixer)

1. [ ] Use the **S11** first (verified codes). Mixer on, volume low, a record or line source playing on **CH1**.
2. [ ] Plug in the phone and accept the prompt with *Always open*. The header says **DJM-S11** and **Connected via USB**.
3. [ ] Have a computer on the S11's **other** USB port (USB B) recording USB 1/2 (e.g. Audacity), or note what Serato shows on the CH1 USB send.
4. [ ] Make **one change**: CH1 (USB 1/2) → **LINE** if your source is on LINE (or PHONO for a turntable).
5. [ ] **Confirm by ear:** the recorded / monitored USB 1/2 signal switches to that source. The bottom bar shows `wValue=0x0100 wIndex=0x8002` for LINE (0x0103 for PHONO) and `EP0, no interface claimed`.
6. [ ] Check that audio on the **other** USB port kept playing. Note whether the change affected that port too: nobody knows yet whether routing is per port or global.
7. [ ] Only then try other options, Send All, and the output level.
8. [ ] If you see `controlTransfer returned -1`: unplug and replug, try again. Only then try ⚙ › *claimInterface fallback* (it may interrupt USB audio for a moment). Write down what happened either way.
9. [ ] S7: same test only after turning on *Allow unverified tables*. If it works by ear, tell me and the S7 can become "verified by test". The USBPcap capture (iPad REPORT.md §10) is still the proper proof.

## 5. Does `controlTransfer` work without `claimInterface`? (evidence)

**Yes, by design of the Linux kernel underneath Android.** The app never claims or detaches the audio interfaces.

1. `UsbDeviceConnection.controlTransfer()` → JNI `android_hardware_UsbDeviceConnection_control_request` → libusbhost `usb_device_control_transfer()` → `ioctl(fd, USBDEVFS_CONTROL, …)` ([AOSP libusbhost/usbhost.c](https://android.googlesource.com/platform/system/core/+/refs/heads/main/libusbhost/usbhost.c), [android_hardware_UsbDeviceConnection.cpp](https://android.googlesource.com/platform/frameworks/base/+/refs/heads/main/core/jni/android_hardware_UsbDeviceConnection.cpp)). There is no interface check in Android's own code.
2. In the kernel, `drivers/usb/core/devio.c` `check_ctrlrecip()` (copy in `pioneer-routing-ipad/research/devio.c`, L881-938):
   - `if (USB_TYPE_VENDOR == (USB_TYPE_MASK & requesttype)) return 0;` A **vendor** request (our 0x40) passes before any interface-ownership check.
   - Independently, the interface check only runs for `USB_RECIP_INTERFACE` / `USB_RECIP_ENDPOINT`. Our request is `USB_RECIP_DEVICE`, so even an old kernel without the vendor line lets it through.
3. So the kernel's `snd-usb-audio` (if Android binds it) keeps its interfaces and USB audio keeps streaming.
4. `claimInterface(intf, force=true)` is the only call that detaches a kernel driver (`usb_device_connect_kernel_driver(device, id, false)` on EBUSY). `releaseInterface()` reconnects it in current AOSP. The app does **neither** on the normal path. A unit test asserts that a successful send makes zero claim calls.

**Fallback (off by default, ⚙ › claimInterface fallback):** only when a transfer fails does the app claim **one** non-audio interface with force, retry once, and release. It picks a HID interface first (the S11 has one), else a vendor interface with no endpoints (control-only). It never picks an audio class or isochronous interface. It warns that audio may drop out. A failed transfer usually means the mixer STALLed the code, so claiming probably won't help. This is untested on real mixers.

**Also note:** if the phone's kernel has the Linux DJM quirk (kernels with S11/A9 support), the kernel itself sends its **default routing when the mixer is plugged in**, the same as on Linux PCs. Use **Send All** afterwards.

## 6. Build (on the box)

```
. /workspace/toolchains/android-env.sh          # JDK 21, Android SDK 35, Gradle 8.11.1
cd /workspace/pioneer-routing-android
./gradlew :app:testDebugUnitTest                # 11 table/encoding/USB tests + 10 screenshot tests
./gradlew :app:recordRoborazziDebug             # writes screens/*.png
./gradlew :app:assembleRelease && cp app/build/outputs/apk/release/app-release.apk out/PioneerRouting.apk
```
- The release key is kept outside the project (not in this repository), never shipped and never sent. Without it, release builds fall back to the debug key.
- **Screenshots:** no emulator here (the box has no KVM). `screens/` is rendered by **Roborazzi + Robolectric** (native graphics, Android 14 framework) from the real Compose UI in demo state, at 360×760 dp portrait and 760×360 dp landscape.
- Kotlin 2.0.21, AGP 8.7.3, Compose BOM 2024.12.01 (Compose 1.7, the last line that supports minSdk 21), Material 3. No internet permission.

## 7. Files
- `app/src/main/java/com/vjxess/djmrouting/core/`: `DjmCatalog.kt` (port of the iPad `DJMModelCatalog`), `Routing.kt` (request encoding, session, demo)
- `…/usb/Ep0Sender.kt`: the only place a USB request is made (0x40/0x03, wIndex 0x8002/0x8003/0x8016 only), plus the fallback
- `…/usb/UsbMixers.kt`: UsbManager discovery, permission and openDevice
- `…/ui/`: Compose screen, state and ViewModel
- `app/src/main/res/xml/device_filter.xml`: vendor 0x2B73 (11123) and 0x08E4 (2276)
- `app/src/test/…/DjmCoreTest.kt`: same expected values as the Swift tests, e.g. 900NXS2 CH2 PHONO = `40 03 03 02 02 80 00 00`
- `app/src/test/…/ScreenshotTest.kt`: renders `screens/`

Safety: no USB command has been sent to any real mixer during development. All tests use fakes.

# DJM-T1 Routing (macOS menu-bar utility)

Native Swift + AppKit + IOKit menu-bar app that sets the Pioneer **DJM-T1** (USB `08E4:015E`) USB input routing
(CD/LINE vs PHONO for CH1 / CH2, the USB 5/6 source, and the USB output level), runs in the background, and
re-sends your saved settings automatically whenever the DJM-T1 is plugged into the Mac.

- Installed app: `/Applications/DJM-T1 Routing.app` (bundle id `com.xess.djm-t1-routing`, `LSUIElement`, ad-hoc signed)
- Source on the Mac mini: `~/djm-t1-mac-utility/`
- Log: `~/Library/Logs/DJM-T1-Routing.log`

## Protocol (verified on hardware with the Android app v1.3)

Control transfer `bmRequestType 0x40`, `bRequest 0x03`, `wLength 0`, no payload.

| Setting | wIndex | Options (wValue) |
|---|---|---|
| CH1 (USB 1/2) | 0x8002 | 0x1100 CD/LINE (default), 0x1103 PHONO |
| CH2 (USB 3/4) | 0x8002 | 0x2200 CD/LINE (default), 0x2203 PHONO |
| USB 5/6 | 0x8002 | 0x1306 CH1 Post-Fader, 0x2306 CH2 Post-Fader, 0x0307 Cross Fader A (default), 0x0308 Cross Fader B, 0x0309 MIC/AUX, 0x030A REC OUT |
| Output Level | 0x8003 | 0x0000 -19 dB (default), 0x0100 -15 dB, 0x0200 -10 dB, 0x0300 -5 dB |

## How it talks to the mixer

`IOUSBDeviceInterface` (plugin `kIOUSBDeviceUserClientTypeID`, interface `kIOUSBDeviceInterfaceID`) is created for the
`IOUSBHostDevice` service and `DeviceRequest()` is called **without** `USBDeviceOpen()`, so `AppleUSBAudio` keeps the
audio interfaces. Only if `DeviceRequest` returns `kIOReturnNotOpen` does it do `USBDeviceOpen()` -> `DeviceRequest` -> `USBDeviceClose()`.
No interface is claimed or detached.

Hot-plug: `IONotificationPortCreate` on the main run loop, `kIOMatchedNotification` + `kIOTerminatedNotification` for
`IOUSBHostDevice` with idVendor 2276 / idProduct 350; both iterators are drained at registration.
On attach (and at launch if already attached) with Auto-Apply on: wait 400 ms, send the 4 saved transfers,
retry once after 500 ms if any failed.

## Menu

Status header, last-status line, CH1 and CH2 CD/LINE / PHONO (click = save + send if connected),
USB 5/6 Source and Output Level submenus, Auto-Apply on Plug-In (default ON), Apply All Now,
Launch at Login (writes `~/Library/LaunchAgents/com.xess.djm-t1-routing.plist`, RunAtLoad), Quit.

The mixer has no read-back, so checkmarks show what the app last saved/sent.

## Command line

```
"/Applications/DJM-T1 Routing.app/Contents/MacOS/DJM-T1 Routing" --status         # exit 0 connected, 2 not connected
"/Applications/DJM-T1 Routing.app/Contents/MacOS/DJM-T1 Routing" --test           # send saved settings, print IOKit results (0 OK, 1 failed, 2 not connected)
"/Applications/DJM-T1 Routing.app/Contents/MacOS/DJM-T1 Routing" --send-defaults  # send boot defaults
"/Applications/DJM-T1 Routing.app/Contents/MacOS/DJM-T1 Routing" --log            # show log tail
```

## Build

```
cd ~/djm-t1-mac-utility && ./build.sh        # builds, ad-hoc signs, installs to /Applications
open "/Applications/DJM-T1 Routing.app"
```

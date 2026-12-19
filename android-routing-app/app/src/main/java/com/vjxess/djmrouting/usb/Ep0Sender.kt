package com.vjxess.djmrouting.usb

import com.vjxess.djmrouting.core.DjmRequest
import java.io.IOException

/** The two UsbDeviceConnection calls we use, behind an interface so unit tests can check the exact bytes. */
interface Ep0 {
    fun controlTransfer(requestType: Int, request: Int, value: Int, index: Int, buffer: ByteArray?, length: Int, timeoutMs: Int): Int
    /** claimInterface(device.getInterface(position), force) */
    fun claimInterface(position: Int, force: Boolean): Boolean
    fun releaseInterface(position: Int): Boolean
}

/** What we need to know about each interface to pick a safe fallback. */
data class IfaceInfo(val position: Int, val id: Int, val cls: Int, val subclass: Int, val endpointCount: Int, val hasIsochronous: Boolean) {
    val isAudio: Boolean get() = cls == 1 /* USB_CLASS_AUDIO */ || hasIsochronous
}

/**
 * Sends one DJM request on EP0.
 *
 * Normal path: NO claimInterface. Android's UsbDeviceConnection.controlTransfer() -> libusbhost
 * usb_device_control_transfer() -> ioctl(USBDEVFS_CONTROL). In the Linux kernel (drivers/usb/core/devio.c,
 * check_ctrlrecip()) a request with type VENDOR returns 0 before any interface-ownership check, and a
 * DEVICE-recipient request never reaches the interface check either. So the kernel audio driver can stay
 * bound to the audio interfaces and keep streaming.
 *
 * Fallback (off unless the user enables it): claim ONE non-audio interface with force=true (this detaches
 * that interface's kernel driver), retry once, release (AOSP release_interface reconnects the kernel driver).
 */
class Ep0Sender(
    private val ep0: Ep0,
    private val interfaces: List<IfaceInfo>,
    private val allowClaimFallback: Boolean,
    private val timeoutMs: Int = 1000,
) {
    /** How the last request got through, for the UI/log. */
    var lastPath: String = ""
        private set

    fun send(req: DjmRequest) {
        require(req.bmRequestType == 0x40 && req.bRequest == 0x03 && req.wIndex in DjmRequest.ALLOWED_WINDEX)
        val r = transfer(req)
        if (r >= 0) { lastPath = "EP0, no interface claimed"; return }
        if (!allowClaimFallback) {
            throw IOException("controlTransfer returned $r (mixer refused or USB error). Nothing was claimed. " +
                "If this repeats, see Settings › claimInterface fallback.")
        }
        val iface = fallbackInterface()
            ?: throw IOException("controlTransfer returned $r and there is no non-audio interface that is safe to claim.")
        if (!ep0.claimInterface(iface.position, true)) throw IOException("controlTransfer returned $r; claimInterface(${iface.id}) failed too.")
        try {
            val r2 = transfer(req)
            if (r2 < 0) throw IOException("controlTransfer returned $r2 even with interface ${iface.id} claimed — the mixer is refusing this request.")
            lastPath = "EP0 after claiming interface ${iface.id} (class 0x%02X) — audio may have been interrupted".format(iface.cls)
        } finally {
            ep0.releaseInterface(iface.position)
        }
    }

    private fun transfer(req: DjmRequest) =
        ep0.controlTransfer(req.bmRequestType, req.bRequest, req.wValue, req.wIndex, null, 0, timeoutMs)

    /** HID first (S11 has one), then a vendor interface with no endpoints. Never an audio/isochronous interface. */
    fun fallbackInterface(): IfaceInfo? =
        interfaces.firstOrNull { it.cls == 3 && !it.isAudio }
            ?: interfaces.firstOrNull { it.cls == 0xFF && it.endpointCount == 0 && !it.isAudio }
}

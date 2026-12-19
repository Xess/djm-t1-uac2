package com.vjxess.djmrouting.usb

import android.annotation.SuppressLint
import android.app.PendingIntent
import android.content.Context
import android.content.Intent
import android.hardware.usb.UsbConstants
import android.hardware.usb.UsbDevice
import android.hardware.usb.UsbDeviceConnection
import android.hardware.usb.UsbManager
import android.os.Build
import com.vjxess.djmrouting.core.DetectedMixer
import com.vjxess.djmrouting.core.DjmCatalog
import com.vjxess.djmrouting.core.DjmRequest
import com.vjxess.djmrouting.core.MixerTransport
import java.io.IOException

const val ACTION_USB_PERMISSION = "com.vjxess.djmrouting.USB_PERMISSION"

/** Android USB Host transport. Opens the device but never claims or detaches the audio interfaces. */
class UsbMixers(private val context: Context) : MixerTransport {
    override val displayName = "USB (OTG)"
    private val usb: UsbManager? = context.getSystemService(Context.USB_SERVICE) as? UsbManager
    private val connections = mutableMapOf<String, UsbDeviceConnection>()
    var allowClaimFallback = false
    var lastPath = ""
        private set

    val hasUsbHost: Boolean get() = usb != null &&
        context.packageManager.hasSystemFeature("android.hardware.usb.host")

    /** Every USB device Android has enumerated, Pioneer or not (for the diagnostic list). */
    fun allDevices(): List<UsbDevice> =
        usb?.deviceList?.values?.sortedBy { it.deviceName } ?: emptyList()

    /** Pioneer/AlphaTheta devices: by vendor ID, or by a product/manufacturer name that says so. */
    fun pioneerDevices(): List<UsbDevice> =
        allDevices().filter { isPioneer(it) }

    private fun isPioneer(d: UsbDevice): Boolean {
        if (d.vendorId in DjmCatalog.VENDOR_IDS) return true
        val text = listOfNotNull(runCatching { d.productName }.getOrNull(), runCatching { d.manufacturerName }.getOrNull())
            .joinToString(" ").uppercase()
        return text.contains("DJM") || text.contains("PIONEER") || text.contains("ALPHATHETA")
    }

    @SuppressLint("NewApi")
    fun describe(d: UsbDevice): String {
        val name = listOfNotNull(runCatching { d.manufacturerName }.getOrNull(), runCatching { d.productName }.getOrNull())
            .joinToString(" ").ifBlank { "(no name)" }
        val ifaces = (0 until d.interfaceCount).joinToString(", ") { i ->
            val f = d.getInterface(i)
            "%d:class %d".format(f.id, f.interfaceClass)
        }
        return "%s  ·  USB %04X:%04X  ·  class %d  ·  interfaces [%s]%s".format(
            name, d.vendorId, d.productId, d.deviceClass, ifaces, if (hasPermission(d)) "  ·  access allowed" else "  ·  access not allowed yet")
    }

    fun hasPermission(d: UsbDevice) = usb?.hasPermission(d) == true

    @SuppressLint("NewApi")
    fun toMixer(d: UsbDevice): DetectedMixer {
        val name = if (Build.VERSION.SDK_INT >= 21) d.productName else null
        // getSerialNumber() throws without permission on Android 10+; the connection's serial is used once open.
        val serial = connections[d.deviceName]?.serial
        return DetectedMixer(d.deviceName, d.vendorId, d.productId, name, serial)
    }

    fun requestPermission(d: UsbDevice) {
        val flags = if (Build.VERSION.SDK_INT >= 31) PendingIntent.FLAG_MUTABLE else 0  // system adds EXTRA_PERMISSION_GRANTED
        val pi = PendingIntent.getBroadcast(context, 0, Intent(ACTION_USB_PERMISSION).setPackage(context.packageName), flags)
        usb?.requestPermission(d, pi)
    }

    /** Opens the device file (no claimInterface). Returns false without permission. */
    fun open(d: UsbDevice): Boolean {
        if (connections.containsKey(d.deviceName)) return true
        val u = usb ?: return false
        if (!u.hasPermission(d)) return false
        val c = u.openDevice(d) ?: return false
        connections[d.deviceName] = c
        return true
    }

    fun isOpen(id: String) = connections.containsKey(id)

    fun close(id: String) { connections.remove(id)?.close() }
    fun closeAllExcept(ids: Set<String>) { connections.keys.filter { it !in ids }.forEach { close(it) } }

    override fun send(request: DjmRequest, mixer: DetectedMixer) {
        val conn = connections[mixer.id] ?: throw IOException("Mixer not open (unplugged, or USB permission not granted).")
        val dev = usb?.deviceList?.get(mixer.id) ?: throw IOException("Mixer unplugged.")
        val sender = Ep0Sender(ConnectionEp0(conn, dev), interfacesOf(dev), allowClaimFallback)
        sender.send(request)
        lastPath = sender.lastPath
    }

    private class ConnectionEp0(val c: UsbDeviceConnection, val d: UsbDevice) : Ep0 {
        override fun controlTransfer(requestType: Int, request: Int, value: Int, index: Int, buffer: ByteArray?, length: Int, timeoutMs: Int) =
            c.controlTransfer(requestType, request, value, index, buffer, length, timeoutMs)
        override fun claimInterface(position: Int, force: Boolean) = c.claimInterface(d.getInterface(position), force)
        override fun releaseInterface(position: Int) = c.releaseInterface(d.getInterface(position))
    }

    companion object {
        fun interfacesOf(d: UsbDevice): List<IfaceInfo> = (0 until d.interfaceCount).map { i ->
            val f = d.getInterface(i)
            val iso = (0 until f.endpointCount).any { f.getEndpoint(it).type == UsbConstants.USB_ENDPOINT_XFER_ISOC }
            IfaceInfo(i, f.id, f.interfaceClass, f.interfaceSubclass, f.endpointCount, iso)
        }
    }
}

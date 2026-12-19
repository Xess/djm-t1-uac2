package com.vjxess.djmrouting.core

/**
 * One DJM routing command on the default control pipe (EP0).
 * Evidence: Linux sound/usb/mixer_quirks.c snd_djm_controls_update():
 *   snd_usb_ctl_msg(dev, usb_sndctrlpipe(dev, 0), USB_REQ_SET_FEATURE,
 *                   USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE, options[value], wIndex, NULL, 0)
 * => bmRequestType 0x40, bRequest 0x03, wValue = option code, wIndex = control, wLength 0. Write-only.
 */
data class DjmRequest(val wValue: Int, val wIndex: Int) {
    val bmRequestType: Int get() = BM_REQUEST_TYPE
    val bRequest: Int get() = B_REQUEST

    /** 8-byte SETUP packet, little-endian, as on the wire. */
    val setupPacket: List<Int>
        get() = listOf(bmRequestType, bRequest, wValue and 0xff, (wValue shr 8) and 0xff,
            wIndex and 0xff, (wIndex shr 8) and 0xff, 0, 0)

    override fun toString() =
        "bmRequestType=0x%02X bRequest=0x%02X wValue=0x%04X wIndex=0x%04X wLength=0".format(bmRequestType, bRequest, wValue, wIndex)

    companion object {
        const val BM_REQUEST_TYPE = 0x40  // USB_DIR_OUT | USB_TYPE_VENDOR | USB_RECIP_DEVICE
        const val B_REQUEST = 0x03        // USB_REQ_SET_FEATURE
        val ALLOWED_WINDEX = setOf(0x8002, 0x8003, 0x8016)
    }
}

/** A Pioneer/AlphaTheta USB device as seen by a transport. */
data class DetectedMixer(
    val id: String,
    val vendorId: Int,
    val productId: Int,
    val productName: String? = null,
    val serialNumber: String? = null,
) {
    val usbIdString: String get() = usbId(vendorId, productId)
    /** Last-sent routing is remembered per model (USB VID:PID); the mixer cannot be read back. */
    val memoryKey: String get() = usbIdString
}

class RejectedException(msg: String) : Exception(msg)

/** Where the last-sent selection is stored (SharedPreferences in the app, a map in tests). */
interface RoutingMemory {
    fun load(key: String): Map<Int, Int>
    fun save(key: String, selection: Map<Int, Int>)
}

class InMemoryRoutingMemory : RoutingMemory {
    private val data = mutableMapOf<String, Map<Int, Int>>()
    override fun load(key: String) = data[key] ?: emptyMap()
    override fun save(key: String, selection: Map<Int, Int>) { data[key] = selection }
}

/** Anything that can put a DjmRequest on the mixer's EP0. */
interface MixerTransport {
    val displayName: String
    /** Throws on failure. Implementations must only ever send 0x40/0x03. */
    fun send(request: DjmRequest, mixer: DetectedMixer)
}

/**
 * Selection state for one mixer (port of RoutingSession.swift). The mixer is write-only, so "state" =
 * last value this app sent (per model), else the Linux driver defaults.
 */
class RoutingSession(
    val mixer: DetectedMixer,
    val profile: DjmModelProfile,
    private val transport: MixerTransport,
    private val memory: RoutingMemory,
) {
    var allowUnverified = false
    private val selection: MutableMap<Int, Int> = profile.defaults.toMutableMap().apply {
        for ((k, v) in memory.load(mixer.memoryKey)) {
            val c = profile.controls.getOrNull(k) ?: continue
            if (c.options.any { it.code == v }) this[k] = v
        }
    }

    fun selectedCode(control: DjmControl): Int = selection[control.index] ?: control.defaultOption.code
    fun snapshot(): Map<Int, Int> = selection.toMap()

    /** Validates, sends, then remembers. Blocking: call off the main thread. */
    fun select(option: DjmOption, control: DjmControl): DjmRequest {
        if (option !in control.options) throw RejectedException("option not valid for ${control.alsaName}")
        if (!profile.isVerified && !allowUnverified) {
            throw RejectedException("${profile.model} table is inferred, not verified. Turn on \"Allow unverified tables\" in Settings to try it.")
        }
        val req = control.request(option)
        check(req.wIndex in DjmRequest.ALLOWED_WINDEX)
        transport.send(req, mixer)
        selection[control.index] = option.code
        memory.save(mixer.memoryKey, selection.toMap())
        return req
    }

    /** Re-send every control, e.g. after the mixer was power-cycled. Returns the requests sent. */
    fun sendAll(): List<DjmRequest> = profile.controls.map { c ->
        val code = selectedCode(c)
        select(c.options.first { it.code == code }, c)
    }

    fun resetToDefaults(): List<DjmRequest> = profile.controls.map { select(it.defaultOption, it) }
}

/** Simulated mixers so the app can be tried with no hardware. */
class DemoTransport(catalog: DjmCatalog) : MixerTransport {
    override val displayName = "Demo (no hardware)"
    val log = mutableListOf<String>()
    val mixers: List<DetectedMixer> =
        listOf("DJM-A9", "DJM-S11", "DJM-S7").mapNotNull { catalog.profile(it) }.map {
            DetectedMixer("demo-${it.model}", it.vendorId, it.productId, it.model, "DEMO")
        } + DetectedMixer("demo-DJM-S5", DjmCatalog.PIONEER_DJ_VID, 0xFFFF, "DJM-S5", "DEMO") // PID unknown: placeholder

    override fun send(request: DjmRequest, mixer: DetectedMixer) {
        log += "${mixer.productName ?: mixer.usbIdString}: $request"
    }
}

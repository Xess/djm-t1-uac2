package com.vjxess.djmrouting.core

import org.json.JSONObject

/**
 * Kotlin port of Shared/Sources/DJMCore/DJMModelCatalog.swift (iPad app).
 * Reads the SAME file, assets/djm_models.json (= Shared/Resources/djm_models.json), generated from
 * Linux sound/usb/mixer_quirks.c + the cited djm_overlays.json.
 */

/** wIndex values (Linux SND_DJM_WINDEX_*). */
enum class DjmControlKind(val wIndex: Int) {
    /** 0x8002: what each USB send (record) stereo pair carries ("Audio Output" in Pioneer's utility). */
    CAP(0x8002),
    /** 0x8003: USB output (record) level. */
    CAPLVL(0x8003),
    /** 0x8016: which mixer channel each USB return (playback) pair feeds. */
    PB(0x8016);

    companion object {
        fun from(raw: String) = when (raw) {
            "cap" -> CAP; "caplvl" -> CAPLVL; "pb" -> PB
            else -> throw IllegalArgumentException("unknown control kind $raw")
        }
    }
}

data class DjmOption(
    /** wValue sent to the mixer (high byte = stereo pair, low byte = source type). */
    val code: Int,
    val label: String,
) {
    /** "Control Tone PHONO" -> "PHONO" for the quick buttons. */
    val shortLabel: String get() = label.removePrefix("Control Tone ")
    val isControlTone: Boolean get() = label.startsWith("Control Tone")
}

data class DjmControl(
    val index: Int,
    val kind: DjmControlKind,
    val alsaName: String,
    val options: List<DjmOption>,
    val defaultIndex: Int,
    val source: String,
    val channelNumber: Int? = null,
    val manualName: String? = null,
    /** Explicit USB stereo pair (1 = USB 1/2) for mixers whose wValue high byte is not the pair, e.g. DJM-T1 0x1100. */
    val usbPairOverride: Int? = null,
) {
    val wIndex: Int get() = kind.wIndex
    val defaultOption: DjmOption get() = options[defaultIndex]
    val isChannelSend: Boolean get() = kind == DjmControlKind.CAP && options.any { it.isControlTone }
    val usbPair: Int get() = usbPairOverride ?: ((options.firstOrNull()?.code ?: 0) shr 8)
    val usbPairLabel: String get() = "USB ${usbPair * 2 - 1}/${usbPair * 2}"

    /** Pioneer "Setting Utility" style label, e.g. "CH1 (USB 1/2)", "MIX (USB 9/10)", "USB 3/4 → mixer". */
    val utilityLabel: String
        get() = manualName ?: when (kind) {
            DjmControlKind.CAPLVL -> "USB Output Level"
            DjmControlKind.CAP -> channelNumber?.let { "CH$it ($usbPairLabel)" } ?: "MIX ($usbPairLabel)"
            DjmControlKind.PB -> "$usbPairLabel → mixer"
        }

    /** Title of a channel box: "CH1", "MIX", "USB 1/2". */
    val stripTitle: String
        get() = manualName?.substringBefore(" (") ?: channelNumber?.let { "CH$it" } ?: "MIX"

    fun request(option: DjmOption) = DjmRequest(wValue = option.code, wIndex = wIndex)
}

data class DjmModelProfile(
    val model: String,
    val vendorId: Int,
    val productId: Int,
    val controls: List<DjmControl>,
    val usbIdSource: String,
    val controlsSource: String,
    /** "verified" = wire codes from the Linux driver; "inferred" = copied from a model with an identical manual list. */
    val evidence: String,
    val evidenceNote: String?,
    val manualSource: String?,
    val usbPorts: String?,
    val fixedSends: List<String>,
) {
    val isVerified: Boolean get() = evidence == "verified"
    val outputControls: List<DjmControl> get() = controls.filter { it.kind == DjmControlKind.CAP }
    val levelControl: DjmControl? get() = controls.firstOrNull { it.kind == DjmControlKind.CAPLVL }
    val returnControls: List<DjmControl> get() = controls.filter { it.kind == DjmControlKind.PB }
    /** Kernel default for every control (what Linux writes when the mixer is plugged in). */
    val defaults: Map<Int, Int> get() = controls.associate { it.index to it.defaultOption.code }
    val usbIdString: String get() = usbId(vendorId, productId)
}

data class MissingEvidence(val model: String, val productId: Int?, val what: String)

sealed class Identification {
    data class Supported(val profile: DjmModelProfile) : Identification()
    data class KnownUnsupported(val name: String) : Identification()
    data object NotPioneer : Identification()
}

fun usbId(vid: Int, pid: Int) = "%04X:%04X".format(vid, pid)

class DjmCatalog(json: String) {
    val profiles: List<DjmModelProfile>
    val sourceCommit: String
    val sourceUrl: String
    val missingEvidence: List<MissingEvidence>

    companion object {
        const val PIONEER_DJ_VID = 0x2B73   // Pioneer DJ / AlphaTheta
        const val PIONEER_CORP_VID = 0x08E4 // Pioneer Corp (older DJM-750/850)
        val VENDOR_IDS = setOf(PIONEER_DJ_VID, PIONEER_CORP_VID)

        /** Names for USB IDs without routing tables (manuals.plus USB catalog for 2B73). */
        val KNOWN_MODELS = listOf(
            Triple("DJM-TOUR1", PIONEER_DJ_VID, 0x0009),
            Triple("DJM-S3", PIONEER_DJ_VID, 0x001F),
        )
    }

    init {
        val root = JSONObject(json)
        val src = root.getJSONObject("source")
        sourceCommit = src.getString("commit")
        sourceUrl = src.getString("url")
        val labels = root.getJSONObject("labels")
        fun labelMap(set: String): JSONObject? = labels.optJSONObject(set)?.optJSONObject("map")
        fun lowKey(code: Int) = "0x%02x".format(code and 0xff)
        fun lowLabel(set: String, code: Int): String? = labelMap(set)?.optString(lowKey(code))?.takeIf { it.isNotEmpty() }

        val me = root.optJSONArray("missingEvidence")
        missingEvidence = (0 until (me?.length() ?: 0)).map {
            val o = me!!.getJSONObject(it)
            MissingEvidence(o.getString("model"), if (o.isNull("productID")) null else o.getInt("productID"), o.getString("what"))
        }

        val devs = root.getJSONArray("devices")
        profiles = (0 until devs.length()).map { di ->
            val d = devs.getJSONObject(di)
            val overrides = d.optJSONObject("labelOverrides")
            val names = d.optJSONObject("controlNames")
            fun label(kind: DjmControlKind, code: Int): String {
                // Full-code override ("0x1306") wins, for options that share a low byte (DJM-T1 0x1306 / 0x2306).
                if (kind == DjmControlKind.CAP) overrides?.optString("0x%04x".format(code))?.takeIf { it.isNotEmpty() }?.let { return it }
                if (kind == DjmControlKind.CAP) overrides?.optString(lowKey(code))?.takeIf { it.isNotEmpty() }?.let { return it }
                return when (kind) {
                    DjmControlKind.CAPLVL -> {
                        val set = if (d.getString("levelLabelSet") == "high") "levelHigh" else "levelCommon"
                        labelMap(set)?.optString("0x%04x".format(code))?.takeIf { it.isNotEmpty() } ?: "0x%04X".format(code)
                    }
                    DjmControlKind.PB -> lowLabel("playback", code) ?: "0x%04X".format(code)
                    DjmControlKind.CAP -> {
                        if (d.getString("captureLabelSet") == "850") lowLabel("capture850", code)?.let { return it }
                        lowLabel("captureCommon", code) ?: lowLabel("captureInferred", code) ?: "0x%04X".format(code)
                    }
                }
            }
            val cs = d.getJSONArray("controls")
            val raw = (0 until cs.length()).map { i ->
                val c = cs.getJSONObject(i)
                val kind = DjmControlKind.from(c.getString("kind"))
                val opts = c.getJSONArray("options")
                val defaultIndex = c.getInt("defaultIndex")
                require(c.getInt("wIndex") == kind.wIndex && defaultIndex < opts.length()) {
                    "bad table ${d.getString("model")} ${c.getString("alsaName")}"
                }
                DjmControl(
                    index = i, kind = kind, alsaName = c.getString("alsaName"),
                    options = (0 until opts.length()).map { DjmOption(opts.getInt(it), label(kind, opts.getInt(it))) },
                    defaultIndex = defaultIndex, source = c.getString("optionsSource"),
                    manualName = names?.optString(i.toString())?.takeIf { it.isNotEmpty() },
                    usbPairOverride = if (c.has("usbPair")) c.getInt("usbPair") else null,
                )
            }
            var n = 0
            val controls = raw.map { if (it.isChannelSend) it.copy(channelNumber = ++n) else it }
            val fixed = d.optJSONArray("fixedSends")
            DjmModelProfile(
                model = d.getString("model"), vendorId = d.getInt("vendorID"), productId = d.getInt("productID"),
                controls = controls, usbIdSource = d.getString("usbIdSource"), controlsSource = d.getString("controlsSource"),
                evidence = d.optString("evidence", "verified"),
                evidenceNote = d.optString("why").takeIf { it.isNotEmpty() },
                manualSource = d.optString("manualSource").takeIf { it.isNotEmpty() },
                usbPorts = d.optString("usbPorts").takeIf { it.isNotEmpty() },
                fixedSends = (0 until (fixed?.length() ?: 0)).map { fixed!!.getString(it) },
            )
        }
    }

    fun profile(vendorId: Int, productId: Int) = profiles.firstOrNull { it.vendorId == vendorId && it.productId == productId }
    fun profile(model: String) = profiles.firstOrNull { it.model.equals(model, ignoreCase = true) }
    fun missingEvidence(name: String) = missingEvidence.firstOrNull { it.model.equals(name, ignoreCase = true) }

    /** Full profile, known-but-unsupported name, or not a Pioneer device. Same rules as the iPad app. */
    fun identify(vendorId: Int, productId: Int, productString: String?): Identification {
        profile(vendorId, productId)?.let { return Identification.Supported(it) }
        // Fall back to the USB product name, e.g. "DJM-S7", if a unit reports an unexpected ID.
        if (productString != null) {
            profiles.filter { productString.contains(it.model, ignoreCase = true) }
                .maxByOrNull { it.model.length }
                ?.let { return Identification.Supported(it) }
        }
        KNOWN_MODELS.firstOrNull { it.second == vendorId && it.third == productId }?.let {
            return Identification.KnownUnsupported(it.first)
        }
        if (productString != null) {
            missingEvidence.firstOrNull { productString.contains(it.model, ignoreCase = true) }?.let {
                return Identification.KnownUnsupported(it.model)
            }
        }
        if (vendorId in VENDOR_IDS) {
            val name = productString?.replace("PIONEER DJ ", "")?.takeIf { it.isNotBlank() }
            return Identification.KnownUnsupported(name ?: "Pioneer DJ %04X".format(productId))
        }
        return Identification.NotPioneer
    }
}

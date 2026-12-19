package com.vjxess.djmrouting

import com.vjxess.djmrouting.core.*
import com.vjxess.djmrouting.usb.Ep0
import com.vjxess.djmrouting.usb.Ep0Sender
import com.vjxess.djmrouting.usb.IfaceInfo
import org.junit.Assert.*
import org.junit.Test
import java.io.File
import java.io.IOException

/** Mirrors Shared/Tests/DJMCoreTests/DJMCoreTests.swift (iPad) with the same expected values. */
class DjmCoreTest {
    private val assetFile = File("src/main/assets/djm_models.json")
    private val cat = DjmCatalog(assetFile.readText())

    @Test fun assetMatchesIpadTableExceptAndroidOnlyDjmT1() {
        // 1.2 adds the DJM-T1 (Android only, per VJ's request). Every other entry must still equal the iPad table.
        val ipad = File("../../pioneer-routing-ipad/Shared/Resources/djm_models.json")
        if (!ipad.exists()) return
        val a = org.json.JSONObject(assetFile.readText())
        val i = org.json.JSONObject(ipad.readText())
        val ad = a.getJSONArray("devices"); val id = i.getJSONArray("devices")
        val aOthers = (0 until ad.length()).map { ad.getJSONObject(it) }.filter { it.getString("model") != "DJM-T1" }
        assertEquals(id.length(), aOthers.size)
        for (k in 0 until id.length()) assertEquals(id.getJSONObject(k).toString(), aOthers[k].toString())
        for (k in a.keys()) if (k != "devices") assertEquals(k, i.get(k).toString(), a.get(k).toString())
    }

    @Test fun allTwelveModelsLoad() {
        assertEquals(setOf("DJM-250MK2", "DJM-450", "DJM-750", "DJM-750MK2", "DJM-850", "DJM-900NXS2", "DJM-A9", "DJM-V10", "DJM-S11", "DJM-S7", "DJM-S9", "DJM-T1"),
            cat.profiles.map { it.model }.toSet())
        assertEquals(setOf("DJM-S7", "DJM-S9"), cat.profiles.filter { !it.isVerified }.map { it.model }.toSet())
    }

    @Test fun everyOptionHasAHumanLabel() {
        for (p in cat.profiles) for (c in p.controls) for (o in c.options)
            assertFalse("${p.model} ${c.alsaName} ${o.code}", o.label.startsWith("0x"))
    }

    @Test fun djmT1VerifiedFromFirmware() {
        val t1 = (cat.identify(0x08E4, 0x015E, null) as Identification.Supported).profile
        assertEquals("DJM-T1", t1.model)
        assertEquals("08E4:015E", t1.usbIdString)
        assertEquals("verified", t1.evidence)
        assertTrue(t1.isVerified)
        assertEquals("DJM-T1", (cat.identify(0x08E4, 0x015E, "PIONEER DJM-T1") as Identification.Supported).profile.model)
        // Sends (wIndex 0x8002)
        assertEquals(listOf("CH1 (USB 1/2)", "CH2 (USB 3/4)", "MIX (USB 5/6)"), t1.outputControls.map { it.utilityLabel })
        assertEquals(listOf("CH1", "CH2", "MIX"), t1.outputControls.map { it.stripTitle })
        assertEquals(listOf("USB 1/2", "USB 3/4", "USB 5/6"), t1.outputControls.map { it.usbPairLabel })
        val (u12, u34, u56) = t1.outputControls
        assertEquals(listOf(0x1100, 0x1103), u12.options.map { it.code })
        assertEquals(listOf("Control Tone CD/LINE", "Control Tone PHONO"), u12.options.map { it.label })
        assertEquals(listOf(0x2200, 0x2203), u34.options.map { it.code })
        assertEquals(listOf("Control Tone CD/LINE", "Control Tone PHONO"), u34.options.map { it.label })
        assertEquals(listOf(0x1306, 0x2306, 0x0307, 0x0308, 0x0309, 0x030A), u56.options.map { it.code })
        assertEquals(listOf("CH1 Post-Fader", "CH2 Post-Fader", "Cross Fader A", "Cross Fader B", "MIC/AUX", "REC OUT"), u56.options.map { it.label })
        // Boot defaults (0x..00): CD/LINE on USB 1/2 and 3/4 (labels corrected in 1.3 per VJ hardware test), REC OUT on USB 5/6, -19 dB level
        assertEquals(mapOf(0 to 0x0000, 1 to 0x1100, 2 to 0x2200, 3 to 0x030A), t1.defaults)
        assertEquals(listOf(0x40, 0x03, 0x03, 0x11, 0x02, 0x80, 0x00, 0x00), u12.request(u12.options[1]).setupPacket)
        // USB output level (wIndex 0x8003)
        val lvl = t1.levelControl!!
        assertEquals(0x8003, lvl.wIndex)
        assertEquals(listOf(0x0000, 0x0100, 0x0200, 0x0300), lvl.options.map { it.code })
        assertEquals(listOf("-19dB", "-15dB", "-10dB", "-5dB"), lvl.options.map { it.label })
        // No USB return (wIndex 0x8016): physical top-panel switches
        assertTrue(t1.returnControls.isEmpty())
        // Verified: sends without "Allow unverified tables"
        val demo = DemoTransport(cat)
        val s = RoutingSession(DetectedMixer("t", t1.vendorId, t1.productId, "DJM-T1"), t1, demo, InMemoryRoutingMemory())
        val req = s.select(u12.options[1], u12)
        assertEquals(0x1103, req.wValue); assertEquals(0x8002, req.wIndex)
    }

    @Test fun setupPacketMatchesKernelExample() {
        // Kernel comment: "Setting Ch2 to capture phono would be 0x0203." Same bytes as the Swift test.
        val p = cat.profile("DJM-900NXS2")!!
        val ch2 = p.outputControls[1]
        val phono = ch2.options.first { it.label == "Control Tone PHONO" }
        assertEquals(0x0203, phono.code)
        assertEquals(listOf(0x40, 0x03, 0x03, 0x02, 0x02, 0x80, 0x00, 0x00), ch2.request(phono).setupPacket)
    }

    @Test fun identify() {
        assertEquals("DJM-V10", (cat.identify(0x2B73, 0x0034, null) as Identification.Supported).profile.model)
        assertEquals(Identification.KnownUnsupported("DJM-S3"), cat.identify(0x2B73, 0x001F, null))
        assertEquals(Identification.KnownUnsupported("DJM-S5"), cat.identify(0x2B73, 0x0099, "DJM-S5"))
        assertNotNull(cat.missingEvidence("DJM-S5"))
        assertEquals(Identification.KnownUnsupported("Pioneer DJ 0123"), cat.identify(0x2B73, 0x0123, null))
        assertEquals(Identification.NotPioneer, cat.identify(0x05AC, 0x1234, null))
    }

    @Test fun defaultsAndUtilityLabels() {
        val p = cat.profile("DJM-750MK2")!!
        assertEquals(listOf("CH1 (USB 1/2)", "CH2 (USB 3/4)", "CH3 (USB 5/6)", "CH4 (USB 7/8)", "MIX (USB 9/10)"), p.outputControls.map { it.utilityLabel })
        assertEquals("Control Tone PHONO", p.outputControls[0].defaultOption.label)
        assertEquals(3, p.returnControls.size)
        val a9 = cat.profile("DJM-A9")!!
        assertEquals(listOf("USB 1/2", "CH1 (USB 3/4)", "CH2 (USB 5/6)", "CH3 (USB 7/8)", "CH4 (USB 9/10)"), a9.outputControls.map { it.utilityLabel })
        assertEquals(listOf("Control Tone LINE", "Control Tone DIGITAL", "Control Tone PHONO", "Pre CH Fader", "Post Fader",
            "Cross Fader A", "Cross Fader B", "Mic", "MIX (REC OUT with MIC)", "MIX (REC OUT without MIC)"), a9.outputControls[1].options.map { it.label })
        assertEquals(listOf("USB 11/12: FX SEND (for rekordbox)"), a9.fixedSends)
        val s11 = cat.profile("DJM-S11")!!
        assertEquals(listOf("CH1 (USB 1/2)", "CH2 (USB 3/4)", "CH3 (USB 5/6)"), s11.outputControls.map { it.utilityLabel })
        assertEquals(s11.outputControls[0].options.map { it.code }, cat.profile("DJM-S7")!!.outputControls[0].options.map { it.code })
        assertEquals("CH6 (USB 11/12)", cat.profile("DJM-V10")!!.outputControls.last().utilityLabel)
        assertEquals("0dB", a9.levelControl!!.options.last().label)
    }

    @Test fun sessionWritesAndRemembersAndGatesUnverified() {
        val demo = DemoTransport(cat)
        val mem = InMemoryRoutingMemory()
        val v10 = cat.profile("DJM-V10")!!
        val m = DetectedMixer("x", v10.vendorId, v10.productId, "DJM-V10")
        val s = RoutingSession(m, v10, demo, mem)
        val s7p = cat.profile("DJM-S7")!!
        val s7 = RoutingSession(DetectedMixer("y", s7p.vendorId, s7p.productId, "DJM-S7"), s7p, demo, mem)
        try { s7.select(s7p.outputControls[0].options[1], s7p.outputControls[0]); fail("must refuse unverified") } catch (_: RejectedException) {}
        s7.allowUnverified = true
        s7.select(s7p.outputControls[0].options[1], s7p.outputControls[0])
        val c = v10.outputControls[0]
        val req = s.select(c.options.first { it.label == "FX SEND" }, c)
        assertEquals(0x0110, req.wValue); assertEquals(0x8002, req.wIndex)
        assertEquals(0x0110, RoutingSession(m, v10, demo, mem).selectedCode(c))
        assertEquals(2, demo.log.size)
    }

    // ---- Android USB path: exact controlTransfer arguments, and no claimInterface on success ----
    private class FakeEp0(val results: MutableList<Int>) : Ep0 {
        val calls = mutableListOf<List<Any?>>(); val claims = mutableListOf<Pair<Int, Boolean>>(); val releases = mutableListOf<Int>()
        override fun controlTransfer(requestType: Int, request: Int, value: Int, index: Int, buffer: ByteArray?, length: Int, timeoutMs: Int): Int {
            calls += listOf(requestType, request, value, index, buffer, length, timeoutMs); return results.removeAt(0)
        }
        override fun claimInterface(position: Int, force: Boolean): Boolean { claims += position to force; return true }
        override fun releaseInterface(position: Int): Boolean { releases += position; return true }
    }

    // S11 layout from Linux quirks: 0 vendor control, 1/2 audio streaming (iso), 3 audio control, 4 MIDI, 5 HID
    private val s11Ifaces = listOf(
        IfaceInfo(0, 0, 0xFF, 0, 0, false), IfaceInfo(1, 1, 0xFF, 0, 1, true), IfaceInfo(2, 2, 0xFF, 0, 2, true),
        IfaceInfo(3, 3, 1, 1, 0, false), IfaceInfo(4, 4, 1, 3, 2, false), IfaceInfo(5, 5, 3, 0, 1, false),
    )

    @Test fun usbSendsExactRequestWithoutClaiming() {
        val ep0 = FakeEp0(mutableListOf(0))
        val s11 = cat.profile("DJM-S11")!!
        val ch1 = s11.outputControls[0]
        Ep0Sender(ep0, s11Ifaces, allowClaimFallback = true).send(ch1.request(ch1.options.first { it.label == "Control Tone PHONO" }))
        assertEquals(listOf(listOf<Any?>(0x40, 0x03, 0x0103, 0x8002, null, 0, 1000)), ep0.calls)
        assertTrue("no claimInterface on the normal path", ep0.claims.isEmpty())
    }

    @Test fun usbFailureWithoutFallbackClaimsNothing() {
        val ep0 = FakeEp0(mutableListOf(-1))
        try { Ep0Sender(ep0, s11Ifaces, allowClaimFallback = false).send(DjmRequest(0x0103, 0x8002)); fail() } catch (_: IOException) {}
        assertTrue(ep0.claims.isEmpty())
    }

    @Test fun usbFallbackClaimsHidOnlyThenReleases() {
        val ep0 = FakeEp0(mutableListOf(-1, 0))
        val sender = Ep0Sender(ep0, s11Ifaces, allowClaimFallback = true)
        sender.send(DjmRequest(0x0103, 0x8002))
        assertEquals(listOf(5 to true), ep0.claims)   // HID, never an audio/isochronous interface
        assertEquals(listOf(5), ep0.releases)
        // A9-like device: everything vendor-specific with iso endpoints except interface 0 with none
        val a9 = listOf(IfaceInfo(0, 0, 0xFF, 0, 0, false), IfaceInfo(1, 0, 0xFF, 0, 2, true))
        assertEquals(0, Ep0Sender(ep0, a9, true).fallbackInterface()!!.position)
        assertNull(Ep0Sender(ep0, listOf(IfaceInfo(0, 0, 0xFF, 0, 2, true)), true).fallbackInterface())
    }

    @Test fun refusesAnythingButDjmRequests() {
        val ep0 = FakeEp0(mutableListOf(0))
        try { Ep0Sender(ep0, s11Ifaces, false).send(DjmRequest(0x0103, 0x0001)); fail() } catch (_: IllegalArgumentException) {}
        assertTrue(ep0.calls.isEmpty())
    }
}

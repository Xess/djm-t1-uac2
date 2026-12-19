package com.vjxess.djmrouting

import androidx.compose.ui.test.junit4.createComposeRule
import androidx.compose.ui.test.onRoot
import com.github.takahirom.roborazzi.captureRoboImage
import com.vjxess.djmrouting.core.DemoTransport
import com.vjxess.djmrouting.core.DjmCatalog
import com.vjxess.djmrouting.core.Identification
import com.vjxess.djmrouting.ui.*
import org.junit.Rule
import org.junit.Test
import org.junit.runner.RunWith
import org.robolectric.RobolectricTestRunner
import org.robolectric.annotation.Config
import org.robolectric.annotation.GraphicsMode
import java.io.File

/** Renders Demo-mode screens to PNG with Robolectric native graphics (no emulator needed). */
@RunWith(RobolectricTestRunner::class)
@GraphicsMode(GraphicsMode.Mode.NATIVE)
@Config(sdk = [34])
class ScreenshotTest {
    @get:Rule val compose = createComposeRule()
    private val cat = DjmCatalog(File("src/main/assets/djm_models.json").readText())
    private val demo = DemoTransport(cat)
    private val out = System.getProperty("screens.dir") ?: "../screens"

    private fun state(model: String, extra: (UiState) -> UiState = { it }): UiState {
        val m = demo.mixers.first { it.productName == model }
        val p = (cat.identify(m.vendorId, m.productId, m.productName) as? Identification.Supported)?.profile
        return extra(UiState(mode = Mode.DEMO, mixers = demo.mixers, selectedId = m.id, conn = Conn.DEMO,
            selection = p?.defaults ?: emptyMap()))
    }

    private fun shot(name: String, s: UiState, tab: UtilityTab = UtilityTab.OUTPUT) {
        compose.setContent { MixerUtilityScreen(s, cat, object : UiActions {}, tab) }
        compose.onRoot().captureRoboImage("$out/$name.png")
    }

    private fun withPhono(s: UiState, model: String, sent: String): UiState {
        val p = cat.profile(model)!!
        val ch = p.outputControls.first { it.isChannelSend }
        val o = ch.options.first { it.label.endsWith("LINE") }
        return s.copy(selection = s.selection + (ch.index to o.code), lastCommand = "${ch.utilityLabel} → ${o.label}  [${ch.request(o)}]$sent")
    }

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun a9Portrait() = shot("01-A9-output-portrait", withPhono(state("DJM-A9"), "DJM-A9", ""))

    @Test @Config(qualifiers = "w760dp-h360dp-land-xhdpi")
    fun a9Landscape() = shot("02-A9-output-landscape", withPhono(state("DJM-A9"), "DJM-A9", ""))

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun s11Portrait() = shot("03-S11-output-portrait", state("DJM-S11"))

    @Test @Config(qualifiers = "w760dp-h360dp-land-xhdpi")
    fun s11Landscape() = shot("04-S11-output-landscape", state("DJM-S11"))

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun s11Input() = shot("05-S11-input-portrait", state("DJM-S11"), UtilityTab.INPUT)

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun s7Unverified() = shot("06-S7-unverified-portrait", state("DJM-S7"))

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun s5Unsupported() = shot("07-S5-unsupported-portrait", state("DJM-S5"))

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun a9About() = shot("08-A9-about-portrait", state("DJM-A9"), UtilityTab.ABOUT)

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun noMixer() = shot("09-no-mixer-portrait", UiState(mode = Mode.USB, conn = Conn.NO_MIXER))

    @Test @Config(qualifiers = "w360dp-h760dp-port-xhdpi")
    fun settings() = shot("10-settings-portrait", state("DJM-S11") { it.copy(showSettings = true, micPermissionGranted = false) })
}

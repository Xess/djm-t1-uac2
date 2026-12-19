package com.vjxess.djmrouting.ui

import android.os.Build
import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.ArrowDropDown
import androidx.compose.material.icons.filled.Check
import androidx.compose.material.icons.filled.Lock
import androidx.compose.material.icons.filled.Settings
import androidx.compose.material.icons.filled.Warning
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.Dp
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.vjxess.djmrouting.core.*

/** Colours of a dark "Setting Utility" window. No logos. */
object UtilityStyle {
    val window = Color(0xFF1C1D20)
    val header = Color(0xFF141518)
    val box = Color(0xFF2C2E33)
    val panel = Color(0xFF232428)
    val stroke = Color(0xFF3A3D42)
    val accent = Color(0xFF0A84FF)
    val dim = Color(0xFF8E9096)
    val text = Color(0xFFECECEE)
    val ok = Color(0xFF30D158)
    val warn = Color(0xFFFF9F0A)
    val bad = Color(0xFFFF453A)
}

private val darkScheme = darkColorScheme(
    primary = UtilityStyle.accent, background = UtilityStyle.window, surface = UtilityStyle.panel,
    onSurface = UtilityStyle.text, onBackground = UtilityStyle.text,
)

@Composable
fun MixerUtilityScreen(state: UiState, catalog: DjmCatalog, actions: UiActions, initialTab: UtilityTab = UtilityTab.OUTPUT) {
    var tab by remember { mutableStateOf(initialTab) }
    val mixer = state.selected
    val ident = mixer?.let { catalog.identify(it.vendorId, it.productId, it.productName) }
    MaterialTheme(colorScheme = darkScheme) {
        Surface(color = UtilityStyle.window, contentColor = UtilityStyle.text, modifier = Modifier.fillMaxSize()) {
            BoxWithConstraints(Modifier.fillMaxSize().safeDrawingPadding()) {
                val narrow = maxWidth < 600.dp
                val short = maxHeight < 480.dp   // phone in landscape: save vertical space
                Column(Modifier.fillMaxSize()) {
                    Header(state, ident, actions, narrow, short)
                    TabsRow(tab, narrow, short) { tab = it }
                    state.message?.let { MessageBar(it, actions) }
                    Box(Modifier.weight(1f).fillMaxWidth()) {
                        val profile = (ident as? Identification.Supported)?.profile
                        when {
                            mixer == null -> NoMixerView(state, actions)
                            state.conn == Conn.NEEDS_PERMISSION -> PermissionView(mixer, ident, actions)
                            profile == null -> UnsupportedView(mixer, ident, catalog)
                            else -> Column(Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(12.dp)) {
                                if (!profile.isVerified) UnverifiedBanner(profile, state, actions)
                                when (tab) {
                                    UtilityTab.OUTPUT -> OutputTab(profile, state, actions, this@BoxWithConstraints.maxWidth)
                                    UtilityTab.INPUT -> InputTab(profile, state, actions)
                                    UtilityTab.ABOUT -> AboutTab(profile, mixer, state, catalog)
                                }
                            }
                        }
                    }
                    if ((ident as? Identification.Supported) != null && state.conn != Conn.NEEDS_PERMISSION) BottomBar(state, actions, narrow, short)
                }
            }
            if (state.showSettings) SettingsDialog(state, actions)
        }
    }
}

@Composable
private fun Header(state: UiState, ident: Identification?, actions: UiActions, narrow: Boolean, short: Boolean) {
    val title = when (ident) {
        is Identification.Supported -> ident.profile.model
        is Identification.KnownUnsupported -> ident.name
        else -> if (state.selected != null) "USB ${state.selected!!.usbIdString}" else "No mixer"
    }
    Column(Modifier.fillMaxWidth().background(UtilityStyle.header).padding(horizontal = 12.dp, vertical = if (short) 2.dp else 8.dp)) {
        Row(verticalAlignment = Alignment.CenterVertically) {
            Column(Modifier.weight(1f)) {
                Text(title, fontSize = if (short) 20.sp else if (narrow) 24.sp else 30.sp, fontWeight = FontWeight.Bold, maxLines = 1, overflow = TextOverflow.Ellipsis)
                if (!short) Text("Setting Utility", fontSize = 11.sp, color = UtilityStyle.dim)
            }
            if (!narrow) { MixerPicker(state, actions, Modifier.widthIn(max = 260.dp)); Spacer(Modifier.width(12.dp)) }
            if (!narrow) { StatusPill(state); Spacer(Modifier.width(8.dp)) }
            IconButton(onClick = { actions.showSettings(true) }) {
                Icon(Icons.Filled.Settings, contentDescription = "Settings", tint = UtilityStyle.text)
            }
        }
        if (narrow) {
            Row(verticalAlignment = Alignment.CenterVertically, modifier = Modifier.padding(top = 4.dp)) {
                StatusPill(state)
                Spacer(Modifier.width(8.dp))
                MixerPicker(state, actions, Modifier.weight(1f))
            }
        }
    }
}

@Composable
private fun StatusPill(state: UiState) {
    val (color, text) = when (state.conn) {
        Conn.DEMO -> UtilityStyle.ok to "Demo (no hardware)"
        Conn.CONNECTED -> UtilityStyle.ok to "Connected via USB"
        Conn.NEEDS_PERMISSION -> UtilityStyle.warn to "USB permission needed"
        Conn.NO_MIXER -> UtilityStyle.dim to "No mixer on USB"
        Conn.NO_USB_HOST -> UtilityStyle.bad to "No USB host (OTG)"
    }
    Row(verticalAlignment = Alignment.CenterVertically) {
        Box(Modifier.size(9.dp).background(color, CircleShape))
        Spacer(Modifier.width(6.dp))
        Text(text, fontSize = 12.sp, maxLines = 1)
    }
}

@Composable
private fun MixerPicker(state: UiState, actions: UiActions, modifier: Modifier = Modifier) {
    if (state.mixers.size < 2) return
    var open by remember { mutableStateOf(false) }
    Box(modifier) {
        BoxButton(text = "${state.mixers.size} mixers: ${state.selected?.productName ?: state.selected?.usbIdString ?: "-"}") { open = true }
        DropdownMenu(expanded = open, onDismissRequest = { open = false }) {
            state.mixers.forEach { m ->
                DropdownMenuItem(
                    text = { Text("${m.productName ?: "USB device"}  ·  ${m.usbIdString}") },
                    leadingIcon = { if (m.id == state.selectedId) Icon(Icons.Filled.Check, null) else Spacer(Modifier.size(24.dp)) },
                    onClick = { open = false; actions.selectMixer(m.id) },
                )
            }
        }
    }
}

@Composable
private fun TabsRow(tab: UtilityTab, narrow: Boolean, short: Boolean, onTab: (UtilityTab) -> Unit) {
    Row(Modifier.fillMaxWidth().background(UtilityStyle.header).padding(horizontal = 12.dp)) {
        UtilityTab.entries.forEach { t ->
            val sel = t == tab
            Box(
                Modifier.then(if (narrow) Modifier.weight(1f) else Modifier.width(140.dp))
                    .background(if (sel) UtilityStyle.window else UtilityStyle.panel, RoundedCornerShape(topStart = 6.dp, topEnd = 6.dp))
                    .clickable { onTab(t) }.padding(vertical = if (short) 7.dp else 11.dp),
                contentAlignment = Alignment.Center,
            ) {
                Text(t.title, fontSize = 12.sp, fontWeight = FontWeight.Bold, color = if (sel) UtilityStyle.text else UtilityStyle.dim, maxLines = 1)
            }
            Spacer(Modifier.width(2.dp))
        }
    }
}

@Composable
private fun MessageBar(msg: String, actions: UiActions) {
    Row(
        Modifier.fillMaxWidth().background(Color(0xFF3A1F1F)).clickable { actions.dismissMessage() }.padding(10.dp),
        verticalAlignment = Alignment.CenterVertically,
    ) {
        Icon(Icons.Filled.Warning, null, tint = UtilityStyle.bad, modifier = Modifier.size(18.dp))
        Spacer(Modifier.width(8.dp))
        Text(msg, fontSize = 12.sp, modifier = Modifier.weight(1f))
        Text("✕", color = UtilityStyle.dim)
    }
}

@Composable
private fun SectionTitle(title: String, subtitle: String? = null) {
    Column(Modifier.fillMaxWidth().padding(top = 6.dp, bottom = 8.dp)) {
        Text(title, fontSize = 16.sp, fontWeight = FontWeight.SemiBold)
        subtitle?.let { Text(it, fontSize = 11.sp, color = UtilityStyle.dim) }
        Spacer(Modifier.height(6.dp))
        HorizontalDivider(color = UtilityStyle.stroke)
    }
}

@OptIn(ExperimentalLayoutApi::class)
@Composable
private fun OutputTab(profile: DjmModelProfile, state: UiState, actions: UiActions, width: Dp) {
    SectionTitle("${profile.model} Audio Output", "What each USB send carries to the computer / device on the mixer's USB port")
    val gap = 8.dp
    val usable = width - 24.dp
    val cols = maxOf(1, ((usable + gap) / (176.dp + gap)).toInt())
    val boxWidth = (usable - gap * (cols - 1)) / cols
    FlowRow(horizontalArrangement = Arrangement.spacedBy(gap), verticalArrangement = Arrangement.spacedBy(gap)) {
        profile.outputControls.forEach { c -> ChannelStrip(c, state, actions, Modifier.width(boxWidth)) }
    }
    if (profile.fixedSends.isNotEmpty()) {
        Spacer(Modifier.height(10.dp))
        FlowRow(horizontalArrangement = Arrangement.spacedBy(6.dp), verticalArrangement = Arrangement.spacedBy(6.dp)) {
            profile.fixedSends.forEach { f ->
                Row(Modifier.background(UtilityStyle.panel, RoundedCornerShape(5.dp)).padding(horizontal = 8.dp, vertical = 5.dp),
                    verticalAlignment = Alignment.CenterVertically) {
                    Icon(Icons.Filled.Lock, null, tint = UtilityStyle.dim, modifier = Modifier.size(12.dp))
                    Spacer(Modifier.width(4.dp))
                    Text(f, fontSize = 11.sp, color = UtilityStyle.dim)
                }
            }
        }
    }
    profile.levelControl?.let { lvl ->
        Spacer(Modifier.height(14.dp))
        SectionTitle("USB Output Level")
        OptionBox(lvl, state, actions, Modifier.widthIn(max = 260.dp).fillMaxWidth())
    }
}

@Composable
private fun ChannelStrip(control: DjmControl, state: UiState, actions: UiActions, modifier: Modifier) {
    val selected = state.selection[control.index] ?: control.defaultOption.code
    Column(
        modifier.background(UtilityStyle.panel, RoundedCornerShape(8.dp)).border(1.dp, UtilityStyle.stroke, RoundedCornerShape(8.dp)).padding(10.dp),
        verticalArrangement = Arrangement.spacedBy(8.dp),
    ) {
        Row(verticalAlignment = Alignment.Bottom) {
            Text(control.stripTitle, fontSize = 18.sp, fontWeight = FontWeight.Bold, modifier = Modifier.weight(1f), maxLines = 1)
            Text(control.usbPairLabel, fontSize = 10.sp, lineHeight = 13.sp, fontFamily = FontFamily.Monospace, color = UtilityStyle.dim)
        }
        val tones = control.options.filter { it.isControlTone }
        if (tones.isNotEmpty()) {
            Row(horizontalArrangement = Arrangement.spacedBy(4.dp)) {
                tones.forEach { o ->
                    val on = o.code == selected
                    Box(
                        Modifier.weight(1f).heightIn(min = 36.dp)
                            .background(if (on) UtilityStyle.accent else UtilityStyle.box, RoundedCornerShape(5.dp))
                            .clickable(enabled = !state.sending) { actions.choose(control, o) },
                        contentAlignment = Alignment.Center,
                    ) {
                        Text(o.shortLabel, fontSize = 11.sp, fontWeight = FontWeight.Bold, maxLines = 1, textAlign = TextAlign.Center)
                    }
                }
            }
        }
        OptionBox(control, state, actions, Modifier.fillMaxWidth())
    }
}

/** The pull-down "box", like the menus in Pioneer's utility. */
@Composable
private fun OptionBox(control: DjmControl, state: UiState, actions: UiActions, modifier: Modifier = Modifier) {
    val selected = state.selection[control.index] ?: control.defaultOption.code
    val current = control.options.firstOrNull { it.code == selected } ?: control.defaultOption
    var open by remember { mutableStateOf(false) }
    Box(modifier) {
        BoxButton(current.label, Modifier.fillMaxWidth(), enabled = !state.sending) { open = true }
        DropdownMenu(expanded = open, onDismissRequest = { open = false }) {
            control.options.forEach { o ->
                DropdownMenuItem(
                    text = { Text(o.label) },
                    leadingIcon = { if (o.code == selected) Icon(Icons.Filled.Check, null) else Spacer(Modifier.size(24.dp)) },
                    onClick = { open = false; actions.choose(control, o) },
                )
            }
        }
    }
}

@Composable
private fun BoxButton(text: String, modifier: Modifier = Modifier, enabled: Boolean = true, onClick: () -> Unit) {
    Row(
        modifier.heightIn(min = 40.dp).background(UtilityStyle.box, RoundedCornerShape(5.dp))
            .border(1.dp, UtilityStyle.stroke, RoundedCornerShape(5.dp)).clickable(enabled = enabled, onClick = onClick)
            .padding(start = 10.dp, end = 4.dp),
        verticalAlignment = Alignment.CenterVertically,
    ) {
        Text(text, fontSize = 13.sp, maxLines = 1, overflow = TextOverflow.Ellipsis, modifier = Modifier.weight(1f, fill = false))
        Spacer(Modifier.weight(0.001f))
        Icon(Icons.Filled.ArrowDropDown, null, tint = UtilityStyle.dim)
    }
}

@OptIn(ExperimentalLayoutApi::class)
@Composable
private fun InputTab(profile: DjmModelProfile, state: UiState, actions: UiActions) {
    SectionTitle("Mixer Audio Input", "Which mixer channel each USB return (computer → mixer) feeds")
    if (profile.returnControls.isEmpty()) {
        Text("The ${profile.model}'s USB returns are fixed per channel and chosen with the input selector on the mixer itself, so there is nothing to route here.",
            fontSize = 13.sp, color = UtilityStyle.dim)
    } else {
        FlowRow(horizontalArrangement = Arrangement.spacedBy(8.dp), verticalArrangement = Arrangement.spacedBy(8.dp)) {
            profile.returnControls.forEach { c ->
                Column(Modifier.width(220.dp).background(UtilityStyle.panel, RoundedCornerShape(8.dp)).padding(10.dp)) {
                    Text(c.utilityLabel, fontWeight = FontWeight.Bold)
                    Spacer(Modifier.height(6.dp))
                    OptionBox(c, state, actions, Modifier.fillMaxWidth())
                }
            }
        }
    }
}

@Composable
private fun AboutTab(profile: DjmModelProfile, mixer: DetectedMixer, state: UiState, catalog: DjmCatalog) {
    SectionTitle("About this mixer")
    @Composable fun row(k: String, v: String?) {
        if (v.isNullOrBlank()) return
        Column(Modifier.fillMaxWidth().padding(vertical = 5.dp)) {
            Text(k, fontSize = 11.sp, color = UtilityStyle.dim)
            Text(v, fontSize = 13.sp)
        }
    }
    row("Model", profile.model)
    row("USB ID", "${mixer.usbIdString}${mixer.serialNumber?.let { "  ·  serial $it" } ?: ""}")
    row("Connection", if (state.mode == Mode.DEMO) "Demo (simulated, nothing is sent)" else "USB host (OTG) — EP0 control transfer, no interface claimed" +
        if (state.allowClaimFallback) " (claimInterface fallback ON)" else "")
    row("Routing table", if (profile.isVerified) "Verified — " + (profile.evidenceNote ?: "wire codes from the Linux driver") else "INFERRED, not verified — ${profile.evidenceNote ?: ""}")
    row("Request", "bmRequestType 0x40 · bRequest 0x03 · wValue = option · wIndex = 0x8002 send / 0x8003 level / 0x8016 return · wLength 0")
    row("Read-back", "None exists. The app shows what it last sent to this model (or the driver defaults). Send All re-applies it, e.g. after a power cycle.")
    row("USB ports", profile.usbPorts)
    row("Codes source", profile.controlsSource)
    row("USB ID source", profile.usbIdSource)
    row("Manual", profile.manualSource)
    row("Table data", "Linux mixer_quirks.c @ ${catalog.sourceCommit.take(12)} + cited overlays (same djm_models.json as the iPad app)")
    row("Android", "API ${Build.VERSION.SDK_INT}")
}

@Composable
private fun UnverifiedBanner(profile: DjmModelProfile, state: UiState, actions: UiActions) {
    Column(Modifier.fillMaxWidth().padding(bottom = 10.dp).background(Color(0xFF3A3315), RoundedCornerShape(8.dp))
        .border(1.dp, Color(0xFF6B5A1E), RoundedCornerShape(8.dp)).padding(10.dp)) {
        Row(verticalAlignment = Alignment.CenterVertically) {
            Icon(Icons.Filled.Warning, null, tint = Color(0xFFFFD60A), modifier = Modifier.size(16.dp))
            Spacer(Modifier.width(6.dp))
            Text("Unverified table", fontWeight = FontWeight.Bold, fontSize = 14.sp)
        }
        Text(profile.evidenceNote ?: "Codes were never captured from this model.", fontSize = 11.sp, color = UtilityStyle.dim, modifier = Modifier.padding(vertical = 4.dp))
        Row(verticalAlignment = Alignment.CenterVertically) {
            Switch(checked = state.allowUnverified, onCheckedChange = { actions.setAllowUnverified(it) })
            Spacer(Modifier.width(8.dp))
            Text("Allow sending unverified commands", fontSize = 12.sp)
        }
    }
}

@Composable
private fun BottomBar(state: UiState, actions: UiActions, narrow: Boolean, short: Boolean) {
    val text = state.lastCommand.ifEmpty { "Nothing sent yet. The mixer cannot be read back; the boxes show what was last sent (or the defaults)." }
    Column(Modifier.fillMaxWidth().background(UtilityStyle.header).padding(horizontal = 12.dp, vertical = if (short) 2.dp else 8.dp)) {
        @Composable fun buttons() {
            OutlinedButton(onClick = actions::resetToDefaults, enabled = !state.sending, border = BorderStroke(1.dp, UtilityStyle.stroke),
                contentPadding = PaddingValues(horizontal = 12.dp)) { Text("Reset to Defaults", fontSize = 12.sp, color = UtilityStyle.text) }
            Spacer(Modifier.width(8.dp))
            Button(onClick = actions::sendAll, enabled = !state.sending, contentPadding = PaddingValues(horizontal = 14.dp)) { Text("Send All", fontSize = 12.sp) }
        }
        if (narrow) {
            Text(text, fontSize = 10.sp, lineHeight = 13.sp, fontFamily = FontFamily.Monospace, color = UtilityStyle.dim, maxLines = 3, overflow = TextOverflow.Ellipsis)
            Row(Modifier.fillMaxWidth().padding(top = 6.dp), horizontalArrangement = Arrangement.End) { buttons() }
        } else {
            Row(verticalAlignment = Alignment.CenterVertically) {
                Text(text, fontSize = 10.sp, lineHeight = 13.sp, fontFamily = FontFamily.Monospace, color = UtilityStyle.dim, maxLines = 2,
                    overflow = TextOverflow.Ellipsis, modifier = Modifier.weight(1f))
                Spacer(Modifier.width(8.dp)); buttons()
            }
        }
    }
}

@Composable
private fun CenterMessage(icon: String, title: String, body: String, content: @Composable ColumnScope.() -> Unit = {}) {
    Column(Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(20.dp),
        horizontalAlignment = Alignment.CenterHorizontally, verticalArrangement = Arrangement.Center) {
        Box(Modifier.size(54.dp).border(2.dp, UtilityStyle.warn, RoundedCornerShape(10.dp)), contentAlignment = Alignment.Center) {
            Text(icon, fontSize = 26.sp, color = UtilityStyle.warn, fontWeight = FontWeight.Bold)
        }
        Spacer(Modifier.height(12.dp))
        Text(title, fontSize = 18.sp, fontWeight = FontWeight.SemiBold, textAlign = TextAlign.Center)
        Spacer(Modifier.height(8.dp))
        Text(body, fontSize = 13.sp, color = UtilityStyle.dim, textAlign = TextAlign.Center, modifier = Modifier.widthIn(max = 460.dp))
        Spacer(Modifier.height(14.dp))
        content()
    }
}

@Composable
private fun NoMixerView(state: UiState, actions: UiActions) {
    val body = if (state.conn == Conn.NO_USB_HOST)
        "This phone does not report USB host (OTG) support, so it cannot talk to a mixer. Demo mode still works."
    else "Connect the mixer's USB port to this phone with a USB OTG cable (phone end: OTG / host; mixer end: the mixer's normal USB-B or USB-C port). Switch the mixer on. The app opens by itself when a Pioneer DJ / AlphaTheta mixer is plugged in."
    CenterMessage("⇄", "No mixer connected", body) {
        Column(horizontalAlignment = Alignment.CenterHorizontally) {
            Row {
                OutlinedButton(onClick = actions::refresh) { Text("Scan again") }
                Spacer(Modifier.width(8.dp))
                Button(onClick = { actions.setMode(Mode.DEMO) }) { Text("Try Demo mode") }
            }
            Spacer(Modifier.height(14.dp))
            UsbDeviceList(state)
        }
    }
}

@Composable
private fun UsbDeviceList(state: UiState) {
    Column(
        Modifier.widthIn(max = 560.dp).fillMaxWidth().background(UtilityStyle.panel, RoundedCornerShape(8.dp))
            .border(1.dp, UtilityStyle.stroke, RoundedCornerShape(8.dp)).padding(10.dp)
    ) {
        Text("USB devices this phone sees right now: ${state.usbDevicesSeen.size}", fontWeight = FontWeight.SemiBold, fontSize = 13.sp)
        Text("USB host (OTG) support reported: ${if (state.usbHostReported) "yes" else "no"}", fontSize = 11.sp, color = UtilityStyle.dim)
        if (state.usbDevicesSeen.isEmpty()) {
            Text("None. Android itself has not detected any USB device, so the phone is not acting as the USB host for the mixer. Check that the cable or adapter is an OTG one and that the mixer is switched on.",
                fontSize = 12.sp, color = UtilityStyle.dim, modifier = Modifier.padding(top = 4.dp))
        } else {
            state.usbDevicesSeen.forEach {
                Text("• $it", fontSize = 12.sp, fontFamily = FontFamily.Monospace, modifier = Modifier.padding(top = 4.dp))
            }
        }
    }
}

@Composable
private fun PermissionView(mixer: DetectedMixer, ident: Identification?, actions: UiActions) {
    val name = when (ident) { is Identification.Supported -> ident.profile.model; is Identification.KnownUnsupported -> ident.name; else -> "USB device" }
    CenterMessage("!", "Allow USB access to $name",
        "Android asks once per mixer. Tick \"Always open DJM Routing when this device is connected\" if it is offered, so it won't ask again. Nothing is sent until you choose a setting.") {
        Button(onClick = actions::requestUsbPermission) { Text("Allow USB access") }
    }
}

@Composable
private fun UnsupportedView(mixer: DetectedMixer, ident: Identification?, catalog: DjmCatalog) {
    val name = (ident as? Identification.KnownUnsupported)?.name ?: mixer.productName ?: "USB device"
    val known = catalog.missingEvidence(name)
    CenterMessage("?", "Routing not supported yet",
        "Detected $name — USB ${mixer.usbIdString}\n\n" + (known?.let { it.what + "\n\n" } ?: "") +
            "No verified routing codes exist for this model, so the app sends nothing. A USB capture of Pioneer's Setting Utility changing each option (USBPcap + Wireshark on Windows, see README) would let us add it.")
}

@Composable
private fun SettingsDialog(state: UiState, actions: UiActions) {
    AlertDialog(
        onDismissRequest = { actions.showSettings(false) },
        confirmButton = { TextButton(onClick = { actions.showSettings(false) }) { Text("Done") } },
        title = { Text("Settings") },
        text = {
            Column(Modifier.verticalScroll(rememberScrollState())) {
                Text("Connection", fontWeight = FontWeight.SemiBold)
                Mode.entries.forEach { m ->
                    Row(Modifier.fillMaxWidth().clickable { actions.setMode(m) }, verticalAlignment = Alignment.CenterVertically) {
                        RadioButton(selected = state.mode == m, onClick = { actions.setMode(m) })
                        Text(if (m == Mode.USB) "USB (OTG cable to the mixer)" else "Demo (simulated A9 / S11 / S7 / S5)")
                    }
                }
                Spacer(Modifier.height(10.dp))
                SettingSwitch("Allow unverified tables", "S7 / S9 codes are copied from the S11 manual match, never captured. Off = they never send.",
                    state.allowUnverified, actions::setAllowUnverified)
                SettingSwitch("claimInterface fallback", "Only if a setting fails: claim one non-audio interface (HID / control) with force, retry, release. This can briefly interrupt USB audio. Off by default.",
                    state.allowClaimFallback, actions::setAllowClaimFallback)
                if (state.mode == Mode.USB) {
                    Spacer(Modifier.height(10.dp))
                    UsbDeviceList(state)
                }
                if (Build.VERSION.SDK_INT >= 23 && !state.micPermissionGranted) {
                    Spacer(Modifier.height(8.dp))
                    Text("\"Always open\" checkbox", fontWeight = FontWeight.SemiBold)
                    Text("For mixers with a USB audio input (e.g. S11), Android only offers the \"always open this app\" checkbox if the app has the microphone permission. The app never records.",
                        fontSize = 12.sp, color = UtilityStyle.dim)
                    TextButton(onClick = actions::requestMicPermission) { Text("Grant microphone permission") }
                }
            }
        },
        containerColor = UtilityStyle.panel,
    )
}

@Composable
private fun SettingSwitch(title: String, body: String, on: Boolean, set: (Boolean) -> Unit) {
    Row(Modifier.fillMaxWidth().padding(vertical = 6.dp), verticalAlignment = Alignment.CenterVertically) {
        Column(Modifier.weight(1f)) {
            Text(title, fontWeight = FontWeight.SemiBold)
            Text(body, fontSize = 12.sp, color = UtilityStyle.dim)
        }
        Spacer(Modifier.width(8.dp))
        Switch(checked = on, onCheckedChange = set)
    }
}

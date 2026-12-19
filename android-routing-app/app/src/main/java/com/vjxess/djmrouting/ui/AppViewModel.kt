package com.vjxess.djmrouting.ui

import android.app.Application
import android.content.Context
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.setValue
import androidx.lifecycle.AndroidViewModel
import androidx.lifecycle.viewModelScope
import com.vjxess.djmrouting.core.DemoTransport
import com.vjxess.djmrouting.core.DjmCatalog
import com.vjxess.djmrouting.core.DjmControl
import com.vjxess.djmrouting.core.DjmOption
import com.vjxess.djmrouting.core.DjmRequest
import com.vjxess.djmrouting.core.Identification
import com.vjxess.djmrouting.core.RoutingMemory
import com.vjxess.djmrouting.core.RoutingSession
import com.vjxess.djmrouting.usb.UsbMixers
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.launch
import kotlinx.coroutines.withContext

/** Last-sent selection per model (VID:PID), in SharedPreferences. */
class PrefsRoutingMemory(context: Context) : RoutingMemory {
    private val p = context.getSharedPreferences("routing", Context.MODE_PRIVATE)
    override fun load(key: String): Map<Int, Int> =
        p.getString(key, null)?.split(',')?.mapNotNull { kv ->
            val (k, v) = kv.split('=').takeIf { it.size == 2 } ?: return@mapNotNull null
            k.toIntOrNull()?.let { ki -> v.toIntOrNull()?.let { ki to it } }
        }?.toMap() ?: emptyMap()
    override fun save(key: String, selection: Map<Int, Int>) {
        p.edit().putString(key, selection.entries.joinToString(",") { "${it.key}=${it.value}" }).apply()
    }
}

class AppViewModel(app: Application) : AndroidViewModel(app), UiActions {
    val catalog = DjmCatalog(app.assets.open("djm_models.json").bufferedReader().use { it.readText() })
    private val prefs = app.getSharedPreferences("settings", Context.MODE_PRIVATE)
    private val memory = PrefsRoutingMemory(app)
    private val demo = DemoTransport(catalog)
    val usb = UsbMixers(app)
    private val sessions = mutableMapOf<String, RoutingSession>()
    var micRequester: (() -> Unit)? = null

    var state by mutableStateOf(
        UiState(
            mode = if (prefs.getString("mode", "usb") == "demo") Mode.DEMO else Mode.USB,
            allowUnverified = prefs.getBoolean("allowUnverified", false),
            allowClaimFallback = prefs.getBoolean("allowClaimFallback", false),
        )
    )
        private set

    init { usb.allowClaimFallback = state.allowClaimFallback; refresh() }

    private fun session(): RoutingSession? {
        val m = state.selected ?: return null
        val id = catalog.identify(m.vendorId, m.productId, m.productName) as? Identification.Supported ?: return null
        val transport = if (state.mode == Mode.DEMO) demo else usb
        return sessions.getOrPut("${state.mode}-${m.id}") { RoutingSession(m, id.profile, transport, memory) }
            .also { it.allowUnverified = state.allowUnverified }
    }

    override fun refresh() {
        state = state.copy(
            usbDevicesSeen = if (state.mode == Mode.USB) usb.allDevices().map { usb.describe(it) } else emptyList(),
            usbHostReported = usb.hasUsbHost,
        )
        if (state.mode == Mode.DEMO) {
            val sel = state.selectedId?.takeIf { id -> demo.mixers.any { it.id == id } } ?: demo.mixers.first().id
            state = state.copy(mixers = demo.mixers, selectedId = sel, conn = Conn.DEMO)
        } else {
            val devs = usb.pioneerDevices()
            devs.forEach { if (usb.hasPermission(it)) usb.open(it) }
            usb.closeAllExcept(devs.map { it.deviceName }.toSet())
            val mixers = devs.map { usb.toMixer(it) }
            val sel = state.selectedId?.takeIf { id -> mixers.any { it.id == id } } ?: mixers.firstOrNull()?.id
            val conn = when {
                sel == null && !usb.hasUsbHost -> Conn.NO_USB_HOST
                sel == null -> Conn.NO_MIXER
                usb.isOpen(sel) -> Conn.CONNECTED
                else -> Conn.NEEDS_PERMISSION
            }
            sessions.keys.removeAll { k -> k.startsWith("USB-") && mixers.none { "USB-${it.id}" == k } }
            state = state.copy(mixers = mixers, selectedId = sel, conn = conn)
        }
        state = state.copy(selection = session()?.snapshot() ?: emptyMap())
    }

    override fun selectMixer(id: String) {
        state = state.copy(selectedId = id, lastCommand = "")
        refresh()
    }

    private fun run(label: String, block: (RoutingSession) -> List<DjmRequest>) {
        val s = session() ?: return
        if (state.sending) return
        state = state.copy(sending = true)
        viewModelScope.launch {
            val result = withContext(Dispatchers.IO) { runCatching { block(s) } }
            val path = if (state.mode == Mode.USB) "  · ${usb.lastPath}" else ""
            state = result.fold(
                onSuccess = { reqs -> state.copy(lastCommand = "$label  [${reqs.lastOrNull() ?: ""}]$path", message = null) },
                onFailure = { e -> state.copy(message = e.message ?: e.toString()) },
            ).copy(sending = false, selection = s.snapshot())
        }
    }

    override fun choose(control: DjmControl, option: DjmOption) =
        run("${control.utilityLabel} → ${option.label}") { listOf(it.select(option, control)) }

    override fun sendAll() = run("Send All") { it.sendAll() }
    override fun resetToDefaults() = run("Reset to Defaults") { it.resetToDefaults() }

    override fun setMode(mode: Mode) {
        prefs.edit().putString("mode", if (mode == Mode.DEMO) "demo" else "usb").apply()
        state = state.copy(mode = mode, selectedId = null, lastCommand = "", message = null)
        refresh()
    }

    override fun setAllowUnverified(on: Boolean) {
        prefs.edit().putBoolean("allowUnverified", on).apply()
        state = state.copy(allowUnverified = on)
    }

    override fun setAllowClaimFallback(on: Boolean) {
        prefs.edit().putBoolean("allowClaimFallback", on).apply()
        usb.allowClaimFallback = on
        state = state.copy(allowClaimFallback = on)
    }

    override fun requestUsbPermission() {
        usb.pioneerDevices().firstOrNull { it.deviceName == state.selectedId }?.let { usb.requestPermission(it) }
    }

    override fun requestMicPermission() { micRequester?.invoke() }
    fun setMicPermission(granted: Boolean) { state = state.copy(micPermissionGranted = granted) }
    override fun showSettings(show: Boolean) { state = state.copy(showSettings = show) }
    override fun dismissMessage() { state = state.copy(message = null) }
}

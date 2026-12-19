package com.vjxess.djmrouting.ui

import com.vjxess.djmrouting.core.DetectedMixer
import com.vjxess.djmrouting.core.DjmControl
import com.vjxess.djmrouting.core.DjmOption

enum class Mode { USB, DEMO }
enum class Conn { NO_USB_HOST, NO_MIXER, NEEDS_PERMISSION, CONNECTED, DEMO }
enum class UtilityTab(val title: String) { OUTPUT("MIXER OUTPUT"), INPUT("MIXER INPUT"), ABOUT("ABOUT") }

data class UiState(
    val mode: Mode = Mode.USB,
    val mixers: List<DetectedMixer> = emptyList(),
    val selectedId: String? = null,
    val conn: Conn = Conn.NO_MIXER,
    /** control index -> wValue last sent (or default). */
    val selection: Map<Int, Int> = emptyMap(),
    val allowUnverified: Boolean = false,
    val allowClaimFallback: Boolean = false,
    val lastCommand: String = "",
    val message: String? = null,
    val sending: Boolean = false,
    val micPermissionGranted: Boolean = true,
    val showSettings: Boolean = false,
    /** Every USB device Android currently lists, as readable lines (diagnostics). */
    val usbDevicesSeen: List<String> = emptyList(),
    val usbHostReported: Boolean = true,
) {
    val selected: DetectedMixer? get() = mixers.firstOrNull { it.id == selectedId }
}

interface UiActions {
    fun selectMixer(id: String) {}
    fun choose(control: DjmControl, option: DjmOption) {}
    fun sendAll() {}
    fun resetToDefaults() {}
    fun setMode(mode: Mode) {}
    fun setAllowUnverified(on: Boolean) {}
    fun setAllowClaimFallback(on: Boolean) {}
    fun requestUsbPermission() {}
    fun requestMicPermission() {}
    fun showSettings(show: Boolean) {}
    fun dismissMessage() {}
    fun refresh() {}
}

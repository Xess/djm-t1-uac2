package com.vjxess.djmrouting

import android.Manifest
import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.content.pm.PackageManager
import android.hardware.usb.UsbManager
import android.os.Build
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.viewModels
import androidx.activity.result.contract.ActivityResultContracts
import androidx.core.content.ContextCompat
import com.vjxess.djmrouting.ui.AppViewModel
import com.vjxess.djmrouting.ui.MixerUtilityScreen
import com.vjxess.djmrouting.usb.ACTION_USB_PERMISSION

class MainActivity : ComponentActivity() {
    private val vm: AppViewModel by viewModels()

    private val micPermission = registerForActivityResult(ActivityResultContracts.RequestPermission()) { vm.setMicPermission(it) }

    private val usbReceiver = object : BroadcastReceiver() {
        override fun onReceive(context: Context, intent: Intent) { vm.refresh() }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        vm.micRequester = {
            if (Build.VERSION.SDK_INT >= 23) micPermission.launch(Manifest.permission.RECORD_AUDIO)
        }
        setContent { MixerUtilityScreen(vm.state, vm.catalog, vm) }
    }

    override fun onStart() {
        super.onStart()
        val f = IntentFilter().apply {
            addAction(UsbManager.ACTION_USB_DEVICE_ATTACHED)
            addAction(UsbManager.ACTION_USB_DEVICE_DETACHED)
            addAction(ACTION_USB_PERMISSION)
        }
        // System USB attach/detach broadcasts come from outside the app, so the receiver must be exported to get them.
        ContextCompat.registerReceiver(this, usbReceiver, f, ContextCompat.RECEIVER_EXPORTED)
        handler.removeCallbacks(poller)
        handler.postDelayed(poller, 1000)
    }

    /** Re-scan every second while visible, in case an attach broadcast is missed or the mixer enumerates late. */
    private val poller = object : Runnable {
        override fun run() {
            vm.refresh()
            handler.postDelayed(this, 1000)
        }
    }
    private val handler = android.os.Handler(android.os.Looper.getMainLooper())

    override fun onStop() {
        handler.removeCallbacks(poller)
        unregisterReceiver(usbReceiver)
        super.onStop()
    }

    override fun onResume() {
        super.onResume()
        vm.setMicPermission(ContextCompat.checkSelfPermission(this, Manifest.permission.RECORD_AUDIO) == PackageManager.PERMISSION_GRANTED)
        vm.refresh()
    }

    /** Launched again by USB_DEVICE_ATTACHED (singleTask). Permission was granted by the system dialog. */
    override fun onNewIntent(intent: Intent) {
        super.onNewIntent(intent)
        setIntent(intent)
        vm.refresh()
    }
}

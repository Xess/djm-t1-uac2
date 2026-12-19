import AppKit
import IOKit
import IOKit.usb

final class AppDelegate: NSObject, NSApplicationDelegate, NSMenuDelegate {
    private var statusItem: NSStatusItem!
    private let menu = NSMenu()
    private let settings = Settings.shared
    private let usbQueue = DispatchQueue(label: "com.xess.djm-t1-routing.usb")

    private var notifyPort: IONotificationPortRef?
    private var matchedIterator: io_iterator_t = 0
    private var terminatedIterator: io_iterator_t = 0
    private var knownDevices = Set<UInt64>()
    private var applyGeneration = 0

    private(set) var connected = false
    private var lastStatus = "Ready"

    private let timeFmt: DateFormatter = {
        let f = DateFormatter(); f.dateFormat = "HH:mm:ss"; return f
    }()

    // MARK: lifecycle

    func applicationDidFinishLaunching(_ notification: Notification) {
        statusItem = NSStatusBar.system.statusItem(withLength: NSStatusItem.squareLength)
        menu.delegate = self
        menu.autoenablesItems = false
        statusItem.menu = menu
        Log.write("=== DJM-T1 Routing launched (pid \(ProcessInfo.processInfo.processIdentifier)) ===")
        Log.write("Saved settings: \(settings.summary); Auto-Apply on Plug-In: \(settings.autoApply ? "ON" : "OFF")")
        startWatching()
        updateIcon()
        rebuildMenu()
    }

    func applicationWillTerminate(_ notification: Notification) {
        Log.write("DJM-T1 Routing quitting")
    }

    // MARK: hot-plug

    private func startWatching() {
        guard let port = IONotificationPortCreate(kIOMainPortDefault) else {
            Log.write("ERROR: IONotificationPortCreate failed"); return
        }
        notifyPort = port
        if let src = IONotificationPortGetRunLoopSource(port)?.takeUnretainedValue() {
            CFRunLoopAddSource(CFRunLoopGetMain(), src, .commonModes)
        }
        let refcon = Unmanaged.passUnretained(self).toOpaque()
        let matched: IOServiceMatchingCallback = { refcon, iterator in
            guard let refcon = refcon else { return }
            Unmanaged<AppDelegate>.fromOpaque(refcon).takeUnretainedValue().devicesMatched(iterator)
        }
        let terminated: IOServiceMatchingCallback = { refcon, iterator in
            guard let refcon = refcon else { return }
            Unmanaged<AppDelegate>.fromOpaque(refcon).takeUnretainedValue().devicesTerminated(iterator)
        }
        guard let m1 = DJMUSB.matchingDict(), let m2 = DJMUSB.matchingDict() else {
            Log.write("ERROR: IOServiceMatching failed"); return
        }
        let kr1 = IOServiceAddMatchingNotification(port, kIOMatchedNotification, m1, matched, refcon, &matchedIterator)
        let kr2 = IOServiceAddMatchingNotification(port, kIOTerminatedNotification, m2, terminated, refcon, &terminatedIterator)
        Log.write("Hot-plug notifications registered: matched \(ioReturnName(kr1)), terminated \(ioReturnName(kr2))")
        // Drain immediately: picks up a DJM-T1 that is already plugged in and arms future notifications.
        if kr1 == KERN_SUCCESS { devicesMatched(matchedIterator, atLaunch: true) }
        if kr2 == KERN_SUCCESS { _ = drain(terminatedIterator) }
        if knownDevices.isEmpty { Log.write("DJM-T1 (08E4:015E) not connected at launch") }
    }

    private func drain(_ iterator: io_iterator_t) -> [UInt64] {
        var ids: [UInt64] = []
        while case let s = IOIteratorNext(iterator), s != 0 {
            var id: UInt64 = 0
            IORegistryEntryGetRegistryEntryID(s, &id)
            ids.append(id)
            IOObjectRelease(s)
        }
        return ids
    }

    private func devicesMatched(_ iterator: io_iterator_t, atLaunch: Bool = false) {
        let ids = drain(iterator)
        var newOnes: [UInt64] = []
        for id in ids where !knownDevices.contains(id) {
            knownDevices.insert(id)
            newOnes.append(id)
        }
        guard !newOnes.isEmpty else { return }
        connected = !knownDevices.isEmpty
        for id in newOnes {
            Log.write(String(format: "DJM-T1 %@: registry id 0x%llx", atLaunch ? "present at launch" : "plugged in", id))
        }
        updateIcon()
        if settings.autoApply {
            scheduleAutoApply(reason: atLaunch ? "present at launch" : "plug-in", device: newOnes.first)
        } else {
            lastStatus = "Connected - auto-apply is off"
            Log.write("Auto-Apply on Plug-In is OFF; nothing sent")
        }
        rebuildMenu()
    }

    private func devicesTerminated(_ iterator: io_iterator_t) {
        let ids = drain(iterator)
        var removed = false
        for id in ids where knownDevices.contains(id) {
            knownDevices.remove(id)
            removed = true
            Log.write(String(format: "DJM-T1 unplugged: registry id 0x%llx", id))
        }
        guard removed else { return }
        connected = !knownDevices.isEmpty
        if !connected {
            applyGeneration += 1 // cancel any pending auto-apply / retry
            lastStatus = "DJM-T1 disconnected"
        }
        updateIcon()
        rebuildMenu()
    }

    private func scheduleAutoApply(reason: String, device: UInt64?) {
        applyGeneration += 1
        let gen = applyGeneration
        lastStatus = "DJM-T1 connected, applying saved settings..."
        Log.write("Auto-apply (\(reason)): waiting 400 ms for the mixer to settle")
        DispatchQueue.main.asyncAfter(deadline: .now() + 0.4) { [weak self] in
            guard let self = self, gen == self.applyGeneration, self.connected else { return }
            self.performApply(self.settings.allTransfers(), reason: "auto", generation: gen, allowRetry: true, device: device)
        }
    }

    // MARK: sending

    /// reason: "auto", "manual", "change"
    private func performApply(_ transfers: [ControlTransfer], reason: String, generation: Int, allowRetry: Bool, device: UInt64?) {
        usbQueue.async { [weak self] in
            let results = DJMUSB.send(transfers, registryID: nil)
            for r in results { Log.write("  send \(r.description)") }
            DispatchQueue.main.async {
                guard let self = self else { return }
                if reason == "auto" && generation != self.applyGeneration { return }
                let failed = results.filter { !$0.ok }
                if failed.isEmpty {
                    let t = self.timeFmt.string(from: Date())
                    switch reason {
                    case "auto": self.lastStatus = "Applied automatically at \(t)"
                    case "change": self.lastStatus = "Sent \(transfers.first?.label ?? "") at \(t)"
                    default: self.lastStatus = "Applied all settings at \(t)"
                    }
                    Log.write("Result: OK - \(self.lastStatus)")
                } else if allowRetry && self.connected {
                    Log.write("Result: \(failed.count) transfer(s) failed; retrying once in 500 ms")
                    self.lastStatus = "Retrying after USB error..."
                    DispatchQueue.main.asyncAfter(deadline: .now() + 0.5) { [weak self] in
                        guard let self = self, self.connected else { return }
                        if reason == "auto" && generation != self.applyGeneration { return }
                        self.performApply(transfers, reason: reason, generation: generation, allowRetry: false, device: device)
                    }
                } else {
                    let f = failed[0]
                    self.lastStatus = "Error: \(f.transfer.label): \(ioReturnName(f.result))"
                    Log.write("Result: FAILED - \(self.lastStatus)")
                }
                self.rebuildMenu()
            }
        }
    }

    // MARK: UI

    private func updateIcon() {
        guard let button = statusItem.button else { return }
        let img = NSImage(systemSymbolName: "slider.horizontal.3", accessibilityDescription: "DJM-T1 Routing")
        img?.isTemplate = true
        button.image = img
        button.appearsDisabled = !connected
        button.alphaValue = connected ? 1.0 : 0.45
        button.toolTip = connected ? "DJM-T1 Routing - Connected" : "DJM-T1 Routing - Not Connected"
    }

    private func header(_ title: String) -> NSMenuItem {
        let i = NSMenuItem(title: title, action: nil, keyEquivalent: "")
        i.isEnabled = false
        return i
    }

    private func optionItem(_ s: Setting, _ o: Option, indent: Int) -> NSMenuItem {
        let i = NSMenuItem(title: o.title, action: #selector(optionChosen(_:)), keyEquivalent: "")
        i.target = self
        i.representedObject = [s.rawValue, Int(o.code)] as [Any]
        i.state = settings.code(s) == o.code ? .on : .off
        i.indentationLevel = indent
        i.isEnabled = true
        return i
    }

    func menuNeedsUpdate(_ menu: NSMenu) { rebuildMenu() }

    private func rebuildMenu() {
        menu.removeAllItems()
        let h = NSMenuItem(title: connected ? "DJM-T1: Connected" : "DJM-T1: Not Connected", action: nil, keyEquivalent: "")
        h.isEnabled = false
        h.attributedTitle = NSAttributedString(string: h.title, attributes: [.font: NSFont.boldSystemFont(ofSize: NSFont.systemFontSize)])
        menu.addItem(h)
        let st = NSMenuItem(title: lastStatus, action: nil, keyEquivalent: "")
        st.isEnabled = false
        st.attributedTitle = NSAttributedString(string: lastStatus, attributes: [
            .font: NSFont.systemFont(ofSize: NSFont.smallSystemFontSize),
            .foregroundColor: NSColor.secondaryLabelColor])
        menu.addItem(st)
        menu.addItem(.separator())

        menu.addItem(header("CH1 (USB 1/2)"))
        for o in Catalog.ch1 { menu.addItem(optionItem(.ch1, o, indent: 1)) }
        menu.addItem(header("CH2 (USB 3/4)"))
        for o in Catalog.ch2 { menu.addItem(optionItem(.ch2, o, indent: 1)) }
        menu.addItem(.separator())

        let u = NSMenuItem(title: "USB 5/6 Source", action: nil, keyEquivalent: "")
        let um = NSMenu(); um.autoenablesItems = false
        for o in Catalog.usb56 { um.addItem(optionItem(.usb56, o, indent: 0)) }
        u.submenu = um
        menu.addItem(u)

        let l = NSMenuItem(title: "Output Level", action: nil, keyEquivalent: "")
        let lm = NSMenu(); lm.autoenablesItems = false
        for o in Catalog.level { lm.addItem(optionItem(.level, o, indent: 0)) }
        l.submenu = lm
        menu.addItem(l)
        menu.addItem(.separator())

        let a = NSMenuItem(title: "Auto-Apply on Plug-In", action: #selector(toggleAutoApply(_:)), keyEquivalent: "")
        a.target = self
        a.state = settings.autoApply ? .on : .off
        menu.addItem(a)

        let ap = NSMenuItem(title: "Apply All Now", action: #selector(applyAllNow(_:)), keyEquivalent: "")
        ap.target = self
        ap.isEnabled = connected
        menu.addItem(ap)

        let ll = NSMenuItem(title: "Launch at Login", action: #selector(toggleLaunchAtLogin(_:)), keyEquivalent: "")
        ll.target = self
        ll.state = LaunchAtLogin.isEnabled ? .on : .off
        menu.addItem(ll)
        menu.addItem(.separator())

        let q = NSMenuItem(title: "Quit DJM-T1 Routing", action: #selector(NSApplication.terminate(_:)), keyEquivalent: "q")
        menu.addItem(q)
    }

    @objc private func optionChosen(_ sender: NSMenuItem) {
        guard let arr = sender.representedObject as? [Any], arr.count == 2,
              let key = arr[0] as? String, let s = Setting(rawValue: key), let c = arr[1] as? Int,
              let code = UInt16(exactly: c) else { return }
        settings.set(s, code)
        Log.write(String(format: "Menu: %@ set to %@ (0x%04X)", s.name, s.title(for: code), code))
        connected = DJMUSB.isConnected() || !knownDevices.isEmpty
        if DJMUSB.isConnected() {
            lastStatus = "Sending \(s.name) = \(s.title(for: code))..."
            performApply([settings.transfer(s)], reason: "change", generation: applyGeneration, allowRetry: true, device: nil)
        } else {
            lastStatus = "Saved \(s.name) = \(s.title(for: code)) (sent on plug-in)"
        }
        rebuildMenu()
    }

    @objc private func toggleAutoApply(_ sender: NSMenuItem) {
        settings.autoApply.toggle()
        Log.write("Auto-Apply on Plug-In: \(settings.autoApply ? "ON" : "OFF")")
        rebuildMenu()
    }

    @objc private func applyAllNow(_ sender: NSMenuItem) {
        guard DJMUSB.isConnected() else { lastStatus = "DJM-T1 not connected"; rebuildMenu(); return }
        Log.write("Menu: Apply All Now")
        lastStatus = "Applying all settings..."
        performApply(settings.allTransfers(), reason: "manual", generation: applyGeneration, allowRetry: true, device: nil)
        rebuildMenu()
    }

    @objc private func toggleLaunchAtLogin(_ sender: NSMenuItem) {
        let enable = !LaunchAtLogin.isEnabled
        do {
            try LaunchAtLogin.setEnabled(enable)
            Log.write("Launch at Login \(enable ? "enabled" : "disabled") (\(LaunchAtLogin.plistURL.path))")
        } catch {
            lastStatus = "Launch at Login failed: \(error.localizedDescription)"
            Log.write("Launch at Login error: \(error)")
        }
        rebuildMenu()
    }
}

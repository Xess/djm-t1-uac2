import AppKit
import Foundation

let args = Array(CommandLine.arguments.dropFirst())

if args.contains("--help") || args.contains("-h") {
    print("""
    DJM-T1 Routing - menu-bar utility for Pioneer DJM-T1 USB input routing

    Usage:
      DJM-T1 Routing                 run as a menu-bar app
      DJM-T1 Routing --status        print whether a DJM-T1 (08E4:015E) is connected and the saved settings
      DJM-T1 Routing --test          detect the DJM-T1 and send the 4 saved settings, printing each IOKit result
      DJM-T1 Routing --send-defaults send the boot defaults (CH1 CD/LINE, CH2 CD/LINE, USB 5/6 Cross Fader A, -19 dB)
      DJM-T1 Routing --log           print the log file path and its last lines

    Log: ~/Library/Logs/DJM-T1-Routing.log
    """)
    exit(0)
}

if args.contains("--log") {
    print(Log.url.path)
    if let s = try? String(contentsOf: Log.url, encoding: .utf8) {
        print(s.split(separator: "\n").suffix(40).joined(separator: "\n"))
    }
    exit(0)
}

if args.contains("--status") || args.contains("--test") || args.contains("--send-defaults") {
    Log.echoToStdout = true
    let ids = DJMUSB.connectedDeviceIDs()
    let settings = Settings.shared
    Log.write("CLI \(args.joined(separator: " ")): DJM-T1 " + (ids.isEmpty ? "NOT connected" : "connected (registry id " + ids.map { String(format: "0x%llx", $0) }.joined(separator: ", ") + ")"))
    Log.write("CLI saved settings: \(settings.summary)")
    if args.contains("--status") { exit(ids.isEmpty ? 2 : 0) }
    if ids.isEmpty { exit(2) }
    let transfers: [ControlTransfer]
    if args.contains("--send-defaults") {
        transfers = Setting.allCases.map { s in
            ControlTransfer(label: "\(s.name) = \(s.title(for: s.defaultCode))", wValue: s.defaultCode, wIndex: s.wIndex)
        }
    } else {
        transfers = settings.allTransfers()
    }
    var results = DJMUSB.send(transfers)
    for r in results { Log.write("  send \(r.description)") }
    if results.contains(where: { !$0.ok }) {
        Log.write("CLI: a transfer failed; retrying once in 500 ms")
        Thread.sleep(forTimeInterval: 0.5)
        results = DJMUSB.send(transfers)
        for r in results { Log.write("  retry \(r.description)") }
    }
    let ok = results.allSatisfy { $0.ok }
    Log.write("CLI result: \(ok ? "OK" : "FAILED")")
    exit(ok ? 0 : 1)
}

// Single instance: if the menu-bar app is already running, just exit.
let me = Bundle.main.bundleIdentifier ?? "com.xess.djm-t1-routing"
let others = NSRunningApplication.runningApplications(withBundleIdentifier: me)
    .filter { $0.processIdentifier != ProcessInfo.processInfo.processIdentifier }
if !others.isEmpty {
    Log.write("Another instance is already running (pid \(others[0].processIdentifier)); exiting")
    exit(0)
}

let app = NSApplication.shared
let delegate = AppDelegate()
app.delegate = delegate
app.setActivationPolicy(.accessory)
app.run()

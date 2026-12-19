import Foundation

struct Option {
    let title: String
    let code: UInt16
}

enum Catalog {
    static let ch1: [Option] = [Option(title: "CD/LINE", code: 0x1100), Option(title: "PHONO", code: 0x1103)]
    static let ch2: [Option] = [Option(title: "CD/LINE", code: 0x2200), Option(title: "PHONO", code: 0x2203)]
    static let usb56: [Option] = [
        Option(title: "CH1 Post-Fader", code: 0x1306),
        Option(title: "CH2 Post-Fader", code: 0x2306),
        Option(title: "Cross Fader A", code: 0x0307),
        Option(title: "Cross Fader B", code: 0x0308),
        Option(title: "MIC/AUX", code: 0x0309),
        Option(title: "REC OUT", code: 0x030A),
    ]
    static let level: [Option] = [
        Option(title: "-19 dB", code: 0x0000),
        Option(title: "-15 dB", code: 0x0100),
        Option(title: "-10 dB", code: 0x0200),
        Option(title: "-5 dB", code: 0x0300),
    ]
    static let idxCapture: UInt16 = 0x8002
    static let idxLevel: UInt16 = 0x8003
}

enum Setting: String, CaseIterable {
    case ch1 = "ch1"
    case ch2 = "ch2"
    case usb56 = "usb56"
    case level = "level"

    var options: [Option] {
        switch self {
        case .ch1: return Catalog.ch1
        case .ch2: return Catalog.ch2
        case .usb56: return Catalog.usb56
        case .level: return Catalog.level
        }
    }
    var defaultCode: UInt16 {
        switch self {
        case .ch1: return 0x1100
        case .ch2: return 0x2200
        case .usb56: return 0x0307
        case .level: return 0x0000
        }
    }
    var wIndex: UInt16 { self == .level ? Catalog.idxLevel : Catalog.idxCapture }
    var name: String {
        switch self {
        case .ch1: return "CH1 (USB 1/2)"
        case .ch2: return "CH2 (USB 3/4)"
        case .usb56: return "USB 5/6"
        case .level: return "Output Level"
        }
    }
    func title(for code: UInt16) -> String { options.first { $0.code == code }?.title ?? String(format: "0x%04X", code) }
}

final class Settings {
    static let shared = Settings()
    private let d = UserDefaults.standard

    init() {
        var defs: [String: Any] = ["autoApply": true]
        for s in Setting.allCases { defs[s.rawValue] = Int(s.defaultCode) }
        d.register(defaults: defs)
    }

    func code(_ s: Setting) -> UInt16 {
        let v = d.integer(forKey: s.rawValue)
        if let c = UInt16(exactly: v), s.options.contains(where: { $0.code == c }) { return c }
        return s.defaultCode
    }
    func set(_ s: Setting, _ code: UInt16) { d.set(Int(code), forKey: s.rawValue) }

    var autoApply: Bool {
        get { d.bool(forKey: "autoApply") }
        set { d.set(newValue, forKey: "autoApply") }
    }

    func transfer(_ s: Setting) -> ControlTransfer {
        let c = code(s)
        return ControlTransfer(label: "\(s.name) = \(s.title(for: c))", wValue: c, wIndex: s.wIndex)
    }
    func allTransfers() -> [ControlTransfer] { Setting.allCases.map { transfer($0) } }

    var summary: String {
        Setting.allCases.map { "\($0.name)=\($0.title(for: code($0)))" }.joined(separator: ", ")
    }
}

// MARK: - Launch at login (LaunchAgent, no Apple developer account needed)

enum LaunchAtLogin {
    static let label = "com.xess.djm-t1-routing"
    static let plistURL = FileManager.default.homeDirectoryForCurrentUser
        .appendingPathComponent("Library/LaunchAgents/\(label).plist")
    static let executablePath = "/Applications/DJM-T1 Routing.app/Contents/MacOS/DJM-T1 Routing"

    static var isEnabled: Bool { FileManager.default.fileExists(atPath: plistURL.path) }

    static func setEnabled(_ on: Bool) throws {
        let fm = FileManager.default
        if on {
            let dict: [String: Any] = [
                "Label": label,
                "ProgramArguments": [executablePath],
                "RunAtLoad": true,
                "LimitLoadToSessionType": "Aqua",
            ]
            let data = try PropertyListSerialization.data(fromPropertyList: dict, format: .xml, options: 0)
            try fm.createDirectory(at: plistURL.deletingLastPathComponent(), withIntermediateDirectories: true)
            try data.write(to: plistURL, options: .atomic)
        } else if fm.fileExists(atPath: plistURL.path) {
            try fm.removeItem(at: plistURL)
        }
    }
}

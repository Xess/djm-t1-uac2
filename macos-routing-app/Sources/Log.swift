import Foundation
import IOKit

/// Appends timestamped lines to ~/Library/Logs/DJM-T1-Routing.log (and stdout in CLI mode).
enum Log {
    static let url: URL = FileManager.default.homeDirectoryForCurrentUser
        .appendingPathComponent("Library/Logs/DJM-T1-Routing.log")
    static var echoToStdout = false
    private static let queue = DispatchQueue(label: "com.xess.djm-t1-routing.log")
    private static let fmt: DateFormatter = {
        let f = DateFormatter()
        f.dateFormat = "yyyy-MM-dd HH:mm:ss.SSS"
        return f
    }()

    static func write(_ msg: String) {
        let line = "\(fmt.string(from: Date()))  \(msg)\n"
        if echoToStdout { print(line, terminator: "") }
        queue.sync {
            let fm = FileManager.default
            try? fm.createDirectory(at: url.deletingLastPathComponent(), withIntermediateDirectories: true)
            // keep the log bounded (~1 MB)
            if let size = (try? fm.attributesOfItem(atPath: url.path)[.size]) as? Int, size > 1_000_000 {
                let old = url.appendingPathExtension("1")
                try? fm.removeItem(at: old)
                try? fm.moveItem(at: url, to: old)
            }
            if let h = try? FileHandle(forWritingTo: url) {
                h.seekToEndOfFile()
                h.write(line.data(using: .utf8)!)
                try? h.close()
            } else {
                try? line.data(using: .utf8)!.write(to: url)
            }
        }
    }
}

func ioReturnName(_ r: IOReturn) -> String {
    let names: [UInt32: String] = [
        0x00000000: "kIOReturnSuccess",
        0xe00002bc: "kIOReturnError",
        0xe00002bd: "kIOReturnNoMemory",
        0xe00002be: "kIOReturnNoResources",
        0xe00002c0: "kIOReturnNoDevice",
        0xe00002c1: "kIOReturnNotPrivileged",
        0xe00002c2: "kIOReturnBadArgument",
        0xe00002c5: "kIOReturnExclusiveAccess",
        0xe00002c7: "kIOReturnUnsupported",
        0xe00002c9: "kIOReturnInternalError",
        0xe00002ca: "kIOReturnIOError",
        0xe00002cd: "kIOReturnNotOpen",
        0xe00002d5: "kIOReturnBusy",
        0xe00002d6: "kIOReturnTimeout",
        0xe00002d8: "kIOReturnNotReady",
        0xe00002e2: "kIOReturnOffline",
        0xe00002e7: "kIOReturnNotAttached",
        0xe00002eb: "kIOReturnNotResponding",
        0xe00002ed: "kIOReturnAborted",
        0xe00002ee: "kIOReturnNotFound",
        0xe000404f: "kUSBPipeStalled",
        0xe0004051: "kUSBUnknownPipeErr",
    ]
    let u = UInt32(bitPattern: r)
    return String(format: "0x%08x", u) + (names[u].map { " (\($0))" } ?? "")
}


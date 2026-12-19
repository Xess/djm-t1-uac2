import Foundation
import IOKit
import IOKit.usb

let kDJMT1VendorID = 0x08E4   // 2276
let kDJMT1ProductID = 0x015E  // 350

/// One vendor control transfer to the DJM-T1.
struct ControlTransfer {
    let label: String
    let wValue: UInt16
    let wIndex: UInt16
}

struct TransferResult {
    let transfer: ControlTransfer
    let result: IOReturn
    let method: String
    var ok: Bool { result == kIOReturnSuccess }
    var description: String {
        String(format: "%@ wValue=0x%04X wIndex=0x%04X -> %@ [%@]",
               transfer.label, transfer.wValue, transfer.wIndex, ioReturnName(result), method)
    }
}

enum DJMUSB {
    // IOKit UUIDs (macros are not visible from Swift, so spelled out).
    // kIOCFPlugInInterfaceID  C244E858-109C-11D4-91D4-0050E4C6426F
    static let pluginInterfaceID = CFUUIDGetConstantUUIDWithBytes(nil, 0xC2,0x44,0xE8,0x58,0x10,0x9C,0x11,0xD4,0x91,0xD4,0x00,0x50,0xE4,0xC6,0x42,0x6F)
    // kIOUSBDeviceUserClientTypeID  9DC7B780-9EC0-11D4-A54F-000A27052861
    static let deviceUserClientTypeID = CFUUIDGetConstantUUIDWithBytes(nil, 0x9d,0xc7,0xb7,0x80,0x9e,0xc0,0x11,0xD4,0xa5,0x4f,0x00,0x0a,0x27,0x05,0x28,0x61)
    // kIOUSBDeviceInterfaceID (100)  5C8187D0-9EF3-11D4-8B45-000A27052861
    static let deviceInterfaceID = CFUUIDGetConstantUUIDWithBytes(nil, 0x5c,0x81,0x87,0xd0,0x9e,0xf3,0x11,0xD4,0x8b,0x45,0x00,0x0a,0x27,0x05,0x28,0x61)

    static func matchingDict() -> CFMutableDictionary? {
        guard let d = IOServiceMatching("IOUSBHostDevice") else { return nil }
        let m = d as NSMutableDictionary
        m["idVendor"] = NSNumber(value: kDJMT1VendorID)
        m["idProduct"] = NSNumber(value: kDJMT1ProductID)
        return d
    }

    /// Registry entry IDs of all currently attached DJM-T1 devices.
    static func connectedDeviceIDs() -> [UInt64] {
        var out: [UInt64] = []
        guard let m = matchingDict() else { return out }
        var it: io_iterator_t = 0
        guard IOServiceGetMatchingServices(kIOMainPortDefault, m, &it) == KERN_SUCCESS else { return out }
        defer { IOObjectRelease(it) }
        while case let s = IOIteratorNext(it), s != 0 {
            var id: UInt64 = 0
            if IORegistryEntryGetRegistryEntryID(s, &id) == KERN_SUCCESS { out.append(id) }
            IOObjectRelease(s)
        }
        return out
    }

    static func isConnected() -> Bool { !connectedDeviceIDs().isEmpty }

    private static func findService(registryID: UInt64?) -> io_service_t {
        guard let m = matchingDict() else { return 0 }
        var it: io_iterator_t = 0
        guard IOServiceGetMatchingServices(kIOMainPortDefault, m, &it) == KERN_SUCCESS else { return 0 }
        defer { IOObjectRelease(it) }
        var found: io_service_t = 0
        while case let s = IOIteratorNext(it), s != 0 {
            var id: UInt64 = 0
            IORegistryEntryGetRegistryEntryID(s, &id)
            if found == 0 && (registryID == nil || registryID == id) {
                found = s
            } else {
                IOObjectRelease(s)
            }
        }
        return found
    }

    /// Sends the given transfers to the DJM-T1. Calls DeviceRequest without USBDeviceOpen first
    /// (so AppleUSBAudio keeps the audio interfaces); opens only if the kernel answers kIOReturnNotOpen.
    static func send(_ transfers: [ControlTransfer], registryID: UInt64? = nil) -> [TransferResult] {
        func failAll(_ r: IOReturn, _ why: String) -> [TransferResult] {
            transfers.map { TransferResult(transfer: $0, result: r, method: why) }
        }
        let service = findService(registryID: registryID)
        guard service != 0 else { return failAll(kIOReturnNoDevice, "DJM-T1 not found") }
        defer { IOObjectRelease(service) }

        var plugin: UnsafeMutablePointer<UnsafeMutablePointer<IOCFPlugInInterface>?>? = nil
        var score: Int32 = 0
        let kr = IOCreatePlugInInterfaceForService(service, deviceUserClientTypeID, pluginInterfaceID, &plugin, &score)
        guard kr == KERN_SUCCESS, let plugin = plugin, let pluginVtbl = plugin.pointee else {
            return failAll(kr == KERN_SUCCESS ? kIOReturnError : kr, "IOCreatePlugInInterfaceForService failed")
        }
        defer { _ = IODestroyPlugInInterface(plugin) }

        var raw: LPVOID? = nil
        let hr = pluginVtbl.pointee.QueryInterface(plugin, CFUUIDGetUUIDBytes(deviceInterfaceID), &raw)
        guard hr == 0, let raw = raw else { return failAll(kIOReturnUnsupported, "QueryInterface(IOUSBDeviceInterface) failed hr=\(hr)") }
        let dev = raw.assumingMemoryBound(to: UnsafeMutablePointer<IOUSBDeviceInterface>.self)
        defer { _ = dev.pointee.pointee.Release(dev) }

        var opened = false
        defer { if opened { _ = dev.pointee.pointee.USBDeviceClose(dev) } }

        var results: [TransferResult] = []
        for t in transfers {
            var req = IOUSBDevRequest(bmRequestType: 0x40, bRequest: 0x03, wValue: t.wValue, wIndex: t.wIndex,
                                      wLength: 0, pData: nil, wLenDone: 0)
            var method = opened ? "USBDeviceOpen path" : "DeviceRequest without USBDeviceOpen"
            var r: IOReturn
            if opened {
                r = dev.pointee.pointee.DeviceRequest(dev, &req)
            } else {
                r = dev.pointee.pointee.DeviceRequest(dev, &req)
                if r == kIOReturnNotOpen {
                    let o = dev.pointee.pointee.USBDeviceOpen(dev)
                    Log.write(String(format: "  DeviceRequest returned kIOReturnNotOpen; USBDeviceOpen -> %@", ioReturnName(o)))
                    if o == kIOReturnSuccess {
                        opened = true
                        method = "USBDeviceOpen -> DeviceRequest"
                        r = dev.pointee.pointee.DeviceRequest(dev, &req)
                    } else {
                        method = "DeviceRequest kIOReturnNotOpen, USBDeviceOpen failed"
                        r = o
                    }
                }
            }
            results.append(TransferResult(transfer: t, result: r, method: method))
        }
        return results
    }
}

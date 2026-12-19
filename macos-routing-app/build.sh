#!/bin/bash
# Builds DJM-T1 Routing.app with swiftc and installs it to /Applications (ad-hoc signed).
set -euo pipefail
cd "$(dirname "$0")"
APP_NAME="DJM-T1 Routing"
OUT="${1:-/Applications}/${APP_NAME}.app"
STAGE="build/${APP_NAME}.app"
rm -rf build
mkdir -p "$STAGE/Contents/MacOS" "$STAGE/Contents/Resources"
cp Info.plist "$STAGE/Contents/Info.plist"
# App icon: use AppIcon.icns, regenerating it from AppIcon-1024.png with iconutil if missing.
if [ ! -f AppIcon.icns ] && [ -f AppIcon-1024.png ]; then
  ICONSET="build/AppIcon.iconset"
  mkdir -p "$ICONSET"
  for S in 16 32 128 256 512; do
    sips -z "$S" "$S" AppIcon-1024.png --out "$ICONSET/icon_${S}x${S}.png" >/dev/null
    D=$((S*2))
    sips -z "$D" "$D" AppIcon-1024.png --out "$ICONSET/icon_${S}x${S}@2x.png" >/dev/null
  done
  iconutil -c icns "$ICONSET" -o AppIcon.icns
  rm -rf "$ICONSET"
fi
if [ -f AppIcon.icns ]; then
  cp AppIcon.icns "$STAGE/Contents/Resources/AppIcon.icns"
fi
swiftc -swift-version 5 -O -target arm64-apple-macosx12.0 \
  Sources/*.swift \
  -framework AppKit -framework IOKit -framework CoreFoundation \
  -o "$STAGE/Contents/MacOS/$APP_NAME"
codesign --force --deep --sign - "$STAGE"
if pgrep -f "${APP_NAME}.app/Contents/MacOS/${APP_NAME}$" >/dev/null; then
  pkill -f "${APP_NAME}.app/Contents/MacOS/${APP_NAME}$" || true
  sleep 1
fi
rm -rf "$OUT"
mkdir -p "$(dirname "$OUT")"
cp -R "$STAGE" "$OUT"
codesign --force --deep --sign - "$OUT"
echo "Installed: $OUT"
file "$OUT/Contents/MacOS/$APP_NAME"
codesign --verify --verbose=2 "$OUT"

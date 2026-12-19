#!/usr/bin/env python3
"""
Draft MIDI ungate patch for DJM-T1 v3.00 (ANALYSIS ONLY — do not flash yet).

Problem
-------
HSRAM MIDI producer (file offset 0xEB140) reads session flag *0x0C090239 and
skips TX when it is zero:

    eb14e  mov.b  @r6, r13        ; r6 = 0x0C090239
    eb154  tst    r13, r13        ; T=1 if flag==0
    eb15e  bt/s   0xeb1ea         ; flag clear → skip MIDI  (opcode 0x8D44)
    eb160  add    r14, r12        ; delay slot (needed by MIDI path)

That flag is set by FUN_0c052c98 when the multi-pipe session (HID poll + audio)
comes up. Arm flags at 0xFFF8C130–136 (handler at 0x0C06C2E4 / file 0x6C2E4)
are necessary but not sufficient (evidence/djm-t1-linux).

Patch
-----
NOP the bt/s at 0xEB15E (0x8D44 → 0x0009). The delay-slot `add` is kept so both
flag-clear and flag-set fall into the MIDI producer. Do NOT invert to bf/s —
that would skip when the flag *is* set and break the already-working Windows
session path.

Usage
-----
  .venv/bin/python patches/midi_ungate.py \\
      --in  fw/DJMT1MAIN_v300_flash.bin \\
      --out fw/DJMT1MAIN_v300_midiungate.bin

Verify:
  .venv/bin/python -c "..."  # see script self-check
  # expect eb15e: nop

Then optionally: .venv/bin/python tools/upd.py pack <out.bin> <out.UPD>
Still DO NOT flash without human review and a recovery plan (§1 of notes).
"""
from __future__ import annotations
import argparse, hashlib, pathlib, sys

OFF = 0xEB15E
EXPECT = bytes.fromhex("8d44")  # bt/s
PATCH = bytes.fromhex("0009")   # nop


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--in", dest="src", required=True)
    ap.add_argument("--out", dest="dst", required=True)
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()

    data = pathlib.Path(args.src).read_bytes()
    if len(data) != 0x100000:
        sys.exit(f"expected 1 MiB raw image, got {len(data):#x} bytes")
    cur = data[OFF:OFF + 2]
    if cur not in (EXPECT, PATCH):
        sys.exit(f"opcode at {OFF:#x} is {cur.hex()}, expected {EXPECT.hex()} "
                 f"(bt/s) or already-patched nop. Aborting.")
    print(f"SHA-256 in : {hashlib.sha256(data).hexdigest()}")
    print(f"  [{OFF:#07x}] {cur.hex()} -> {PATCH.hex()}  (bt/s -> nop)")
    if args.dry_run:
        print("dry-run; not writing")
        return
    if cur == PATCH:
        print("already patched; copying as-is")
    out = bytearray(data)
    out[OFF:OFF + 2] = PATCH
    pathlib.Path(args.dst).write_bytes(out)
    print(f"SHA-256 out: {hashlib.sha256(out).hexdigest()}")
    print(f"wrote {args.dst}")


if __name__ == "__main__":
    main()

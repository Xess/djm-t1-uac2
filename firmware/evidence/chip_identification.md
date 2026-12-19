# MCU identification from firmware v3.00 (method: peripheral-address fingerprinting)

Image: fw/DJMT1MAIN_v300_flash.bin (1 MiB, big-endian SH-2A, from DJMT1MAIN.UPD offset 0x20).
Vectors: PC=0x20000800 (CS0 area-0 mirror, cache-off), SP=0xFFF90000 (top of 64 KB high-speed RAM at 0xFFF80000).

| Address used by firmware | Where seen | SH7203 / SH7263 meaning (R01UH0458 / SH7263 HWM) | SH7216 | SH7264/SH7266 | SH7269 |
|---|---|---|---|---|---|
| 0xFFFE0010 (16-bit write) | reset @0x802 | FRQCR | n/a | FRQCR | FRQCR |
| 0xFFFC004C | reset @0x85a | SDCR (SDRAM ctl) | - | SDCR | SDCR |
| 0xFFFF201E (bclr.b) | reset @0x888 | RTC RCR2 | - | VDC3 area | SSIF4 FIFO (32-bit only) |
| 0xFFFF2808 (16-bit r/w) | reset @0x8aa | DSFR deep-standby flags | - | VDC3 GRCINTCNT1 | - |
| 0xFFFC1C00..1C7x (~150 refs) | main/emerg USB code | **USB 2.0 HS host/function: SYSCFG, BRDYSTS 0x46, BEMPSTS 0x4A, DCPCTR 0x60, PIPESEL 0x64, PIPExCTR 0x70+** | (USB at 0xFFFE7000, FS only, no iso) | USB at 0xFFFFC000 | SPIBSC (no 1C60) |
| 0xFFFFC000/C800/D000/D800 | main | **SSI ch0..3 (SSICR_n)** | - | SSI at 0xFFFF0000.. | SSIF at 0xFFFF0000.. |
| 0xFFFE1000 / 0xFFFE1200 | main | DMAC SAR_0 / DMAOR | | | |
| 0xFFFEC000 | boot/main | CMT CMSTR | | | |
| 0xFFFE5800 | main | ADC ADDRA (pots/faders?) | | | |
| 0xFFFE3800.. | boot/main | PFC/ports | | | |
SH7263-only blocks (SRC 0xFFFF4000, CD-ROM decoder 0xFFFC2000, IEBus 0xFFFEF000): **no references** -> SH7203 (or SH7263 with those unused).
Conclusion: Renesas SH7203 group (SH-2A FPU, no on-chip flash, boots from external CS0 memory), SH7263 not excluded. Package marking NOT verified (needs board photo / service manual parts list).

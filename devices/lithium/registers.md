<!-- generated from devices/lithium/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 6b1470d04020fb521f2af890d9d2bb240b37e4f4088e3a6462591bf216e72cd1 -->

# Lithium (I/O ASIC of the SGI Visual Workstation 320 and 540): the PCI bridge window and the audio engine, as SGI's Linux platform code names them

Offsets and bits are software definitions from the Linux Visual Workstation code, cross-checked against SGI's shipped Windows NT 4.0 HAL (halborg.dll 1.3), audio driver (sgisound.sys 5.2.2) and unadjusted-system-time driver (sgiust.sys 5.2.2). Grades: established means the Linux code and a shipped binary (a Windows driver or the HAL, or the PROM) agree (or the item is a window address both map); inferred means only Linux defines it, established of Linux and not of the shipped system. The shipped audio driver was read for the register file only where this page says so. Original basis: the bridge interrupt and bus-number registers from the platform setup and PCI code, the audio engine from SGI's own sound driver (copyright 1999 SGI). The chip's specification is not held. Two bridges (A and B) each show a PCI configuration-style header at a fixed physical window; the audio engine sits at a third. Reset values are unknown throughout. Only registers a kernel touches are here.

Unit `lithium`, macro prefix `LITHIUM`.
Default source: SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| bridge | byte |  |
| audio | byte |  |
| audio_page1 | byte |  |
| audio_page2 | byte |  |
| stamp | byte |  |
| video_chan | byte |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `host_ctl` | 0x0 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `intr_status` | 0x10 | rw | 32 |  | audio | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `intr_mask` | 0x14 | rw | 32 |  | audio | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `codec_command` | 0x18 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `codec_data` | 0x1c | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `comm1_base` | 0x100 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `comm1_ctl` | 0x104 | rw | 32 |  | audio | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `comm1_cfg` | 0x108 | rw | 32 |  | audio | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `comm2_base` | 0x10c | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `comm2_ctl` | 0x110 | rw | 32 |  | audio | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `comm2_cfg` | 0x114 | rw | 32 |  | audio | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `ust_low` | 0x200 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `ust_high` | 0x204 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `audio1_ust` | 0x300 | r | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `audio1_msc` | 0x304 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `audio2_ust` | 0x308 | r | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `audio2_msc` | 0x30c | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_in1_ust` | 0x340 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_in1_msc` | 0x344 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_in2_ust` | 0x348 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_in2_msc` | 0x34c | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_out1_ust` | 0x350 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_out1_msc` | 0x354 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_out2_ust` | 0x358 | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_out2_msc` | 0x35c | rw | 32 |  | audio | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `silence_word` | 0x500 | w | 32 |  | audio_page1 | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `dma_pointer_copy` | 0x98 | w | 32 | 2 | audio_page2 | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `bridge_cmd` | 0x4 | rw | 16 |  | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `bridge_status` | 0x6 | rw | 16 |  | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `bridge_rev` | 0x8 | r | 8 |  | bridge | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `bridge_40` | 0x40 | rw | 32 |  | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `bus_number` | 0x44 | rw | 16 |  | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `int_enable` | 0x46 | rw | 16 |  | bridge | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `err_status` | 0x48 | rw | 32 |  | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `bridge_58` | 0x58 | rw | 32 |  | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `dma_ctl` | 0x60 | rw | 32 | 32 | bridge | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `cfg_addr` | 0xf8 | rw | 32 |  | bridge | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `cfg_data` | 0xfc | rw | 32 |  | bridge | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `build_stamp` | 0x4 | r | 32 |  | stamp | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_ctl` | 0x0 | rw | 32 |  | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_status` | 0x8 | r | 32 |  | video_chan | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_config` | 0x10 | rw | 32 |  | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_nda` | 0x18 | rw | 32 |  | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_off` | 0x20 | rw | 32 | 2 | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_size` | 0x30 | rw | 32 | 2 | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_h` | 0x40 | rw | 32 | 2 | video_chan | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_v` | 0x50 | rw | 32 | 2 | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_win` | 0x60 | rw | 32 | 2 | video_chan | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_fmt` | 0x70 | rw | 32 | 2 | video_chan | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_genlock_delay` | 0x80 | rw | 32 |  | video_chan | unknown | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |
| `video_sync_cfg` | 0x88 | rw | 32 |  | video_chan | unknown | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 |

### Register `host_ctl`

Audio link controller. The driver resets the codec link by writing reset, waiting a microsecond, then writing link_enable alone, and never reads the register after that in the code read. PROM 1.0004 to 1.1005 also store link enable plus bit 8 here, as a 32-bit write on Lithium generation 5 (software/firmware/visws/boot-path.md). Linux and the PROM access the register as 32 bits, the NT driver as 16. The three low bits are named by the driver but never tested. The codec's INIT flag clears 400 to 800 microseconds after its RESET pin is released (data sheet, pages 28 and 52), so the timer starts at the write that clears reset, not at link_enable (inferred: reset is taken to be the pin; both drivers clear reset and enable the link back to back, so no software tells the two apart).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `reset` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 asserts the codec reset (the driver's comment calls it the active-low reset signal). |
| 14 | `link_enable` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 takes the codec link out of reset after the reset pulse. |
| 8 | `prom_bit8` | unknown |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Set by the PROM's host-control store on generation 5; no audio driver reads or writes it, and its meaning is unknown. |
| 2 | `link_failure` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Link failure. The NT audio driver's link check (HwCheckLink) reads the halfword at offset 0 and treats the link as good when this bit is 0; it is the only bit that driver tests. |
| 1 | `link_codec` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Name only (LI_HC_LINK_CODEC). |
| 0 | `link_ready` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Name only (LI_HC_LINK_READY). |

### Register `intr_status`

Audio interrupt status. The driver clears pending bits by writing ones to the bits it wants cleared, and writes all ones to clear everything, so the bits are write-one-to-clear (inferred from the driver's use; no comment says so). It then masks the value it read with the mask register. The status therefore holds raw conditions whether or not they are enabled: Linux clears stale bits before it enables a source and again after it disables one, and the handler ANDs the read with the mask, which would be pointless if masked bits stayed clear (inferred; the NT driver never reads the register, and no code reads it with the mask at 0).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `link_err` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Codec link error. |
| 3 | `comm2_trig` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Output channel trigger point reached. |
| 2 | `comm2_underflow` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Output channel underflow. |
| 1 | `comm1_trig` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Input channel trigger point reached. |
| 0 | `comm1_overflow` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Input channel overflow. |

### Register `intr_mask`

Audio interrupt enable mask, same bit layout as the status. The driver sets bits by read-modify-write and clears them the same way. Reset state unknown; the NT driver never touches it.

### Register `codec_command`

Codec register access. A write starts a codec register read or write; the driver waits until busy clears (about two ticks at most) before and after. For a write it puts the data in codec_data first; for a read it reads codec_data afterwards. Linux accesses it as a 32-bit word and the NT driver as a 16-bit halfword. What a command does while the link is in reset or not enabled is not shown by any driver (see audio.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `busy` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 while a transfer is in progress. |
| 7 | `dir` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 read, 0 write. |
| 6:0 | `addr` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Codec register number; the NT driver writes registers 0 to 28 (the data sheet defines 0 to 28). |

### Register `codec_data`

Codec register data, 16 bits used by the driver.

### Register `comm1_base`

Input DMA ring buffer base: the 40-bit physical address shifted right 8, with bit 29 set. The driver says bit 37 of the address (bit 29 here) must be set, and that it enables cache coherence. The ring is up to 8 KiB, 256 byte-aligned. Linux writes this register once at attach with the input buffer's address, even when only output is used, because the input channel carries stray data otherwise (its comment quotes the NT driver on this).

### Register `comm1_ctl`

Input DMA control and pointers. The two low bytes are the write and read pointers in 32-byte chunks; for the input channel the hardware advances the write pointer and software the read pointer. The driver reads and writes each pointer as a single byte, at the first and second byte of this register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `reset` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 resets the channel; the driver writes it alone before setting up. |
| 30:28 | `size` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Ring size code: log2(ring bytes) minus 6. Linux writes 7 for 8 KiB; the NT driver always writes 7: it sets the 8 KiB size unconditionally, and its 4 KiB branch (code 6) is never reached. Codes below 2 are not used by Linux. |
| 27 | `dma_enable` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 runs the channel. The NT driver sets it last, after the base, configuration and size, and clears it again when it stops an input channel. |
| 26:24 | `tmask` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Trigger mask. The hardware pointer is compared with tptr on the low (8 minus this) bits only, mask 0xff >> tmask: 0 compares all eight bits (one trigger per pass of the ring), 7 compares bit 0 only (a trigger every 2 steps). The period is 2^(8 - tmask) steps, which is how Linux sizes a fragment (tmask = 13 - log2 of its bytes). The vendor text quoted in Linux gives masks 0xff and 0x01 for 0 and 7; Linux's own formula beside it uses the complement, contradicts its other sentences and its use, and is not followed. The NT driver always leaves tmask 0. |
| 23:16 | `tptr` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Trigger pointer, 32-byte chunks. Linux always writes 0, so triggers fall at multiples of the trigger period; the NT driver never sets it. |
| 15:8 | `rptr` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Read pointer, 32-byte chunks. Software on input. The NT driver accesses it as the byte at offset +1 (hardware on output, software on input). |
| 7:0 | `wptr` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Write pointer, 32-byte chunks. Hardware on input. The NT driver reads and writes it as the byte at offset +0 of the register (software on output, hardware on input). |

### Register `comm1_cfg`

Input DMA configuration.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `lock` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Name only; the driver clears it. |
| 6:4 | `slot` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Serial slot of the codec the channel uses; Linux writes 2 for both channels; the NT audio driver never writes the field, so it stays 0 there. |
| 3 | `direction` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 output, 0 input (NT driver: set for the output channel only). |
| 2 | `mode` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 stereo, 0 mono (NT driver: set when the format has two channels). |
| 1:0 | `format` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 0 is 8-bit unsigned (the engine xors each byte with 0x80), 1 is 16-bit two's complement. The NT driver derives the value from the sample size (8 gives 0, 16 gives 1) and writes the silence word 0x80808080 or 0 to match. |

### Register `comm2_base`

Output DMA ring buffer base, same encoding as comm1_base.

### Register `comm2_ctl`

Output DMA control and pointers, same layout as comm1_ctl. For output the hardware advances the read pointer and software the write pointer.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `reset` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 resets the channel; the driver writes it alone before setting up. |
| 30:28 | `size` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Ring size code: log2(ring bytes) minus 6. Linux writes 7 for 8 KiB; the NT driver always writes 7: it sets the 8 KiB size unconditionally, and its 4 KiB branch (code 6) is never reached. Codes below 2 are not used by Linux. |
| 27 | `dma_enable` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 runs the channel. The NT driver sets it last, after the base, configuration and size; for output it clears it only with the control-word write at the next start, not when it stops. |
| 26:24 | `tmask` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Trigger mask. The hardware pointer is compared with tptr on the low (8 minus this) bits only, mask 0xff >> tmask: 0 compares all eight bits (one trigger per pass of the ring), 7 compares bit 0 only (a trigger every 2 steps). The period is 2^(8 - tmask) steps, which is how Linux sizes a fragment (tmask = 13 - log2 of its bytes). The vendor text quoted in Linux gives masks 0xff and 0x01 for 0 and 7; Linux's own formula beside it uses the complement, contradicts its other sentences and its use, and is not followed. The NT driver always leaves tmask 0. |
| 23:16 | `tptr` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Trigger pointer, 32-byte chunks. Linux always writes 0, so triggers fall at multiples of the trigger period; the NT driver never sets it. |
| 15:8 | `rptr` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Read pointer, 32-byte chunks. Hardware on output. The NT driver reads it as the byte at offset +1. |
| 7:0 | `wptr` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Write pointer, 32-byte chunks. Software on output. The NT driver reads and writes it as the byte at offset +0 of the register (output: software writes it). |

### Register `comm2_cfg`

Output DMA configuration, same layout as comm1_cfg.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `lock` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Name only; the driver clears it. |
| 6:4 | `slot` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Serial slot of the codec the channel uses; Linux writes 2 for both channels; the NT audio driver never writes the field, so it stays 0 there. |
| 3 | `direction` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 output, 0 input (NT driver: set for the output channel only). |
| 2 | `mode` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 1 stereo, 0 mono (NT driver: set when the format has two channels). |
| 1:0 | `format` | established |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | 0 is 8-bit unsigned (the engine xors each byte with 0x80), 1 is 16-bit two's complement. The NT driver derives the value from the sample size (8 gives 0, 16 gives 1) and writes the silence word 0x80808080 or 0 to match. |

### Register `ust_low`

Low word of a 64-bit counter Linux calls unadjusted system time, microseconds since boot (the unit is Linux's comment; the time driver scales the value by 1000). Linux's sound driver (its register comments and li_read_USTMSC) says it counts microseconds and carries into the high word every 2^32 of them, so a model may run it at 1 MHz from host time (inferred; no clock source is named); a read of this word between the high-word reads is discarded by Linux (li_read_USTMSC), and the NT audio driver does not need it to advance. The NT audio driver never reads it. The time driver and the video driver map these eight bytes on their own, and the time driver writes zero to both words at load, so they are writable. Both drivers also retry a read when the low halfword is 0xffff (their rules differ; see the NT drivers page).

### Register `ust_high`

High word of the same counter. The NT audio, time and video drivers all read it before and after the other words and retry if it changed; the time driver zeroes it at load.

### Register `audio1_ust`

Time stamp of the input channel's last sample counter update. Read only as software uses it: no driver writes it. The load-time zeroing the NT notes describe goes to other words: the unadjusted-system-time driver zeroes the two counter words ust_low and ust_high (sgiust.sys 5.2.2, read in full), and the NT audio driver zeroes the media stream counters audio1_msc and audio2_msc when a stream starts (sgisound.sys 5.2.2; software/visws/nt-drivers.md). Whether the hardware accepts a write here is unknown. The NT driver pairs it with ust_high (read first, re-read afterwards, retried until equal) to form a 64-bit time stamp for the media stream counter.

### Register `audio1_msc`

Input media stream counter: samples processed as of audio1_ust. The NT driver writes zero to it when it starts input with no pending counter pair, so it is writable.

### Register `audio2_ust`

Time stamp for the output channel, read the same way as audio1_ust; no driver writes it either.

### Register `audio2_msc`

Output media stream counter. The NT driver writes zero to it when it starts output with no pending counter pair, so it is writable.

### Register `video_in1_ust`

Time stamp word of the first video input channel's pair (window 0xfa000000). Same role as the audio channel pairs: the video driver reads it against the high word of the system time counter and zeroes it when a channel starts.

### Register `video_in1_msc`

Media stream counter word of the first video input channel: bits 31:1 the count, bit 0 a flag the driver returns separately. The driver extends the 31-bit count to 64 bits in software and writes zero at channel start.

### Register `video_in2_ust`

Time stamp word of the second video input channel (window 0xfb000000).

### Register `video_in2_msc`

Media stream counter word of the second video input channel.

### Register `video_out1_ust`

Time stamp word of the first video output channel (window 0xf8000000).

### Register `video_out1_msc`

Media stream counter word of the first video output channel.

### Register `video_out2_ust`

Time stamp word of the second video output channel (window 0xf9000000).

### Register `video_out2_msc`

Media stream counter word of the second video output channel.

### Register `silence_word`

A word on the second audio page, offset from physical 0xff00f000. The NT audio driver stores the silence sample here before it starts DMA, in both directions: 0x80808080 for 8-bit samples, 0 for 16-bit (sgisound.sys 5.2.2, sndStartDMA, read in full for the Windows 2000 build only; the NT 4.0 builds do the same, see the audio page, section 7). Linux's Visual Workstation sound driver writes it only once, with 0, when output stops; it never writes 0x80808080. Linux's comment calls it an undocumented register holding the zero sample, which the hardware repeats after an underflow with a bug that leaves the old value in place. That comment is the only statement of its role, so the role is inferred. No driver reads it, so access is write only as software uses it and the readable value is unknown.

### Register `dma_pointer_copy`

Two words on the third audio page, offset from physical 0xff010000 (0x98 and 0x9c). Linux's comment calls them undocumented internal copies of the DMA read and write pointers that the chip fails to zero when DMA stops, so it zeroes them itself after stopping output. The NT driver zeroes both when it starts output (sgisound.sys 5.2.2, sndStartDMA, Windows 2000 build; the NT 4.0 builds do the same, see the audio page, section 7). No driver reads them, so access is write only as software uses it. Which word is which pointer is unknown. The behaviour is Linux's statement only and the accesses are established, so the role is inferred.

Array of 2 registers, stride 4.

### Register `bridge_cmd`

Command word of the standard header. The NT HAL stores all ones here once when it sets up a bridge whose revision byte is above zero; nothing reads it back. Whether every bit is writable is unknown. No reset value is known.

### Register `bridge_status`

Status word of the standard header. The HAL stores a value with bits 15:11 set here at bridge set-up and the master-abort bit (bit 13) after each configuration access; the PROM never touches it. That the bits clear on a written one is the standard header's rule and is inferred. Which bits the bridge ever sets is unknown.

### Register `bridge_rev`

Revision byte. The HAL tests it above zero to choose where the bus number goes; the PROM tests bridge B's byte against zero and maps zero to Lithium generation 1. Only zero or not zero is used; the values and the reset state are unknown.

### Register `bridge_40`

When the revision byte is zero the top byte holds the bus number: the HAL clears bits 31:24 and ORs in the bus number shifted up 24, as a 32-bit read-modify-write. PROM 1.0002 and 1.0004 also read-modify-write this word on both bridges, keeping bits 23:6 and 4:0 and setting bit 5; on bridge A they also set bit 24 (top byte 0x01), on bridge B the top byte becomes 0, before their error-status and control stores. Later PROM images do not touch it. The HAL writes it only when the revision byte is zero. The meaning of the other bits is unknown.

### Register `bus_number`

Bus numbers behind the bridge. Linux reads it as a 16-bit value from each bridge's window and keeps the low byte as that bridge's PCI bus number, then scans that bus. The header comment says low byte primary, high byte subordinate; the high byte is never read by Linux. It is writable: the NT HAL read-modify-writes it (clears and sets the low byte for the primary number, then the next byte for the subordinate number) and the PROM stores its two bytes separately in its bus numbering. The self-test also reads and restores the dword that holds it, in bridge B only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `subordinate` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Highest bus number behind the bridge, from the header comment only. |
| 7:0 | `primary` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Bus number the kernel scans for this bridge. |

### Register `int_enable`

Interrupt enables, one bit per PCI interrupt source of the bridge. Linux writes it once at start-up, to every device bit on both bridges (the 2.2 kernel writes 0xffff, later kernels 0x00ff), and never reads it. The header calls the five low bits the INTA lines of the five slots and the next three the shared INTB, INTC and INTD. The PROM self-test requires bits 13:8 to be settable and clearable, on bridge B only (it reads, tests and restores the 32-bit word that holds this register in its upper half, mask bits 29:24), so six more bits exist above the eight the kernels use; their sources are unknown. The NT HAL uses the register differently from the header comment: for a Cobalt interrupt line n below 16 (lines 0 to 7 on bridge A, 8 to 15 on bridge B) it ORs bit n&7 into this register, under a spin lock, once, and never clears a bit (halborg.dll 1.3 HalpEnableLiInt, read in full). So the bit gates the Cobalt line by number, whichever bus the source is on, which does not fit the per-device reading of the bit names below; the bit names stay as the header comment gives them (inferred) and the HAL's use is the established software behaviour. Reset state unknown, and so whether the firmware leaves it masked.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `intd` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTD from any device. |
| 6 | `intc` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTC from any device. |
| 5 | `intb` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTB from any device. |
| 4 | `inta_4` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTA of device 4. |
| 3 | `inta_3` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTA of device 3. |
| 2 | `inta_2` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTA of device 2. |
| 1 | `inta_1` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTA of device 1. |
| 0 | `inta_0` | inferred |  | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | INTA of device 0 on this bridge. |

### Register `err_status`

Error status. The PROM stores all ones here in both bridges at the start of its bridge set-up and nothing in the NT HAL or the PROM reads it, so the PROM never examines what the bridge records. The shipped NT USB driver also writes all ones and prints the word as PCI Error Status. Write-one-to-clear is the reading of those stores and the name. The bit meanings, what raises them and whether the bridge reports parity errors are unknown. The USB driver's message table also has a "PCI Error Status Address" string, which implies an address register beside this one; the driver's code touches only the error status word (it maps 0x70 bytes of the window and stores once), so the address register's offset is unread and unknown.

### Register `bridge_58`

Bridge control, meaning unknown. All accesses are 32-bit and all by the PROM: the boot block ORs the low five bits into it in both bridges before the main module runs, the main module then stores a value with bit 11 and bits 4:0 set, and the self-test checks that bits 1:0 can be set and cleared, on bridge B only. The NT HAL never touches it.

### Register `dma_ctl`

Thirty-two words, one per PCI device number on the bridge's bus (inferred from the PROM's device scan, which indexes them by device number). The PROM sets up the first five with one 32-bit read-modify-write each, in both bridges, and its device scan read-modify-writes any of the 32 for a QLogic ISP2100 Fibre Channel adapter: it clears bits 7:6 and sets bits 9:8 of that device's word. Bits 5:1 and bit 10 are cleared and bits 31:12, 11, 9:6 and 0 are kept. Then bit 10 is set unless the firmware setting coherentdma starts with n, and bits 13, 7, 6 and 1 are set on Lithium generation 5 or later unless the setting streambuffer starts with n. The setting names make bit 10 coherent DMA and the other four stream buffering (inferred from the names only). What bits 11, 8 and 5:2 do is unknown. The NT HAL never touches them.

Array of 32 registers, stride 4.

### Register `cfg_addr`

Configuration address for a type 1 cycle on the bridge's own bus and the buses behind it: bit 31 set, bus in 23:16, device in 15:11, function in 10:8, dword register in 7:2. Used by the HAL and, from the first instruction after reset, by the PROM boot block on bridge B. The PROM self-test checks, on bridge B only, that bits 23:2 can be set and cleared; it reads the old value first and restores it.

### Register `cfg_data`

Configuration data. Accessed as a byte, halfword or word; the lane is picked by the low address bits (the boot block stores a byte at this offset plus the register's low two bits).

### Register `build_stamp`

Word at physical 0xff01c004, in a one-page Lithium-side block that no driver touches. The PROM reads it (no HAL or driver read was found) and compares it with four values that decode as Unix times of 30 July, 10 September, 2 November and 7 December 1998 (0x35c0194c, 0x35f7357f, 0x363e4470, 0x366c3dfb) to pick the Cobalt I/O generation 2 to 5; a larger value gives 6, any other value gives -2, and bridge B's revision byte of zero gives 1 before the word is read. PROM 1.1005 also copies a table into the table window (constant TABLE_WINDOW_PHYS) unless the word is above 0x36ffd62f; that gate was read in 1.1005 only. The firmware prints it as the Serial I/O revision. A build stamp is a reading from the values, so the meaning is inferred; the reads are established (PROM 1.1005 and 1.0006, whole functions; see software/firmware/visws/boot-path.md). The block's other words are unknown, and so are its reset and write behaviour.

### Register `video_ctl`

Channel control and enable in each 0x80-byte video window (offset from 0xf8000000, 0xf9000000, 0xfa000000 or 0xfb000000; register n is at 8n). The NT video driver writes 0 to stop, 3 to start an output channel and 3 with bit 12 also set to start an input channel, and its interrupt handler reads it first and returns not-mine when bit 1 is clear. Bit 0 must read 1 in the deferred handler or it reports an error. What bit 12 does on input and whether bit 1 is level or latched are software expectations from that use; no reset value is known.

### Register `video_status`

Channel status. The handler reads it with a mask of all ones and, when a second read is needed, ORs the new value into the old one, which reads like a read-to-clear status (inferred; no write to it is made). Bit 1 field or frame event, bit 12 an event reported as a general-purpose-input change, bit 17 (input) or bit 12 (output) the field parity, input bit 10 and output bits 8:7 fatal errors that stop the channel, input bits 13, 11, 9, 7:3 and output bits 9:4 error codes the driver turns into messages. The meaning of each error bit is the driver's numbering only. See software/visws/video-io.md.

### Register `video_config`

Channel configuration, written twice by the driver with bits 1:0 first 0 and then 3 (release from reset, inferred). The remaining bits differ by direction and are listed on the video page: input has the 8-bit D1 flag, D1 error-correct flag, source selects, loopback select, tile-memory, interleave and coherent flags, and a constant bit 11; output has a genlock source, the same two D1 flags, the genlock start-of-field offsets for odd and even fields, tile-memory, interleave and coherent flags, and a constant bit 18. The two reset-style channel fields in the driver's record are never written.

### Register `video_nda`

Next descriptor address. The driver writes the physical address of a 4 KiB page-frame table shifted right 4, with bit 2 set and bit 1 set, and bit 0 set for the second field of a frame (the table is 128-byte aligned so the low three bits of the shifted address are zero). The handler reads bit 2 back to see whether the engine has taken it. Only the low 32 bits of the physical address are used. Register 0 is written 0 and this register 0 to stop.

### Register `video_off`

Per-field offset registers (register 4 for the first field, 5 for the second): the line stride in bytes in bits 31:12 and the byte offset of the field within the first page in bits 11:0. Written as zero when the channel is in tile-memory mode.

Array of 2 registers, stride 8.

### Register `video_size`

Registers 6 and 7. Output: the active lines of the field in bits 31:12 and the line width in bytes in bits 11:0. Input: the number of pages in the field's frame table.

Array of 2 registers, stride 8.

### Register `video_h`

Registers 8 and 9, horizontal timing. Output: horizontal blank in bits 9:0 and horizontal active in bits 19:10, in pixels (138 and 720 for 525-line, 144 and 720 for 625-line, from the shipped defaults). Input: capture start in bits 9:0, capture end in bits 19:10, a filter count in bits 29:20 and the square or non-square filter select in bits 31:30. The library sets the filter count to the pixel-shape-converted width (width x 10 / 11 for 525-line, x 12 / 11 for 625-line, rounded up to even) and the select to 2 for 525-line, 1 for 625-line and 0 with a zero count when the conversion is off (established).

Array of 2 registers, stride 8.

### Register `video_v`

Registers 10 and 11, vertical timing. Output: blank lines at the top in bits 9:0, active lines in bits 19:10, blank lines at the bottom in bits 29:20 (6, 254, 2 and 7, 253, 3 for the two 525-line fields; 22, 288, 2 and 23, 288, 2 for 625-line). Input: capture start line in bits 9:0, end line in bits 19:10, start-of-field line in bits 29:20.

Array of 2 registers, stride 8.

### Register `video_win`

Registers 12 and 13. Output: horizontal place in bits 9:0, vertical place in bits 19:10, horizontal size in bits 29:20, square or non-square filter select in bits 31:30. Input: horizontal scale in bits 7:0 and vertical scale in bits 15:8, each 256 times destination over source size (1 to 255, so reduction only; established, from the library's scale routine and the diagnostic's reference box filter).

Array of 2 registers, stride 8.

### Register `video_fmt`

Registers 14 and 15, pixel format. Output: format in bits 3:0, notch filter bit 4, clamp-and-expand in bits 7:5, ten-bit byte order in bits 8 and up. Input: pixel alpha in bits 7:0, format in bits 11:8, dither bit 12, ten-bit byte order bit 13. The format numbers are the library's enumeration: bytes per pixel 4, 4, 4, 2, 2, 2, 4, 4, 4, 1, 2 for formats 0 to 10. Format 0 is 8-bit RGBA in memory order, 2 is 8-bit BGRA, 4 is 8-bit 4:2:2 in the byte order Cb, Y, Cr, Y and 7 is the same at ten bits in sixteen-bit words; 9 and 10 are one component at 8 and 16-bit width, 3 a packed 16-bit RGB; 5 and 6 are families only (inferred), and 1 and 8 are unknown; the table and its grades are on the video page.

Array of 2 registers, stride 8.

### Register `video_genlock_delay`

Genlock delay of an output channel; the driver writes it from the genlock-delay request and from the output control record. The library supplies the panel's delay (CCIR clock cycles) minus 10 when the output locks to the reference input and minus 15 for any other source (established).

### Register `video_sync_cfg`

Global sync and genlock routing word, reached only through the first window (0xf8000000, mapped 0x90 bytes). The driver writes 0xe79 at load and thereafter read-modify-writes groups of bits: each group has a valid bit, a precision bit, an error-correction bit and a source select, for the two outputs' timing, the audio engine's two sync sources, the graphics back end and a fifth sync output; bit 30 drives the general-purpose output. Layout and the unread source numbering are on the video page. Only the first window decodes it (inferred from the mapping).

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AUDIO_DMA_CHANNELS` | 0x7 | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Number of DMA channel register sets. The NT audio driver carries a seven-entry table, indexed by channel, of the register offsets of each set: each set repeats comm1_base, comm1_ctl and comm1_cfg at a 12-byte stride and each time-stamp and counter pair repeats audio1_ust and audio1_msc at an 8-byte stride (the table is listed in the Lithium page). The driver uses entries 0 (input) and 1 (output), matching Linux. That channels 2 to 6 exist in hardware is inferred from the table alone. |
| `AUDIO_PAGE1` | 0xff00f000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Second audio page; one undocumented word far into the page: the NT driver writes the silence sample there before DMA starts, Linux zeroes it when output stops (see the device page). |
| `AUDIO_PAGE2` | 0xff010000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Third audio page; two undocumented words (copies of the DMA pointers) are zeroed when output starts (NT driver) or stops (Linux) (see the device page). |
| `AUDIO_PHYS` | 0xff001000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Physical base of the audio engine's first register page. |
| `BRIDGE_A_PCI_MEM_PHYS` | 0xf0000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Processor physical address of bridge A's 64 MiB PCI memory window, which appears at PCI address 0x80000000 (established from the PROM 1.0006 mapping that pairs this address with bridge A; PROM 1.1005 maps the same; the HAL's initial bridge records carry a PCI-to-processor offset that agrees, though the layout of those records is inferred). |
| `BRIDGE_B_PCI_MEM_PHYS` | 0xf4000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Processor physical address of bridge B's 64 MiB PCI memory window, at PCI address 0x80000000 (PROM 1.0006 mapping; the HAL's record offset agrees). |
| `BRIDGE_WINDOW_MAP_SIZE` | 0x1000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Bytes of each bridge window the HAL and the PROM map (4 KiB; Linux maps one page, the USB driver 0x70 bytes). The extent the hardware decodes is unknown. |
| `BUILD_STAMP_GENERATION_5` | 0x366c3dfb | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Value of build_stamp that the PROM maps to Lithium generation 5; the same value appears as the Serial I/O revision in the hardware export of one running machine (established). PROM 1.1005 and 1.0006 compare it, whole functions. |
| `CFG_ENABLE` | 0x80000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Bit 31 of cfg_addr, set in every configuration address the HAL and the PROM write. |
| `DEVICE_ID` | 0x1002 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | PCI device id read from both bridges. Same evidence as the vendor id: the PROM compares the dword 0x100210a9 at bridge A's window (PROM 1.0006), and Linux reads it. |
| `DMA_CHUNK` | 0x20 | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Bytes the audio DMA moves per pointer step. |
| `DMA_LIMIT` | 0x80000000 | unknown | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | A bus-master address limit used by one emulator model. No firmware, driver or document read here states what address range a bridge's masters reach, so the value is unknown. |
| `PCI_A_PHYS` | 0xfc000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Physical window of bridge A, the one with the Ethernet device. |
| `PCI_B_PHYS` | 0xfd000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Physical window of bridge B, the one with the PIIX4. |
| `PCI_IO_SIZE` | 0x10000 | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Combined size of the two bridges' PCI I/O ranges, 64 KiB, from the HAL's per-bridge range records (layout inferred) and the hardware export of one running machine (established). |
| `PCI_IO_SPLIT` | 0x8000 | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | First I/O port of bridge A's range; bridge B takes the ports below it (HAL records, layout inferred; the hardware export shows the same split, established). Whether it is a decode or only a resource assignment is unknown; the PROM assigns I/O bases of its own. |
| `PCI_MEM_BUS_BASE` | 0x80000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | PCI-side address of the start of both bridges' memory windows. |
| `PCI_MEM_SIZE` | 0x4000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Size of each bridge's PCI memory window, 64 MiB (HAL records; PROM mapping). |
| `STAMP_PHYS` | 0xff01c000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Physical base of the one-page Lithium-side block whose second word is build_stamp. The PROM maps it, and also reads that word through its mapping of the four-page table window, past the end of that mapping. |
| `STATUS_MASTER_ABORT` | 0x2000 | inferred | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Bit 13 of bridge_status, the value the HAL stores after every configuration access. That it is the received-master-abort bit that clears on a written one is the standard header's rule and is inferred here. |
| `TABLE_WINDOW_PHYS` | 0xff018000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Physical base of a four-page window the PROM fills with a 256-dword table (117 dwords written) on generation 5 when the stamp is at most 0x36ffd62f. The role of the window is unknown. |
| `TABLE_WINDOW_SIZE` | 0x4000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Size of the table window, four pages, as the PROM maps it. |
| `VENDOR_ID` | 0x10a9 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | PCI vendor id read from both bridges (SGI). The PROM's bridge set-up compares the dword read at bridge A's window with 0x100210a9 (PROM 1.0006; 1.1005 drops the message), and Linux reads the same value; no Windows binary reads it. |
| `VIDEO_IN1_PHYS` | 0xfa000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | First video input channel window (sgilivideoin1). |
| `VIDEO_IN2_PHYS` | 0xfb000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Second video input channel window (sgilivideoin2). |
| `VIDEO_IRQ_OUT1` | 0x10 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Internal-bus level the video driver asks the HAL for, for output channel 1; output 2 is 17, input 1 is 18 and input 2 is 19 (the Cobalt entries Linux names). |
| `VIDEO_OUT1_PHYS` | 0xf8000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Physical base of the first video output channel window (0x80 bytes mapped per channel; 0x90 for the first window, which also holds video_sync_cfg). The device name is sgilivideoout1. |
| `VIDEO_OUT2_PHYS` | 0xf9000000 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Second video output channel window (sgilivideoout2). |
| `VIDEO_SYNC_CFG_LOAD` | 0xe79 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Value the video driver writes to video_sync_cfg once all four channels exist. |
| `VIDEO_WINDOW_MAP_SIZE` | 0x80 | established | SGI NT 4.0 HAL halborg.dll 1.3, sgisound.sys 5.2.2 and sgiust.sys 5.2.2 (see devices/lithium/README.md); Linux visws code: include/asm-i386/lithium.h (2.2), include/asm-i386/mach-visws/lithium.h (2.6.20), arch/x86/include/asm/visws/lithium.h and arch/x86/kernel/visws_quirks.c (2.6.33), sound driver of 2.6.33 | Bytes of each video channel window the driver maps. |

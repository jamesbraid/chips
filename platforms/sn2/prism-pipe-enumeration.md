# Silicon Graphics Prism: what one graphics pipe must look like to the PROM, the EFI and Linux

The enumeration contract for one pipe: where it sits, how many PCI functions it has, their class codes and IDs, the AGP capability the PROM checks, the BARs and the expansion ROM, and the bus number it gets. It extends [the scoping note](prism-graphics.md) and reuses [the TIO PROM access page](../../devices/tio/prom-access-shub1.md) and [the EFI VGA page](../../software/firmware/snprom/efi-vga.md) instead of repeating them.

**Grades.** *established*: read in the shipped PROM image (`shub1snprom.bin`, snprom 10.54, SAL 5.04, sha256 `51ccf9ad830b85ee6c88d6d73d2512322a86454e63db51c57454679283a34617`), a public source file or a published document. *established*: what public driver or firmware code needs, never a silicon fact. *inferred*: reasoned, reason given. *unknown*: not settled, with the route. *established* would mean a real-hardware capture held in the Library; none is held, so it is not used. Addresses `0xffNNNNNN` are machine addresses in SAL_B. Sources: that image (expanded and listed with `ia64-linux-gnu-objdump`), Linux `linux-sn2` at `master-epic-sn2` `641358e48ce9` (the same files as the ISO's `eb5ca12536d3` for `sgi-agp.c`, `tioca_provider.c` and `pci.c`), Linux `db2ddb871435` (`radeon`), the PCI ID list snapshot of 2026-10-01, the Prism guides cited on [the scoping note](prism-graphics.md). Nothing was run and no hardware was read.

## Summary

| Item | Contract | Rating |
|---|---|---|
| Bridge | A TIOCA (widget part `0xe020`, manufacturer `0x24`), found as a corelet of a TIO. The PROM tests TIO corelets 0 to 2 (4-byte read of offset 0, part in bits 27:12) and accepts a TIOCA on any of them; the TIO's L1 slot letter must be `l`, `^` or `b` | established |
| Which corelet a Prism pipe uses | no source says | unknown |
| Bus numbering | segment mode by default: the segment is `16 * module + T` and the bus is 0, with `T` 5 or 6 for slot letter `l` (slab 1 or 2) and 7 or 11 for `^` or `b` ([section 1](#1-the-bus-number-and-the-device-slot)) | established formula; the XG2N letter `b` and the Deskside letter `l` inferred |
| Device slot | one device number: the pipe is `segment:00:00.f` | established |
| Functions | the PROM probes function 0, and functions 1 to 7 only when function 0 reports a multifunction header. The pipe is two functions, `.0` and `.1` | established for the probe; inferred for "two" (2019 log, SGI guide sample) |
| Function 0 class | `0x030000` (VGA-compatible controller). Three consumers require exactly this: SAL `0x5d`, `PciVgaMiniPort` and `sgi-agp`; the PROM's own VGA logic too | established |
| Function 1 class | a display-controller class (the SGI guide names it "Display controller"); the sub-class is not tested by any code read. Not claimed by the VGA drivers or `sgi-agp` | class `0x03` inferred, sub-class unknown |
| IDs | `1002:4e4b` (R350 GL, FireGL X2 AGP Pro) and `1002:4a4d` (R420 GL, FireGL X3-256); secondary functions `4e6b` (by pattern) and `4a6d` (established) | list and driver table established; which board carries which, and the `4e6b` secondary, inferred; `4a6d` observed |
| AGP capability | capability id 2 on function 0 with status bit 3 (AGP 3.0 mode) and bit 1 (8x) both set; otherwise the bus stays in PCI mode | established |
| BARs | sized and placed by the PROM from fixed pools; none are hard-wired | established |
| Expansion ROM BAR | sized and placed by the PROM; copied (not executed) by the EFI; executed by SAL_B for a VGA function | established |
| Command register | `7` written (I/O, memory, bus master) when every BAR fits | established |

## 1. The bus number and the device slot

**Where the numbers come from.** `ca_pci_bus_map_create` (`0xffb2a620`) is called from `pci_bus_mapping` (`0xffb2aff0`) for each TIOCA. With `module` the first-seen index of the module times 16 (`0xffb6a690`; 0 on a single module) and `slab` the TIO's slab number (`0xffa119c0`), the value is `module + lookup(letter, 2, slab)` (lookup at `0xffb6adb0`):

| Slot letter | Source | Value for slab 0, 1, 2 |
|---|---|---|
| `l` (108) | 4-row table at `0xffc2b7e4` (words `0 0 0 0 | 3 4 5 0 | 2 1 6 0`), index `slab * 4 + 2`; a slab above 2 gives 0 | 0, **5**, **6** |
| `^` (94) | row in the table at `0xffc2b2d8` (17 words per row, letter first), word 3 of the row, plus `slab * 4` | 3, **7**, **11** |
| `b` (98) | same table, same word | 3, **7**, **11** |

The table was read in full (19 rows); the rows for `^` and `b` carry `2 1 3 ...` after the letter and only the third entry is used. This extends [TIO PROM access](../../devices/tio/prom-access-shub1.md#5-the-bus-record-behind-sal-0x0200_0056-sn_sal_ioif_get_pcibus_info), which gave the `l` values. With the PROM's default segment mode ([section 7.6 there](../../devices/tio/prom-access-shub1.md#76-segment-mode-or-bus-mode-established-mechanism-one-hop-not-traced)) the value is the **segment** and the bus is 0; in bus mode the value is the bus and the segment is 0.

**What that says about the Prism.** The 2019 public boot log's `0006:00:00.0` and `.1` is segment 6, bus 0: it equals the `l`, slab 2 value for a single module, and no `^` or `b` slot gives 6 (7, 11, 23 and 27 are the nearest). So the log fits slot letter `l`, slab 2, module 0 (inferred: the log names no letter or slab, and its SAL 4.65 numbering was not read). Module 0 means the pipe's TIO is in the first module, so this is a one-node machine and not an XG2N behind a base module. The SGI guide's `lspci` sample prints the pipes at `11:01.x` and `12:01.x` (bus 17 and 18, device 1). No value above produces 17 or 18 in either mode (`l` with module 1 gives 21 and 22), and the sample has `(rev xx)`: it is a documentation sample, not a capture, and is not evidence for the numbering (inferred).

**Which letter the L1 reports** (inferred). The two Prism shapes differ.

- **XG2N graphics module: `b` (98, `GAbrick`).** The guide 007-4751-001, p.18, prints `gfxtopology -v` for a base module and two XG2Ns with pipes at PCI 23, 27, 39 and 43: `16 * module + 7` and `+ 11` for modules 1 and 2. `b` or `^` give these and `l` would give 21, 22, 37 and 38. A [captured Prism](prism.md#read-on-a-real-prism) names its graphics brick `001b02`, with buses `0017` and `001b`. The L1 gives `B` to a board whose record begins `TIO_AGP_RISER` (sysco `software/firmware/l1/arm-brick-identity-1.62.1.md`; established as code, the XG2N carrying that record inferred).
- **Deskside: `l` (108, `DORADO`).** The L1 gives `L` to `WSINT2_TIOAGP` (same page), and the one-node 2019 log above fits it.

One module's node and TIOs can print different letters: the PROM turns `b` and `l` into `c` for slab 0, so an XG2N is node `001c02` and TIOs `001b02#1` and `#2` ([L1 requests](../../software/firmware/snprom/l1-requests.md#3-0x0003-rack-bay-type)). The SHub 2 PROM 1.54 (`shub2snprom.bin`, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`) has the same fold (SAL runtime `sysctl_moduleid_get`, `0x55030`) and the same bus values (lookup `0xff58f3e0`, rows at `0xff6510f4` and `0xff650ed4`; established).

**One device per bus.** The PROM reaches config space at `window | 0x101_0000 | function << 8 | register`: there is no device-number field, so the TIOCA's PCI bus carries a single device, device 0, and the pipe is `segment:00:00.function` (established: `0xffb7b520`, `ca_discover` `0xffaf23f0`; the earlier note's "device 01" in the guide and `0a` in `gfxtopology` are other notations or other samples, [scoping note](prism-graphics.md#1-what-the-hardware-is-and-how-it-attaches)).

## 2. The two functions

`tioca_pci_init` (`0xffb7a680`) takes function 0 first. A vendor ID of `0xffff` ends the scan with nothing found; 0 prints "bogus vendor id" and dumps the TIOCA's registers. Functions 1 to 7 are probed only when function 0's header type has bit 7 set, otherwise one pass is made ([TIO PROM access](../../devices/tio/prom-access-shub1.md#4-tioca-set-up-by-the-prom-register-by-register-established-roles-from-the-kernel-header) records this; the header-type bit 7 test was seen at `0xffb7a8d6` to `0xffb7a8e0`, the loop branch was not re-read). Each function that answers gets its own device record, BAR set and command register write. After function 0's vendor and device IDs are read by `ca_discover`, the PROM stores them in a type-53 VGA klconfig record ([klconfig](klconfig.md)).

**Consumers and what each requires of function 0:**

| Consumer | Requires | Source |
|---|---|---|
| PROM `0xffb3e6a0` (class test used by SAL `0x5d`, the VGA flag in `tioca_pci_init`, the ROM execution) | class bytes `0x0b`, `0x0a`, `0x09` = `3`, `0`, `0` | established |
| `tioca_pci_init` after the BARs | for such a function sets a VGA flag in the record (`+616` = 1, `+618` = 3) and the command register `7`, status 0 | established |
| EFI `PciVgaMiniPortDriverBindingSupported` | the same class code and command bits 1:0 set | established |
| Linux `agp_sgi_init` (`sgi-agp.c`) and `tioca_fastwrite_enable` | `pdev->class == PCI_CLASS_DISPLAY_VGA << 8` (`0x030000`) **and** an AGP capability; every other function on the bus is skipped | established (source) |
| Linux `radeon` | PCI ID table match; AGP mode if the function has the AGP capability (`radeon_kms.c:123`) | established (source) |

**Function 1.** No code read tests it beyond the generic enumeration and the BAR set-up. The SGI guide's `lspci` sample calls it "Radeon R350 [FireGL X2] (Secondary)" in the display-controller group, and the 2019 log shows a second function with its own 128 MB BAR 0, so the secondary is a display-class function that mirrors the primary's frame-buffer BAR (inferred). Its class code is therefore `0x03xxxx` with a sub-class other than 0 (inferred); the conventional value for this ATI pair, `0x038000`, is not in any source held (unknown). Whether it carries an AGP capability is unknown; any function with capability id 2 reaches `tioca_agp_func_init`, and Linux uses only the class `0x030000` function with one (inferred).

## 3. IDs

- `1002:4e4b` is "R350 GL [FireGL X2 AGP Pro]" and `1002:4a4d` is "R420 GL [FireGL X3-256]" in the PCI ID list; Linux maps them to `CHIP_R350` and `CHIP_R420 | RADEON_NEW_MEMMAP` (`drm_pciids.h`); the fglrx 8.12.1 chip table pairs "FireGL X2-256/X2-256t" with `4E4B` and "FireGL X3-256" with `4A4D` (read in [the Prism open questions](../../questions/prism-open.md)). **Which of these a given Prism board reports** is inferred: the X2PRO-256 and X3-256 board names come from the Prism guides, the chip IDs from names. A community commit message states a Prism with two FireGL X3 cards ("Tested on a Prism with two FireGL X3 cards", linux-sn2 `641358e48ce9`): third-party text, inferred at best.
- **Secondary IDs.** The list has no row for a FireGL X2 or X3 secondary. Every listed pair of this family differs by 0x20 (`4e47/4e67`, `4e48/4e68`, `4e49/4e69`, `4e4a/4e6a`, `4a50/4a70`), so the secondaries would be `1002:4e6b` and `1002:4a6d`. `4e6b` is **inferred** from five pairs; no real FireGL X2 secondary is held. `1002:4a6d` is **established**: a published six-pipe Prism `lspci` listing shows each `R420 JM [FireGL X3]` (rev 80) with a second function `1002:4a6d` of class `0x038000` (the voyager repository's `software/linux-sn2/r420-delta.md`). Subsystem IDs: unknown.
- The PROM never tests vendor or device; it prints them and stores function 0's in the klconfig record (established).

## 4. The AGP capability the PROM checks

`tioca_agp_func_init` (`0xffb7b250`; the caller tests capability id 2 at `0xffb7ae16` before the call at `0xffb7af6c`; the capability pointer is saved at record `+632`, the caller at `0xffb7af6c`) runs when the function has capability id 2. It reads the revision byte at capability `+2` and the status dword at `+4`, prints "Found AGP capability: rev %d.%d status %#x" (major in bits 7:4, minor in 3:0), and then gates:

- **Gate (established).** `status & 0xa` must equal `0xa` (`0xffb7b350`, `cmp4.eq 10` at `0xffb7b366`): bit 3 (AGP 3.0 mode) **and** bit 1 (8x transfers) of AGP STATUS. Otherwise it prints "Function is not AGP 3.0 and 8x capable, running bus in PCI mode" and returns without touching the TIOCA or the card. The revision byte is printed but not tested.
- **Calibration.** `control1` := `(control1 & ~0x3c0) | (cal << 7)`, with `cal` = status bits 12:10 (a value of 7 becomes 0); bit 6 (FW enable) is cleared in the same write (established).
- **AGP command.** The PROM writes `0x7d006322` to capability `+8` (`st4.rel`, `0xffb7b496`). In Linux's bit names that is: request queue depth `0x7d` (125 outstanding, printed as "[126 requests]"), `ARQSZ` 3 (printed as 128 bytes), calibration cycle 0, `SBA` set, `AGP_ENABLE` set, 64-bit addressing (bit 5) set, data rate bit 1 (8x), `FW` clear. It does not read the card's own request-queue limit before writing (established); the card's limit is unknown.
- **Isochronous.** If status bit 17 is set, the PROM prints "Card supports Isochronous transfers but CA doesn't. Disabling" and writes a 16-bit 0 at capability `+0x20` (`0xffb7b4f0` to `0xffb7b510`).
- The messages "Setting Async Request size to 3 [128 bytes]" and "Setting Request Queue to 125 [126 requests]" are print arguments; no separate register write for them exists in this routine (established).

A community commit says that on a Prism "firmware enables AGP" and Linux then only logs and adjusts fast-write ([sgi-agp](../../devices/tioca/gart-and-agp.md#3-sgi-agp-and-the-bridge-mode)): third-party, but consistent with the code above (inferred). **What a model must report**: capability id 2 reachable from the capability list (status bit 4, pointer at `0x34`), status with bits 3 and 1 set; bit 5 (64-bit), bit 9 (SBA) and a request-queue depth are what Linux reads next. Which bits R350 and R420 really report is unknown.

## 5. The BARs

The PROM does not know the card's layout; it sizes what the card reports (write `0xffffffff`, read the mask) and places it from first-fit pools (memory `0xc0000` size `0x40000` for BARs that ask for "below 1 MB", memory `0x100000` size `0xfff00000`, I/O `0x1000` size `0xefff`; `tioca_pci_init` messages "bar %d size %#x type IO / MEM 64BIT PREFETCH <1MB", "assigned pci addr range %#08x-%#08x", "No PCI space available."). A 64-bit BAR takes two slots. When every BAR fits, command := 7 and status := 0 (`0xffb7ae56`, `0xffb7ae60`); a BAR that does not fit prints the message and the function is left with its command register unchanged (inferred from the branch around `0xffb7ae40`: the writes are predicated on the no-failure flag).

What the pipe's BARs are, with grades:

| BAR | Type | Size | Source |
|---|---|---|---|
| 0 | prefetchable memory, the video-memory aperture; Linux `radeon` takes `aper_base` from it | 128 MB per function in the 2019 log (`0x08000000` and `0x10000000`, two functions) | log established as posted; the R350 and R420 sizes of the board are unknown (an X3-256 has 256 MB of video memory, a commit reports `CONFIG_MEMSIZE` `0x10000000`, which does not say the BAR is 256 MB) |
| 1 | I/O | `radeon` takes the first I/O resource (`radeon_device.c:1409`), a commit says that on a Prism this is BAR 1 | established; size unknown |
| 2 | memory, the register window | `radeon` maps BAR 2 for chips before Bonaire (`radeon_device.c:1399`) | established; 64 KB is the usual size, not stated in any source held |
| expansion ROM | memory | probed by the PROM and by the EFI | [section 6](#6-the-expansion-rom-bar) |

First-fit placement from a pool starting at `0x100000` puts a 128 MB BAR at `0x08000000` (128 MB alignment) and the next at `0x10000000`, which matches the log. The smaller BARs of the same functions would sit lower (`0x100000` upward for memory, `0x1000` upward for I/O); the log does not print them, so those addresses are **inferred** only. A 256 MB BAR 0 would land at `0x10000000`, then `0x20000000`.

## 6. The expansion ROM BAR

- **PROM.** `tioca_pci_init` sizes the expansion ROM BAR (config `0x30`) after the ordinary BARs and places it in the same pools: "Expansion ROM raw value %#x", "Expansion ROM size %#x pci addr range %#08x-%#08x", "No PCI space available for ROM BAR." It sets a flag byte at record `+0x20c` when the ROM placed. The set-up routine that runs the ROM later tests the record word at `+0x200` (presumably the size; the store was not traced). For a class `0x030000` function with a ROM it then maps, shadows and runs it through the x86 emulator unless `NoBiosEmu` is set ([VGA page](../../software/firmware/snprom/efi-vga.md#5-option-rom-and-the-x86-bios-emulator)). The ROM-enable bit handling in the sizing routine (`0xffb7a390`) was not decoded.
- **EFI.** `AltixPciDeviceInit` writes `0xfffffffe` to the ROM BAR and reads it back for the size, then copies the ROM into pool memory and publishes it as the PCI I/O `RomImage`; it does not execute it.
- **Linux.** `radeon_get_bios` reads the video BIOS through `pci_map_rom` (`radeon_bios.c:87`) among other sources. `r420_init` continues after a failed read for a non-AVIVO chip, then runs `radeon_combios_init` or the ATOM init, which need the BIOS tables (not read for the failure case). So whether `radeon` can drive a function without a readable ROM is unknown ([prism-linux-mmio](../../software/linux/prism-linux-mmio.md) has the ROM-mapping requirement).
- **Whether the boards have a ROM** is unknown. No ROM image, flash package or board photograph is held.

## Still unknown, and what would settle it

| Unknown | Route |
|---|---|
| Which TIO corelet (0 to 2) a pipe's TIOCA sits behind, and the TIOCAs per XG2N | a Prism boot log with the PROM's "corelet_discover" lines, or the klconfig builder for the XG2N lboard |
| A direct reading of a Prism's letter (`b` and `l` above are inferred) | an L1 `config` capture, or an XG2N's or Deskside's board record |
| Real vendor, device, revision, subsystem and class codes of both functions | an `lspci -nn` or `lspci -x` from a Prism, or a boot log that prints them |
| BAR count and sizes of the R350 and R420 boards | the same `lspci -v` capture, or AMD's R3xx and R4xx programming guides if held |
| What AGP STATUS the cards report (request-queue limit, bits 5, 9, 17) | the PROM prints it ("Found AGP capability ... status %#x"): a serial capture of the PROM's console at set-up |
| Whether the boards carry an option ROM, and its size | a ROM image or a ProPack flash package |
| The ROM-enable handling in the PROM's sizing routine and what the BIOS emulator rewrites in the BARs | decode `0xffb7a390` and the emulator's `biosemu_post_vbios` loop at `0x3540` |

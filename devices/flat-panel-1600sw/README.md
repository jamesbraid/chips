# SGI 1600SW flat-panel adapter board (O2)

Also known as: 1600SW, SGI 1600SW flat panel adapter, "1600SW Flat Panel adapter board" (the `hinv` text), 7of9 / "7OF9" (internal board name), the O2 flat-panel option, `Flatpanel_1600SW` (the video format option name), panel type `0x84`. The deep behaviour (probe, timing records, what depends on the result) is on [the 1600SW page of the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md); this page keeps the adapter's own summary.

The 1600SW adapter is the O2's optional flat-panel board, reached through the flat-panel I2C bus of the GBE graphics chip; this page collects what the repository establishes about how software finds it and the open points about its parts.

Labels as in [AGENTS.md](../../AGENTS.md). Nothing here was read from a running machine. The identification and register-polarity facts live on the pages linked below and are not repeated.

## What is established elsewhere

- The bus: GBE register `I2CFP` (offset `0x10`) carries the flat-panel bus, bit 0 the data line and bit 1 the clock line, both open drain ([GBE page](../gbe/README.md); the polarity the PROM uses and a conflict with the specification's reset state are on [the O2 PROM video i2c page](../../software/firmware/ip32/prom-firmware-video-i2c.md)).
- Detection by the O2 PROM 4.18: one byte read from an expander at I2C address `0x70` (address byte `0x71`); the top three bits are the panel id, 2 or 3 a Mitsubishi Corona panel, 4 the "ichiban" panel, 5 the "7of9" panel (established, same page). The X server calls id 4 the Presenter 1280 adapter and ids 2 and 3 the Presenter 1024 adapter, loading only `Presenter_1280` or `Presenter_1024` video formats for them (established, [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#what-else-depends-on-it)). A second one-byte read at address byte `0x7f` reports whether a device at `0x7e` answers.
- The name: 7OF9 is the codename of the 1600SW flat panel and its O2 adapter board in shipped IRIX and IDE binaries ([codename list](../../references/sgi-codenames.md)). The product name in the inventory text is "1600SW Flat Panel adapter board" (`hinv` text, with the inventory types `INV_7of9_BOARD` and `INV_7of9_PANEL` in the shipped `sys/invent.h`; established, strings of `hinv`, `ide.IP32`, `crime.a` and `crm.so` per [the crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md)). This repository holds no binaries; the strings are read on the crime repository page.
- The PROM's panel-control code drives the expander at `0x70` and a register chip at address `0x82` (brightness steps, four registers); what those two parts are is **unknown** (same page, Part 1, panel control).

## The backlight part (inferred)

The adapter's backlight potentiometer is identified as an X9221 (the X9221A datasheet, document FN8163, revision 2.00, 15 pages), from the 8-bit I2C address `0x50` and the transfers with no data bytes that the kernel's backlight routine makes (`i2cfp_DMI2_BkltFuncs`, [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md)). The part number rests on that match to the datasheet's slave-byte and instruction-byte formats; no shipped file or manual names the part. **Inferred.** The datasheet was re-read for this page (pp. 3, 4, 6 and 7): its slave byte is `0101` followed by the four address inputs (Figure 1, p. 3; there is no read/write bit in it), so the byte `0x50` is address inputs zero; and the three instruction bytes the driver sends (`0x81`, `0x10`, `0x11`) are valid two-byte global-transfer instructions with no data byte (below). IRIX addresses `0x70` and `0x50`; the PROM addresses `0x70` and `0x82` and never `0x50`. Whether the part at `0x50` and the register chip at `0x82` are two parts of one board, or belong to two board revisions or panel types, is **unknown**; a board photograph or parts list would settle it.

## Register map

The emulator's manual page `1600sw-flat-panel-adapter.rst` rates every fact the model implements; this page and [the crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md) are its evidence.

The adapter has no register map of its own that any software reads beyond three I2C devices on the GBE flat-panel bus (bus registers on [the GBE page](../gbe/README.md)):

| 8-bit address | Part | What software does |
|---|---|---|
| `0x70` (read byte `0x71`) | expander or port; unidentified | read one byte: bits 7:5 are the panel id, `101` for the 1600SW whatever software wrote there (software writes ones, except in the power switch, which writes back what it read); write bit 2 to switch the panel on or off, the other bits written back as read |
| `0x50` | backlight potentiometer, inferred X9221A | three transfers with no data byte (below) |
| `0x82` | register chip, registers 0 to 3 and 8 | driven by the PROM's panel-control code only (identity unknown, below); no IRIX routine addresses it |

The probe, panel-type table, power bit and EDID read are in [the crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#how-the-guest-detects-it) (established: IRIX 6.5.30 kernel and O2 PROM 4.18). An optional EEPROM at `0xa0` holds the panel's EDID; no shipped software compares its content.

Who reads what (established): the backlight part at `0x50` is only written. IRIX's three backlight transfers (`0x81`, `0x10`, `0x11`, sent by the panel power-on routine) and the further `0x10` transfer that `crime_earlyinit` sends at start-up (two call sites, `0x52e0` and `0x5324` in `crime.a(crime.o)`, read for this page) all use the write address byte `0x50` with no data byte, and the PROM's panel-control code on the O2 never addresses `0x50` at all, only `0x70` and `0x82`. So no shipped software is known to read the part back. What the part returns on a read is unknown; the emulator model returns `0xff`, listed among the model approximations in the cold read below. The `0x82` chip is not identified: the PROM writes `0xf6` to registers 0 to 3 and `0xce` to register 8 at start-up and then rewrites those registers from a command interface that nothing in the PROM calls ([the PROM i2c page](../../software/firmware/ip32/prom-firmware-video-i2c.md)); no held document names a part at 7-bit address `0x41`, and a board photograph or schematic would settle it. The other bits of the `0x70` expander are unknown (see Not settled). The PROM's brightness code writes the expander with `0xe7` (panel on), then pulses `0xe6 0xe4 0xe6 0xe7` per brightness step (bit 3 added when its mode line is on; the mirror steps use `0xe2 0xe0`, inferred because the PROM page did not re-read that routine), so the PROM treats bits 1:0 as a stepped control; IRIX changes only bit 2 and, in two helpers (`i2cfp_DMI2_EnableSequel` clears it, `i2cfp_DMI2_DisableSequel` sets it; purpose not decoded), bit 3 (established: [the PROM i2c page](../../software/firmware/ip32/prom-firmware-video-i2c.md) for the PROM, the crime page for IRIX).

## Reset values

Unknown: no document held states the state of the expander byte's low bits after power-up, and software never reads them before writing (the power switch is a read-modify-write, which does read bit 2 first). Would be settled by a read of the port before first write on a real adapter. The emulator model clears the five latched bits at reset (expander port bits 4:0), a choice with no hardware basis (approximation; the emulator's manual page rates it the same way). The X9221A, if that is the part, loads its wiper from data register 0 at power-up (datasheet p. 7), which is the backlight's reset state.

## Bring-up sequence

Established (PROM 4.18 and IRIX 6.5.30, see the crime page and the PROM pages): idle the bus (a STOP and a read, then up to 26 more pairs until both lines read 0, 27 in all, the same in IRIX and the PROM: `crime_i2cFpProbe`, `crime.a(crime_i2c.o)` `.text` `0x14ec` to `0x1550`, and PROM 4.18 `0x8101040c` to `0x81010460`; the PROM page's 26 counts only the repeats), read the id byte at `0x71`, on id 5 treat the panel as a 1600SW, and switch it on by setting bit 2 at `0x70`. The PROM's display set-up does this for a 1600SW by read-modify-write; its display-on entry point instead runs the start-up routine, which writes `0xe7` there and then writes the register chip at `0x82` ([PROM GBE page](../../software/firmware/ip32/prom-firmware-gbe.md)). IRIX re-reads the port until bit 2 reads back set, then sends the backlight transfers `0x81`, `0x10`, waits 200 ms and sends `0x11`; the PROM never sends the backlight transfers. A dual-channel display option answering at `0x7e` hides the panel.

## Interrupts

Not applicable: the adapter raises no interrupt; software finds it by polling a bus read at attach and by a timed re-probe (3000 ticks) until a panel answers; a panel found by the re-probe is recorded but not switched on, so only a panel present at boot is supported (inferred from the conditions the re-probe tests, crime page; not exercised, and the emulator's manual page rates it the same way).

## DMA and descriptor formats

Not applicable: the adapter is an I2C peripheral and a pass-through of the GBE pixel stream; it has no bus master. Pixel data come from GBE's video output (see [GBE](../gbe/README.md)).

## Byte order

Every transfer is a sequence of single bytes on a bit-serial bus, most significant bit first, so there is no byte order inside a byte (established, the bit-bang routines on [the O2 PROM video i2c page](../../software/firmware/ip32/prom-firmware-video-i2c.md#bus-and-registers-established)). A transfer to the backlight part is several bytes in a fixed order (slave byte, instruction byte, optional data byte, as in the X9221A datasheet and the section above), and that order is part of the part's protocol, not a byte-significance question. Multi-byte values do not occur on the adapter.

## Error behaviour

Established (crime page): a missing ACK on the address returns "no panel"; a bus that never idles records "no panel"; a failed backlight transfer makes the power-on routine return without a message. Unknown: what the adapter does on a write to bits of the `0x70` port other than bit 2; would be settled by a write and read-back on a real adapter. The PROM page lists the stale-stack read when no panel answers ([PROM GBE page](../../software/firmware/ip32/prom-firmware-gbe.md)).

## Timing and ordering

Established: after releasing SCL the software polls the clock line up to 61 times, 1 microsecond apart, then fails. IRIX repeats the acknowledge read after the ninth clock up to 101 times, 1 microsecond apart; the PROM's acknowledge wait reads up to 1001 times (PROM video i2c page, Common behaviour); the panel power-on waits 200 ms between backlight transfers. X9221A datasheet limits (data registers change in at most 10 ms, p. 7) apply if that is the part.

## Revision differences

Unknown: whether the adapter has revisions with different I2C parts; the 8-bit addresses `0x50` (IRIX guest) and `0x70` and `0x82` (PROM) come from different programs and are reconciled only as two parts of one board. Would be settled by a photograph of the board or the parts list.

## Software expectations

[What is established elsewhere](#what-is-established-elsewhere) and the probe on the crime page; the video format files named `1600x1024_48p`, `_50p` and `_60p` carry the option `Flatpanel_1600SW`.

## Pixel formats and arithmetic

Panel timing the guest programs: three formats, 1600 by 1024 active, 1900 by 1066 total at 97.2 or 101.3 MHz (48 and 50 Hz) and 1700 by 1066 at 108.7 MHz (60 Hz); the PROM uses the 50 Hz one. `FP_HDRV` `0x640` and `FP_VDRV` `0x1401` are written for a `0x84` panel. Table and registers: [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#timing-and-register-settings-for-the-panel). The panel link is 24-bit RGB (inferred from the two 24-bit LVDS transmitters visible in the Library photograph and from the owner's guide's 1600 by RGB by 1024 pixel format); the panel is a 17.3 inch 1600 by 1024 active-matrix LCD with an OpenLDI digital interface (SGI data sheet, "Silicon Graphics 1600SW Flat Panel Monitor", pp. 1 and 2, 1999; 24-bit colour with no dithering, p. 2). The owner's guide (007-3869-001, printed p. 20) gives no clock or sync figures. Unknown: the accepted pixel-clock range and sync polarity of the panel. The three shipped formats run it at 97.2, 101.3 and 108.7 MHz, public lists give 106.9 MHz and an SGI staff post 103.1 MHz; NetBSD's modeline and that post give negative syncs, the post saying it is "pretty sure" and speaking of another graphics card (a driver table and a post, not a datasheet). The IRIX formats therefore ask for 97.2 to 108.7 MHz (established); whether the panel accepts all of it is unknown. No document checked states the limits: the owner's guide (tables 3-1 to 3-3), the 1999 and German 2000 SGI data sheets (60 Hz at 1600 by 1024, no clock) and the O2 product guide give none. The `.vfo` state tables would not settle it: they belong to the format, and nothing on the O2 reads them ([crime GBE page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#format-file-state-tables)). The LCD module maker's datasheet, or a measurement on a real panel, would.

## Algorithms

The backlight transfers are the only computation: with the X9221A reading above, `0x81` is "global transfer of both wiper registers to data register 1", `0x10` "global transfer of data register 0 to both wipers" and `0x11` the same from data register 1 (datasheet p. 6, Table 1): the current wiper settings are saved in register 1, register 0 is loaded, the software waits 200 ms, and register 1 is loaded back. Why the driver does this is unknown; the datasheet gives the transfers, not their intent.

## Errata and driver workarounds

No erratum is published. Driver behaviour that works around the board: the 27-attempt bus-idle loop, the re-read until the power bit reads back set, and the hot-probe timer (established, crime page).

## Board wiring

The panel connector carries two 24-bit LVDS transmitters (Library photograph `o2_1600sw_fpa_back.jpg`, inferred); the flat-panel bus is GBE `I2CFP`, bit 0 data and bit 1 clock, a written 1 pulls the line low and a read returns 1 for a low line (see [the GBE page](../gbe/README.md) and the PROM i2c page). Unknown: the expander's other port bits and the adapter's connector pinout; would be settled by a board trace or the schematic.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the adapter has no interrupt; software polls and re-probes on a timer |
| DMA and descriptor formats | Not applicable: an I2C peripheral with no bus master; pixels arrive from GBE's output |
| byte order | [Byte order](#byte-order): bytes go most significant bit first; a backlight transfer is a fixed sequence of single bytes (slave, instruction, optional data) and no multi-byte value exists |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not settled

- The adapter's register map beyond the three addresses above, its reset state, and what each expander bit does.
- Whether the id byte's other values (0, 1, 6, 7) correspond to any shipped panel: the probe in IRIX and the PROM returns no panel for them (established, [crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#the-probe-crime_i2cfpprobe)), and no shipped format file or panel table names another panel. A real adapter or panel with such an id would settle it.
- Panel timing the guest programs for the 1600SW: the PROM's own panel timing registers (FP_HDRV, FP_VDRV and the data-enable edges, with the stale-stack read when no panel answers) are on [the PROM GBE page](../../software/firmware/ip32/prom-firmware-gbe.md); the kernel's built-in 50 Hz record (1900 by 1066 total, 101.27 MHz) and the 60 Hz format are on [the crime repository page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md#timing-and-register-settings-for-the-panel) (established). The `.vfo` state tables are undecoded and nothing on the O2 reads them.

## Sources

- O2 PROM 4.18, `firmware` segment, routines named on the linked pages.
- X9221A data sheet, document FN8163 revision 2.00, 15 pages (re-read for the backlight section).
- Silicon Graphics 1600SW Flat Panel Monitor datasheet, 1999 (part 2348), pages 1 and 2, in the Library.
- Silicon Graphics 1600SW Flat Panel Monitor Owner's Guide, document 007-3869-001, printed page 20 (electro-optical specifications), in the Library.

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 3 gaps fixed, 7 hardware-only, 8 model approximations listed below.

- Expander bits 4:0 are kept as written and read back; what writes to them do on the part is unknown.
- Expander bits 4:0 clear at reset; the port's reset state is unknown.
- The backlight part reads back 0xff; its read value is unknown.
- The backlight part is fitted by default and acknowledges every address and byte; whether an adapter carries it is unknown.
- Only id 5 answers; ids 2 to 4 give no panel, though the page names them.
- No EEPROM at 0xa0; whether an adapter has one is unknown.
- No device at 0x7e, so the dual-channel option is never present.
- Hot attach is refused; the page's hot-attach reading is inferred and not exercised.

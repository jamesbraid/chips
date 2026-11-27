# R3000 Indigo (IP12): what differs from the R4000 Indigo

The first-generation Indigo CPU board, an R3000A with an R3010 FPU and external caches. The same board design, minus the graphics slot and the Indigo-only parts, is the Personal IRIS 4D/30 and 4D/35
(with a VME bus instead of GIO option slots). IP12 is the board, 4D/3x and the R3000 Indigo are its products. Its memory and bus chip is the [PIC1](../../devices/pic1/README.md); there is no MC.
Everything else is the Indigo parts list, so this page links the reviewed R4000 Indigo pages ([IP20](../ip20/README.md)) and records only differences.

Provenance tags: **[binary]** a shipped binary read here (the PROM, the IRIX 5.3 R3000-board objects, its field diagnostic); **[public]** a published document or public driver (the HP-1 schematic, GIO
specification, NetBSD); **[source]** public IRIX source: none for this board (the public tree has no IP12 directory). The shipped IRIX 5.3 header `IP12.h` (a binary-side source, tagged [binary]) names most registers and bits; it is
read as a software expectation, as the R4000 pages read `IP20.h`. Grades follow [AGENTS.md](../../AGENTS.md). Where a statement rests on NetBSD alone it is **inferred**, because no IRIX source confirms it. Nothing was
measured on a board. Sources are identified (with hashes) on the PIC1 page.

## Which board

The PROM and kernel read one word at physical `0x1fbd0000` [binary]: bit 15 set means the Indigo (called `HP1` in the kernel's own function names, `is_hp1`), clear means a Personal IRIS; bits 14:12 are the board revision,
**without** the inversion the R4000 board needs (the R4000 board reads `(~word & 0x7000) >> 12`). The header names the bits `REV_HP1`, `REV_MASK` and says an Indigo of revision 6 or more is really a Hollywood Light (HPLC) and a Personal IRIS of revision 7 or more a 6U VME board (VIP12); the kernel's `is_hplc` and `is_vip12` do exactly that
(`kernel.o is_hp1 0x5b14`, `board_rev 0x5b3c`, `is_hplc 0x5b58`, `is_vip12 0x5b9c`). A VIP12 board has one more register at `0x1fbd0004` (VME master address nibble, location monitor, arbitration scheme, slave address
straps); the header warns that on any other board that address decodes like the id word. NetBSD's four names for the same split are the 4D/3x, the VME IP12 (6U), the Indigo (Hollywood) and Hollywood Light [public].
What an HPLC board lacks is **unknown**. **established** for the decode; the product names are the kernel's symbols and NetBSD's.

## The parts (HP-1 schematic 032-8044-003 revision C, 36 sheets) [public]

| Sheet | Part | Role |
|---|---|---|
| 3 | R3000A (U85), R3010 (U96) | CPU and FPU; the INT0 to INT5 inputs come from INT2 |
| 4 | three 8K x 20 SRAMs (U86, U87, U97) | external cache (size not stated on the sheet) |
| 6 | two DBG2 (U100, U101) | a cache parity debugger, "not stuffed" |
| 7 | five FCT373 latches | the read buffer between the GIO bus and the CPU |
| 8 | PIC1 (U76) | memory, GIO bus, parity, graphics DMA |
| 9 to 12 | address drivers; four SIMM sockets per bank, three banks | main memory |
| 13 | HPC1 (U63) | GIO connection to SCSI, Ethernet, printer, serial EEPROM, the peripheral bus |
| 14 | Ethernet | |
| 15 | SCSI, keyboard and mouse | |
| 16 | boot PROM U56 (16 bits wide, 17 address lines: 256 KiB), DP8572A real-time clock (U61) | on the HPC1's peripheral bus |
| 17, 18 | serial controllers and drivers | |
| 21 | INT2 (U53) | a gate array on the CPU board, wired to the HPC1's peripheral bus |
| 22 | graphics registers | latches that pass the graphics board's FIFO-full, vertical-retrace and interrupt lines to the bus |
| 23 to 28 | backplane connector (graphics board), option card connectors, reset and LEDs, GIO clocks, terminator | |
| 29 to 36 | audio analogue and digital I/O, DSP56001, an Actel A1020 gate array glue | |

The Indigo CPU board has two GIO option connectors and a backplane connector for the graphics board, as on the R4000 Indigo (GIO specification 2.13.1, [public]).

## Address map

All physical, 32 bits. kseg0 is `0x80000000` plus the address and kseg1 `0xa0000000` plus the address for anything below `0x20000000` (R3000).

| Physical range | Contents | Grade, tag |
|---|---|---|
| `0x00000000` upward | **Main memory**, contiguous from 0, banks placed largest first (see [PIC1](../../devices/pic1/README.md#memory-banks-and-sizing)). Not aliased at `0x08000000`: that alias is the MC's. The PROM's work area is `0x380000`-`0x3fffff`; the IRIX kernel loads at `0x80002000`, the restart block is at `0x80000400` and the diagnostics at `0x80080000` (the shipped `IP12addrs.h`; NetBSD agrees on `0x80002000`). | established [binary] |
| `0x10000000`-`0x1bffffff`, `0x1c000000`-`0x1cffffff`, `0x1d000000`-`0x1d10ffff`, `0x1e000000`-`0x1effffff`, `0x1df00000` | **VME windows, Personal IRIS only**, mapped by PIC1: A32 non-privileged (`0x10000000`, 192 MiB), A24 supervisor (`0x1c000000`, 16 MiB) and non-privileged (`0x1e000000`, 16 MiB), A16 supervisor (`0x1d000000`) and non-privileged (`0x1d100000`), 64 KiB each, interrupt acknowledge (`0x1df00000`) | established [binary]: shipped header; no Indigo code uses them |
| `0x1f000000`-`0x1f3fffff` | Graphics slot (4 MiB). Probes for the three families: the Entry (LG1) board's registers at `0x1f3f0000` (and `0x1f3f8000` for a second head), the Express (GR2) board at the slot base. | established [binary] for the LG1 and GR2 probe words and the GR2 `+0x6a07c` read, which are the same on IP12 and IP20; the IP12 LG1 table also lists `0x1f3e0000` and `0x1f3e8000` (see [Graphics probes against IP20](#graphics-probes-against-ip20)) |
| `0x1f400000`-`0x1f5fffff` | GIO option slot 0 (2 MiB) | established [public]: GIO specification 2.11.1, a section about the Indigo's PIC |
| `0x1f600000`-`0x1f7fffff` | GIO option slot 1 (2 MiB); `0x1f800000`-`0x1f9fffff` "reserved for future definition" | established [public], same section |
| `0x1f900000`, `0x1f980000`, `0x1fb00000` | further HPC1 units, on GIO option boards: the header names an id address for each of four HPC1s (`0x1fb80000`, `0x1fb00000`, `0x1f980000`, `0x1f900000`) and the kernel's SCSI initialiser walks the first three, probing each with a guarded read at `+0x1c0` (`wd93_init 0x3fa8`) | established [binary] that these are probed; presence on a board unknown |
| `0x1fa00000`-`0x1faaffff` | **PIC1 registers**: `0x00`, `0x04`, `0x08`; memory banks `0x10000`; parity `0x10200`; GIO slot and timing `0x20000`; three-way transfer `0x70000`, `0x80000`-`0x8000c`; locked bus read `0x90000`; graphics DMA `0xa0000`-`0xa0014`, `0xa0100` | see [PIC1](../../devices/pic1/README.md#register-map) |
| `0x1fb80000`-`0x1fbcffff` | **HPC1** and its peripheral bus, at the same offsets as on the R4000 board (SCSI DMA `+0x88`, WD33C93 `+0x122`/`+0x126`, endian byte `+0xc0`, DSP `+0x180`, serial EEPROM and LED byte `+0x1bf`, INT2 `+0x1c3`-`+0x1e3`, 8254 `+0x1f3`-`+0x1ff`, serial `+0xd03`-`+0xd2b`, clock `+0xe00`); the kernel also reads a free-running counter at `+0x194` as its cycle counter | established [binary]: the PROM (Rev C), the kernel and the diagnostic reach these offsets; offsets from [IP20 address map](../ip20/address-map.md) |
| `0x1fbd0000` (`0x1fbd0004` on a VIP12) | board id word (above); the header calls the region "modem SRAM memory space" | established [binary] |
| `0x1fbe0000` | DSP memory, 24 bits by 32K words (header) | established [binary] (PROM `0xbfbe0004`-`0xbfbe8000`) |
| `0x1fc00000`-`0x1fc3ffff` | Boot PROM, 256 KiB, seen at `0xbfc00000`; the first word is `j 0xbfc00200` | established [binary] |

The MC's EISA and reserved windows have no counterpart here; what an access to an address no one decodes returns is **unknown** (NetBSD says the board does not reliably report bad addresses; see PIC1).

## Interrupts

Six external CPU inputs, all from INT2 (the R3000 has no on-chip timer). The IRIX 5.3 kernel's dispatch table (`kernel.o`, 16-byte records of handler, Status value and handled-bit mask from `.data+0x60`; `intr 0x2c18` masks Cause with Status, picks the highest pending bit through a two-nibble priority table at `.data+0x2d4`, loads the record's Status value with `splx`, calls the handler, and loops until nothing is pending) [binary, established]:

| Cause bit | R3000 line | Source | Kernel handler |
|---|---|---|---|
| 8, 9 | SW0, SW1 | software | `timein`, `netintr` |
| 10 | INT0 | the R3010 FPU | `fp_intr` |
| 11 | INT1 | INT2 local 0 | the local 0 dispatcher (`0x2d30`) |
| 12 | INT2 | INT2 local 1 | the local 1 dispatcher (`0x2e50`) |
| 13 | INT3 | 8254 counter 0 (the kernel's `ackrtclock_8254`, `0xf3e0`, clears INT2 timer bit 0 at `+0x1e3`) | `clock` |
| 14 | INT4 | 8254 counter 1 (`ackkgclock_8254`, `0xf408`, clears timer bit 1) | `ackkgclock` |
| 15 | INT5 | PIC1 (parity and bus errors that are not synchronous) | `buserror_intr` |

Wiring [public: schematic sheets 3, 8, 21]: the FPU's `FPINT` goes to INT2 (pin `FPINT`), and INT2 returns six `INTR0`..`INTR5` outputs; PIC1's `CPU.PIC.INT` goes to INT2's `CPUIR5` input; GIO interrupt lines
`GIO.INT0-`, `INT1-`, `INT2-` go to `GIOINT0`, `GIOINT1`, `GIOINT2` (`INT2-` appears to feed `GIOINT5` too); `POWER.FAIL-` to `GIOINT3` and the video option's vertical sync to `GIOINT4`; the HPC1's SCSI, Ethernet, parallel and two
serial interrupts and its DSP interrupt, the graphics board's FIFO-full, geometry and retrace lines and a second vertical-status line are the other inputs; PIC1's `CPU.INTG` goes to the pin named `FLOPPYINT`. The
schematic does not say which pin is which local bit; the local bits are those of the [R4000 Indigo table](../ip20/interrupts.md) because the shared code and the IRIX 5.3 drivers use the same vector numbers (below).

**The R3010 interrupt path (settled, 2026-11-27).** Software expects the FPU's interrupt on CPU line INT0, Cause and Status bit 10 (IP[2] in the MIPS manual's numbering, SR_IBIT3 in the 5.3 header's), and on no other line [binary, established]:

- In `intr`, pending bit 2 (Cause bit 10) selects the record whose relocation names `fp_intr` (`kernel.o 0xefd0`); pending bits 3 and 4 select the INT2 local 0 and 1 dispatchers (`0x2d30`, `0x2e50`), bits 5 and 6 the two 8254 counters and bit 7 `buserror_intr`. Bit 10 is the lowest hardware priority: its record's Status value is `0xf801` (bits 15 to 11 stay enabled while it runs), local 0's is `0xf001`.
- The R3010 is an imprecise-exception FPU: a trapping FP condition raises this line, not a CPU exception. `fp_intr` finds the owning process (none: it turns the FPU on, clears FCSR with `ctc1 $0,fcsr` and prints "stray fp interrupt"), reads FCSR, obtains the faulting instruction (FCR30, the exception instruction register, on one path; the saved PC and delay slot otherwise, using `emulate_branch`), runs `softfp` and either resumes or posts SIGFPE through `psignal`/`checkfp`. So the line is read as a level that stays asserted until software clears the cause and enable bits in FCSR (**inferred** from the stray-interrupt clear; no R3010 data sheet is held); software never reads or writes an INT2 register for it.
- Schematic [public, sheets 3, 21, 25]: the R3010's `FPINT` output is the net `CPU.FPINT-`; it enters INT2 (the pin `FPUINT` on sheet 21) and also a PAL (U69) on sheet 25. INT2's `INTR5` to `INTR1` outputs go straight to the CPU's interrupt bus, but its `INTR0` output goes to that PAL as `INT.INT0-`, and the PAL drives the bus. The PAL's logic is not readable, so that FPINT reaches CPU `INTR0` is **inferred**, from the table above: no other path reaches `fp_intr`. INT2 has no status or mask bit for it (the header names none and the local dispatchers never test one).
- What a qtest can discriminate: raise the FPU line only and expect Cause bit 10 and nothing in either local status register; mask it with Status bit 10; confirm bits 11 to 15 stay higher priority. The FPU line is level-sensitive.

Differences from [the IP20 routing table](../ip20/interrupts.md) [binary]:

- CPU numbering: local 0 on INT1, local 1 on INT2, counters on INT3 and INT4, PIC1 on INT5, FPU on INT0. (NetBSD's `int.c` says the same.) This upgrades the IP20 page's IP12 line from inferred to established.
- Vector numbers are the same: GIO line 0, 1, 2 register through `setgiovector` as local vectors 0, 6 and 0xf (`setgiovector 0x2a30`), AC fail is vector 13 (`mlreset`), the VME groups vectors 7 and 0xb, which `mlreset` always
  installs (the R4000 kernel has no VME handlers).
- Local 0 bit 4 is the graphics-DMA-done line here too (the header's `LIO_GDMA`, vector 4, with the mask bit), but no IRIX 5.3 object registers a handler for it, the PROM's name table for local 0 has no entry for it, and every driver polls
  PIC1's `sysid` instead; PIC1's `CPU.INTG` output goes to the INT2 input that the schematic calls `FLOPPYINT` (inferred to be this bit). Local 0 bit 6 is named `GE` and local 1 bit 7 `VR` (vertical retrace) in the PROM's tables
  (`0xbfc37c10`, `0xbfc37ce4`) where IP20 says GIO 1 and GIO 2 (same lines, graphics roles).
- Local 1 bit 1 is `LIO_GR1MODE`: the GR1-mode input on the Personal IRIS and the case interlock on the Indigo (header comment). The PROM reads it at `0xbfc002a8` to set `cpuctrl.gr2_mode` (see PIC1); this is the one INT2 bit PIC1 software reads.
  **Polarity** [binary, established for the PROM's use]: `lbu` of local 1 status (`0x1fb801cb`), `andi 0x2`, and the PROM ORs `0x100` into `cpuctrl` only when the result is zero (`0xbfc002a8` to `0xbfc002bc`; the 4D/35 image 070-8086-002 ORs `0x120`, bits 8 and 5, at `0xbfc00274`). A clear bit therefore means GR2 GIO mode and a set bit GR1 mode, as the header's name says. No IRIX 5.3 object tests the bit again (the local 1 dispatcher reads the whole status byte and masks it with the mask register; the PROM only prints and saves the byte, `0xbfc02690` and `0xbfc0e9fc`), registers `VECTOR_ILOCK` (vector 9; `kernel.o` checked, the driver archives not) or sets `cpuctrl` bit 8 (not checked in the kernel); the PROM's check of local 1 status for stray interrupts masks it out (`0xbfc03d3c` to `0xbfc03d4c`, mask `0xff1d`, so bits 1 and 5 to 7 are not tested), and its name table calls the bit `GR1MODE`, not interlock. On the HP-1 schematic no INT2 input pin on sheet 21 carries a case switch or a GR1-mode signal: every input is a device or GIO interrupt, or a tie-off (`PU5` pulls `DUART2` up; `PD5` ties `CS` and the VME inputs low). Sheet 27 has a bank of option resistor pairs on the `INT2.DATA*` lines with the note "only one resistor per signal is to be stuffed, depending on CPU configuration", the only strap-like feature near INT2. Which INT2 pin or data line gives this bit is **unknown**; a per-build strap is a guess. The level on a shipped Indigo is **unknown**; since LG1 and GR2 both need GR2 mode and no Indigo code sets it later, a working Indigo reads **0** (inferred). Whether INT2 inverts the pin is unknown. No reset value applies (a static input). qtest: make the model's strap level an option and check that `cpuctrl` bit 8 after the PROM's start-up follows the inverse of local 1 bit 1.
- The AC-fail handler is chosen by board: on an HPLC board `mlreset` uses a different handler (`0x328c` against `0x3210`) and, for revision 6, also sets INT2 port configuration bit 0, which the header calls the external serial clock for port 0 on an HP1 board
  (and "cache parity error" on a Personal IRIS, where the register drives LEDs instead of serial and Ethernet configuration).
- The IRIX interrupt-entry path also reloads the GIO burst and delay bytes (see PIC1); IP20 has no equivalent.

## Differences by device

| Device (IP20 page) | On this board | Grade, tag |
|---|---|---|
| [INT2](../../devices/int2/README.md) | Same part, same base `0x1fb801c0`, same byte offsets. Different CPU lines (above). The port register at `+0x1df` carries the serial-port and Ethernet configuration on an Indigo and the three LEDs on a Personal IRIS (header). The clock is the 8254, programmed as on IP20 (counter 2 gets 200, counter 0 gets 50: `startrtclock_8254 0xf200`), because the R3000 has no count and compare. | established [binary] |
| [HPC1](../../devices/hpc1/README.md) | HPC1 at `0x1fb80000` (a NetBSD boot log prints no ".5": **inferred** that it is not an HPC1.5). The PROM stores zero to `+0xc0` once (Rev C `0xbfc0022c`); the kernel does the same to each extra HPC1 it finds (`wd93_init`). **Endian byte `+0xc3`:** `set_endianness` (`kernel.o 0x282c`, run from `mlreset`) first byte-stores zero to `+0xc3` with parity cleared and interrupts off, then polls Cause bit 15 (INT5, the PIC1 bus-error line) up to 100 times with a short spin between polls (`0x2794`). If INT5 rose, the register does not exist (the GIO cycle timed out): a little-endian kernel then sets `needs_dma_swap` and the DMA byte order is fixed in software. If it did not, the kernel ORs `0x1e` into the byte for a little-endian kernel or clears bits 4 to 1 for a big-endian one: unlike the IP20 kernel's `0x1f` and `0xe0`, it never touches bit 0 (CPU endian) or the revision bits 7:5, and nothing in the 5.3 objects reads the revision bits 7:6. A model that identifies as an HPC1 must therefore either take the store silently or raise INT5 for it; both paths are reachable by the shipped kernel. **Counter `+0x194`:** read by `update_ust` (`0xf1ac`) with `lw`; the kernel keeps the difference of successive reads modulo 2^24 (mask `0x00ffffff`) in a 64-bit accumulator, so the register is 24 bits wide and must be read at least once per wrap (about 0.5 s at 33 MHz). `getcyclecounter` (`0x6178`) hands its address to the cycle-counter interface and `query_cyclecntr` (`0x6104`) reports its period in picoseconds from the graphics found by `scaninvent`: GR1 board 33333, GR2 (Express) board 40000, otherwise 40000 when two or more LG1 boards are found and 30030 for none or one (so a headless Indigo reports 30030). The PROM never reads the counter. The rate is therefore the kernel's belief: 30030 ps is 33.3 MHz, 40000 ps is 25 MHz and 33333 ps (the GR1 value) is 30.0 MHz, not 33.3; that the counter runs from the GIO bus clock is **inferred** (the periods follow the same split as the kernel's fast-refresh setting, which `lg1_init` sets for one board and clears for two, the header names that bit "GIOBUS >= 33 MHz", and a public audio diagnostic calls the counter the GIO clock). The kernel adds current minus previous, so it assumes the counter counts up; its value at reset is unknown. qtest: two reads a known time apart differ by about the stated rate times that time, modulo 2^24. | established [binary] for the accesses, the width and the period table; the clock source inferred |
| [WD33C93](../../devices/wd33c93/README.md) | Same registers through the HPC1 (`+0x122` address, `+0x126` data). The IRIX 5.3 SCSI DMA flush also checks PIC1's DMA parity bit when `sysid.rev` is non-zero (`wd93dma_flush 0x42e0`). | established [binary] |
| Ethernet (Seeq 8003 behind the HPC1) | Same offsets; the IRIX 5.3 object set has `if_ec2.o` as on IP20. The PROM prints `ec0: late hpc dma start`. No other difference found. | established [binary] that the driver is shared; deeper comparison not done |
| Serial, keyboard and mouse ([serial](../ip20/serial.md), [keyboard-mouse](../ip20/keyboard-mouse.md)) | The same four register blocks at `+0xd00`. On an Indigo (id bit 15 set) the PROM writes `5` then `0x6a` to the byte at `+0xd0b` early on (`0xbfc00580`); on a Personal IRIS it does not. | established [binary] for the PROM's writes; the keyboard is the same device (**inferred**) |
| [Real-time clock](../../devices/dp8573a/README.md) | The schematic names the part DP8572A (U61, 32.768 kHz crystal Y1 on OSCIN and OSCOUT, battery pin VBB, interrupt output `RTC.IRQ` to the HPC1 sheet, not to INT2); the page for IP20 names a DP8573A, a name taken from the software contract, not from a board. Same window and lane; the IP12 kernel accesses it as 32-bit words at `+4n` and uses the low byte (`_clock_func`, `kernel.o 0x4e14`), the width the IP20 software uses too. The PROM (4.0.1 Rev C) and kernel use the same register sequences as IP20 and never use anything the DP8572A adds; the differences are listed [on the clock page](../../devices/dp8573a/README.md#dp8572a-against-dp8573a). | the part name: established [public]; access widths and sequences established [binary] |
| NVRAM | A serial EEPROM driven by the HPC1 auxiliary register (`+0x1bf`) as on IP20; the PROM bit-bangs it (105 accesses to that byte in Rev C). | established [binary]; NetBSD's R3000 Indigo path uses the same register (public) |
| [HAL1 audio](../../devices/hal1/README.md) | Same DSP56001 and 32K-word SRAM behind the HPC1's DSP interface (`+0x180`-`+0x1b4`, SRAM at `0x1fbe0000`). The schematic puts glue logic in an Actel A1020 (sheet 36), crystals at 22.5792 and 24.576 MHz. The IRIX 5.3 driver object is `hdsp.o`. | established [public] for the glue and crystals; behaviour deltas not read |
| GIO bus ([gio](../ip20/gio.md)) | PIC1 arbitrates and times it; slot windows as above; the two slot-configuration registers exist (they are in PIC1, not an MC). The IP20 pages' statement that the GIO spec's Indigo section describes the PIC1 is now backed by the PIC1 page. | established [public] |
| Graphics: LG1, GR2 (IP20 [gio](../ip20/gio.md)) | Same families, plus GR1 (`GFXBOARD=ECLIPSE` in the IRIX 5.3 package list, which has `gr1.a`; it belongs to the 4D/3x). Reset is `cpuctrl` bit 15 (low 5 to 10 microseconds, then high) where the R4000 board pulses an MC bit; DMA is the PIC1 descriptor chain (`gdma_desc`, `gdma_go`, `sysid` bit 3) where the R4000 board has the MC's virtual DMA engine, so the IRIX drivers (`lg1mkudmada`, `gr2` stride routines) build 20-byte descriptors per physical page instead of using the MC's translation. LG1 init also sets INT2 port config bit 3 (the retrace latch) and, for PIC revision 2 or more, `cpuctrl.fast_refresh` by board count. | established [binary] |
| Memory | PIC1's bank words in place of the MC's (see PIC1): 4 MiB to 32 MiB banks, three sockets of four, contiguous from 0, a 16-bit bank word holding base and size. Parity is one bit per byte lane, checked only after `cpuctrl.mpr`. The SIMM name in messages is bank letter A-D plus lane digit 1-4. | established [binary] |
| Memory and bus errors | `parity_error` with three registers; INT5; the R3000 bus-error exception from a GIO timeout. | established [binary] |

## Parts that vary between boards (settled as far as software shows)

Nothing in the 5.3 kernel or the 4.0.1 PROM branches on the board id word (`0x1fbd0000`) to choose, set up or report the audio part or the SCSI chip: the id word is read for the Indigo test (`is_hp1`), the Hollywood Light test (revision 6 or more), the 6U VME test (revision 7 or more) and, in the PROM, the Indigo-only keyboard-port writes (`0xbfc00564`, `0xbfc0a890`), and in the Ethernet and serial drivers (`if_ec2.o` picks a per-interface flag from `is_hp1` and `board_rev`; `sduart.a` calls `is_hp1`) [binary, established from the call sites: in `kernel.o`, `board_rev`, `is_hp1`, `is_hplc` and `is_vip12` are called only from `mlreset`, `add_cpuboard` (the on-board serial port's inventory entry) and each other; the PROM reads the word in three places, two of them helpers (`is_hp1` `0xbfc0a890`, `board_rev` `0xbfc0a8bc`) with 17 callers, of which the self-test failure messages, the serial-port test and the start-up banner's board revision are read and none concerns audio or SCSI, and the sites at `0xbfc2145c` (near the `wbadaddr` code), `0xbfc2e340` and `0xbfc2e354` were not decoded]. So no board revision selects a variant by code. What the parts report is read from the parts:

| Part | What software probes and prints | What published captures show (Usenet `hinv`, 2026-11-27 count) | Grade |
|---|---|---|---|
| WD33C93 | `wd93reset` (`wd93.o 0x283c`) writes own ID `0xa8`, issues Reset, then selects index `0x03` and keeps the byte it reads as the chip revision (`sb 4($7)`, `0x2a0c`). A byte below 11 means type 4 (WD33C93A), 11 or more type 8 (WD33C93B); `wd93hinv` (`0xbc0`) puts type A or B in the inventory state and the byte in the unit field (the header says: unit holds the microcode revision for A and B), and `hinv` prints `Version WD33C93A, revision 9` or `WD33C93B, revision C`. | R3000 Indigos (99 post snippets naming IP12, reposts and quotes possible): `WD33C93A` 39 (revision 9 in 34, revision not shown in 5), `WD33C93B` 58 (revision C 26, D 22, cut off 10); R4000 Indigos (98 snippets): `WD33C93B` revision C 69 and D 26, no A. | probe and print established [binary]; A reads 9, B reads 12 (C) or 13 (D) if printed as a hex digit: observed; the digit-to-byte step inferred |
| HAL1 audio | The PROM's DSP program reads the revision key from the audio gate array and leaves it where the PROM's inventory builder finds it; the kernel's `get_dsp_hinv_info` (`kernel.o 0x4ff4`) scans the PROM's inventory for the audio entry and keeps its state field; `hinv` prints `Iris Audio Processor: revision N`. The kernel itself never reads the part. | R3000 Indigos: revision 3 in 38, revision 10 in 25; R4000 Indigos: revision 10 in all 70 that print it. | probe and print established [binary]; the values observed |

Mix on the R3000 board (the 62 snippets that print both chips): A rev 9 with audio 3: 22; B rev C with audio 10: 20; B rev D with audio 3: 8; B rev C with audio 3: 6; A rev 9 with audio 10: 3; B rev D with audio 10: 2; A (no revision shown) with audio 3: 1. Two production populations are visible (early: A and audio 3; late: B rev C and audio 10) with enough crossovers that neither chip is a function of the other, and no capture records the board id word, the PROM revision or the PIC1 revision beside them. **Which board revision gives which part is therefore unknown**, and a model should offer the WD33C93 variant (A rev 9, B rev C, B rev D) and the audio revision (3, 10) as independent settings; R4000 boards are uniformly B and audio 10. Route to settle: a capture of `hinv` together with a read of the id word, or a parts list for each board revision.

## Graphics probes against IP20

The slot constants are stored as kseg1 words (`0xa0000000` plus the physical address), so `0xbf3f0000` is physical `0x1f3f0000`. Objects read: the `usr/cpu/sysgen/IP12boot/` and `IP20boot/` `lg1.a` and `gr2.a` members of IRIX 5.3 `dist/eoe1.sw` (sha256 `070ab3b3...`), and the IRIX 6.5 IP20 `lg1.a` (sha256 `4b5728a5...`) and `gr2.a` (sha256 `c768b3a4...`). IP12 `lg1.a` is `49cdfc81...`, IP20 5.3 `lg1.a` is `d015824b...`, IP12 `gr2.a` is `bbe461d4...`, IP20 5.3 `gr2.a` is `04d78b92...`. Read with a linear disassembly of every `.text`, and the data words by offset.

| Constant | IP12, 5.3 | IP20, 5.3 | IP20, 6.5 | Grade |
|---|---|---|---|---|
| LG1 probe, `light.o` `.data+0x0` | `0xbf3f0000` | same | same | established [binary] |
| LG1 second head, `light.o` `.data+0xc` | `0xbf3f8000` | same | same | established [binary] |
| GR2 slot base, `gr2.o` `.data+0x0` | `0xbf000000` | same | same | established [binary] |
| LG1 third and fourth entries, `light.o` `.data+0x18` and `+0x24` | `0xbf3e0000`, `0xbf3e8000` | zero | zero | established [binary] that the IP12 table lists them; the loop bound was not read |
| GR2 probe read at base `+0x6a07c` (`0x1f06a07c`), `gr2_init.o` | built (`lui 6`, `ori 0xa07c`), then the same address read and compared with `0xdeadbeef` | same | same (compare value from `.lit8`) | established [binary] |

Differences and things read but not interpreted:

- `gr2.o` `.data+0x8` is `0x10004e40` in IP12 5.3 and `0x10004c40` in IP20 5.3 (zero in the 6.5 object). Each equals the start of that object's own `.bss` section, which sits `0x200` higher in IP12 because its `.text` is `0x200` bytes longer (`0x4680` against `0x4480`). It is a link-time address, not a board difference; whether a relocation covers it was not read.
- `light.o` loads a word at `0x47f8` from a base register and ANDs it with `lui 0x1f00` (a mask of bits 28:24), in a loop until the result is zero; both IP12 and IP20 5.3 and 6.5 do this. It is a register offset and a mask, not the physical address `0x1f0047f8`.
- IP12 `light.o` builds `0x1fa70e40` (`lui 0x1fa7`, `ori 0xe40`). It is the sixth word stored in a list: five values of the form page number shifted left twelve, ORed with `0xe40`, from consecutive pages, then this constant, so it is a fixed last entry not derived from the buffer; what it names was not followed. No IP20 object has a `0x1fa7` high half.
- IP12 `light_init.o` reaches the PIC1 block through kseg1 `0xbfa0` with direct loads. IP20 `light_init.o` builds physical `0x1fa00004`, `0x1fa00164`, `0x1fa0016c`, `0x1fa02004`, `0x1fa02014`, `0x1fa0201c`, `0x1fa0202c` and `0x1fa02034`; that set is the same in IP20 5.3 and 6.5. Their uses were not read.
- `gr2_init.o` builds `0x1f1f1f1f` in IP12, IP20 5.3 and IP20 6.5. In `_Gr2ProbeGEs` it is the first of five patterns (`0x1f1f1f1f`, `0x2e2e2e2e`, `0x3d3d3d3d`, `0x4c4c4c4c`, `0x5b5b5b5b`) written to the GR2 base plus `0x68400`, `+0x7c`, `+0xfc`, `+0x17c` and `+0x1fc` and read back, a test of the board past the probe read. The same function is in all three objects.
- The 6.5 objects are ELF relocatables: their `.data` words are not relocated, and `lui` halves that name a symbol are zero with a relocation. Literal constants in their code (the `0x1fa0` set, `0x1f1f1f1f`, `0x6a07c`) read normally.

Limits: the scan tracks one register's constant within a function and drops it on any other write to that register. It does not follow branches. Nothing was measured on a board. `gr1.a` and the `IP12boot` copies of other probes were not read.

## Caches and Status.IsC, SwC

Two external write-through caches, instruction and data. Published `hinv` captures of R3000 Indigos report 32 Kbytes for each (Usenet message-ids `376577A2.4A9CD53D@vt.edu`, `378CDC41.5617F9DD@kistler.com`) [public], and the sizing code below returns `0x8000` for a 32 KiB array, so the
PROM's own result agrees. The Status bits come from the shipped IRIX 5.3 `sbd.h` (revision 3.71): `SR_ISC` `0x10000` isolate data cache, `SR_SWC` `0x20000` swap caches, `SR_CM` `0x80000` cache miss, and the exception stack and `BEV` (`0x400000`), which the PROM sets alone at
`0xbfc00200` (`mtc0 0x400000`) [binary, established for names and values; what the bits do to the cache is the R3000 architecture, not read from a manual here, so the behaviour below is **software expectation** from the PROM and kernel code]. Offsets below are Rev C; the sizing words are identical in
Rev D (`0xbfc0fd2c`) and 070-8086-002 (`0xbfc0f59c`), and the kernel's `size_cache` has the same instructions (it adds one `nop` after reading Status).

**Sizing routine [binary, established]** (PROM `0xbfc0f48c`, kernel `size_cache` at `.text+0x3c4`). It reads Status, ORs in IsC, writes it back and returns the size in bytes in `$v0`; it runs from kseg1, so isolation never hides its own instruction fetches.

1. Store `0xa5a5a5a5` to `0x80000000`, load it back, read Status. If `SR_CM` is set or the word differs, the size is 0 (the cache is broken).
2. Store zero at `0x80000000 + n` for n = `0x1000`, `0x2000`, `0x4000`, `0x8000`, `0x10000` (five word stores).
3. Store `0xffffffff` at `0x80000000`.
4. Load `0x80000000 + n` for the same five n in order; the first non-zero word ends the loop and n is the size. If all five are zero the size is 0.
5. Restore Status.

Why it works: isolated accesses index the array by the low address bits and wrap at its size. The first n that wraps onto word 0 is n equal to the size, so that load is the first to see the `0xffffffff` written in step 3. For 32 KiB the stores at 4, 8 and 16 KiB hit three other words (zero), the load at `0x8000` wraps onto word 0 and is the first non-zero: result `0x8000`. (The stores at `0x8000` and `0x10000` both land on word 0; step 3 overwrites it.)

**Who calls it [binary, established].** PROM `0xbfc0f3f0` (kernel `config_cache`, `.text+0x318`), called from the two start-up paths (`0xbfc003e4`, `0xbfc004f4`): Status to 0, jump to the kseg1 alias, size once (result is the data cache size, stored at the PROM work-area word `0xa0382d04`; the kernel stores
`dcache_size` and `pdcache_size`), then Status set to SwC (`0x20000`), size again (the sizer ORs IsC in, so Status is `0x30000`) and store the result as the instruction cache size (`0xa0382d00`; kernel `icache_size` and `picache_size`). Status is restored from the saved value. So SwC with IsC
makes the same data loads and stores reach the instruction cache array. The PROM prints the two words shifted right by 10 (`0xbfc15a64`, `0xbfc15ad0`) as `Instruction cache size: 32 Kbytes` and `Data cache size: 32 Kbytes`.

**What a model must do for the probe to return 32 KiB [software expectation, from the code above]:**

- With Status.IsC set, loads and stores to kseg0 addresses touch only a cache array: nothing reaches RAM or a device. If the zero stores reached RAM they would clear physical `0x1000` to `0x10000`, which is PROM and kernel low memory.
- Keep two word arrays of 8192 words (32 KiB) each, indexed by address bits 14:2. IsC alone selects the data array; IsC with SwC makes data accesses use the instruction array. Instruction fetch is unaffected in practice (the PROM and the kernel clean routines jump to kseg1 before isolating).
- Status.CM must read 0 after a load that follows a store to the same address. The sizer reads it once, right after the `0xa5a5a5a5` store and load; a model that never sets CM passes. Initial array contents do not matter (every probe load follows a store to the same word except the first, which follows its own store).
- A different size for a test is one power of two from 4 KiB to 64 KiB: the loop tests those five sizes only.
- A qtest can discriminate: with IsC set, store `0xa5a5a5a5` at `0x80000000`, zero at `0x80008000`, and read `0x80000000` back as zero; with IsC clear the same word is RAM and unchanged. With IsC|SwC the data array is untouched.

**Cleaning [binary, established for the code, inferred for the effect].** PROM `0xbfc0f190` (data), `0xbfc0f2a4` (instruction, Status `0x30000`) and the both-caches wrapper `0xbfc0f3b8`; kernel `clean_dcache` (`.text+0x10`) and `clean_icache` (`.text+0x178`). Each isolates, then stores zero words in 32-byte steps (eight `sw` per pass) at `0x9f000000` or-ed with the address, so each line's tag becomes an address
outside RAM and the line can never match: it is invalidated by tag poisoning, not by clearing a valid bit. A model with no tag array may treat this as a no-op. The kernel's loop re-enters isolation every `cachepass` passes.

**What the PROM's own cache test needs [binary, established].** The power-on self-test (`0xbfc03150`, called from `0xbfc00f28` on the cold-start path and from `0xbfc036e4`) calls the cache test at `0xbfc03f70` (Rev D `0xbfc04400`, same steps in other registers). It needs real cache state, which the sizing probe does not: it takes a stack word through its kseg1 address and its kseg0 alias, with `0xbfc0f3b8` flushing first.
(1) Uncached store 0, cached store `-1`, an uncached load must read `-1` (write-through). (2) Uncached store 0, a cached load must still read `-1` (a stale hit). (3) Clean that line (`0xbfc0f190`), a cached load must now read 0 (refilled from RAM). (4) Uncached store `-1`, a cached load must read 0 again (stale). A model whose kseg0 is plain RAM fails step 2.
The failure is not fatal: it sets self-test bit `0x10`, prints `Cache diagnostic *FAILED*` (`0xbfc03358`) and, if the helper at `0xbfc0a890` returns non-zero, `Check or replace:  CPU board` (`0xbfc03370`). The failure bit is also passed to the routine at `0xbfc01310` (called from `0xbfc00fb0`), which copies a `0x24`-byte memory-zeroing loop (`0xbfc00c58`) into RAM and runs it through the uncached alias when the bit is set and the cached alias otherwise, so the failure changes only how that loop is fetched. The start-up code later prints `Diagnostics failed.` and `[Press any key to continue.]` (`0xbfc00fd8`) instead of booting straight away; what happens after the key is not read. The test also runs two address-uniqueness checks
(`0xbfc07d30`: with IsC, then IsC|SwC, store each word's own address at every word of the 32 KiB array from `0x80000000`, then read all back); they pass on any array of exactly the sized length with no aliasing inside it. Tests can discriminate each step above.

## Load delay slots

The R3000 has a one-instruction load delay: the instruction after a load sees the register's old value. QEMU's MIPS translation has no such delay. The question was whether the PROM or the IRIX 5.3 kernel depends on it. **It does not, apart from one instruction in a dead-end path.** Method: every `lb lh lw lbu lhu lwl lwr`, and
every `mfc0`, `mfc1`, `mfc2`, `cfc1`, `cfc2` (the coprocessor moves share the delay in MIPS I, from the architecture, not read from a manual here), was checked for a next executed instruction that reads the destination. A load in a branch or jump delay slot was checked against both the taken and the
fall-through instruction, and the target of `j` and `jal`. A scanner written for this decoded the raw words, and every hit was read by hand. [binary, established for the counts; inferred for what the hardware would do]

| Image | Loads and coprocessor moves scanned | Next instruction reads the destination |
|---|---|---|
| IRIX 5.3 `IP12boot` set: `kernel.o` and the 270 other objects and archive members that carry code, 1.59 MB of text | 88,209 loads, 259 `mfc0`/`mfc1`/`cfc1` | 0 (`kernel.o` alone: 25,349 loads, 0; the 152 `lwl`/`lwr` pairs to one register are the intended merge). No load sits in the delay slot of any `j`, `jal`, `jr` or `jalr` (30,914 jumps); one `mfc0 $k0` (Cause) does, in the exception vector's `j` at `kernel.o` `.text+0x73c0`, and the target's first instruction is a store that does not read `$k0`. 32 `lwc1` in `kernel.o`: none followed by a read of that FP register. |
| PROM 4.0.1 Rev C | about 8,300 words of the image decode as loads (data included), 4,406 of them in code reachable from the reset vector; 59 coprocessor moves | 1 real site |
| PROM Rev D, 070-8086-002 | same code | the same 1 site (Rev D `0xbfc00a48`, 070-8086-002 `0xbfc00990`) |

The one site, Rev C `0xbfc009d0`: `lbu $t6,0($t5)` (HPC1 `+0x1bf`, the LED and EEPROM byte) followed by `ori $t6,$t6,1` and a store. On hardware the `ori` would read the old `$t6`, a model reads the byte just loaded. It is the first line of the routine at `0xbfc009c8`, reached only from the two memory-diagnostic failure paths
(`0xbfc00840`, `0xbfc0086c`, after `Memory diagnostic (memory probe) *FAILED*` and `(address test)`); it blinks the LED forever and never returns, so boot is unaffected by either behaviour. Everywhere else the PROM leaves an independent instruction or a `nop` after each load, including the bring-up code that reads
`cpuctrl` (for example `0xbfc00284`, where the instruction using the loaded word is two after the load, in a branch slot). Other apparent hits in a linear sweep are data words (a font table at `0xbfc3ba04`).

Also relied on, and matched by QEMU's order of evaluation: when the delay-slot instruction writes the same register as the load, the later write wins. The PROM's dummy `cpuctrl` read is `lw $at,0($at)` followed by `lui $at,...` and a store through `$at` (`0xbfc0026c`), which only works if the `lui` result survives the pending load. Seven reachable PROM sites and 65 kernel sites place `lw $ra` in a conditional branch's
delay slot with a `jal` on the fall-through path, which only works if `jal`'s link write is not overwritten by the pending load. This is inferred from the code working on hardware. Conclusion for a model: load delay slots need not be modelled to boot the PROM or IRIX 5.3 on this board.

## PROM

Images held: 070-8088-xxx (4.0.1 Rev C, Jul 9 1992, 256 KiB, the usable file is the `.bin`; its `.u56` twin is the same data with every byte pair swapped), 070-8088-002 (4.0.1 Rev D, Mar 24 1992, only a swapped `.u56` is held; swap
it to read it), 070-8086-002 (4.0.1 Rev C, Feb 14 1992, a 512 KiB file of which the first 256 KiB is code). The reset vector is `0xbfc00000: j 0xbfc00200`. Their PIC1 behaviour is the sequence on the
[PIC1 page](../../devices/pic1/README.md#bring-up-as-the-prom-does-it-binary). Hashes are in [references/prom-images.md](../../references/prom-images.md). The PROM has an EEPROM environment, a boot menu and serial and graphics consoles; none was read here.

Search for the Feb 14 1992 build, 2026-11-27: the only image with that date is 070-8086-002 (sha256 `5fdc6b65...`), whose banner reads `GR1/GR2/LG1, Feb 14, 1992`. The string `LG1/GR2, Feb 14, 1992` appears in a 2004 Usenet post quoting a Rev C Indigo's `version` output (message-id `408cb5bd$0$270$4d4ebb8e@read.news.de.uu.net`), not in any held file. No IP12 image is in the firmware assets, and the Library search found no IP12 image. The `.u56` twins were checked with a byte swap: `070-8088-xxx.u56` swaps to the `.bin` exactly, and `070-8088-002.u56` swaps to a Rev D banner (sha256 `3d1abc6a...`), which the mirror's version note files as 070-0800-002.

## PROM delay calibration and the divisor at `0x3809d4`

The PROM's microsecond delay divides by a word in its own RAM, at physical `0x3809d4` (`0xa03809d4`). A model that leaves it zero stops at the divide-by-zero trap (`break 7`) and then loops in the exception handler. All addresses are Rev C (070-8088-xxx) unless named; Rev D and 070-8086-002 carry the same code at other addresses (below). The PROM has no symbol names: the routine names here are descriptions. [binary]

**What the word is.** It is the delay loop's calibration constant, one per execution mode: `0x3809d0` is used while the PROM's code runs in kseg0 (cached), `0x3809d4` while it runs from kseg1 or kuseg (the ROM). Two flags next to them, `0x3809d8` (kseg0) and `0x3809dc` (kseg1), say the constant has been measured. **Established** (read in full).

**Every store.**

| Where | What |
|---|---|
| `0xbfc004ac` | a clear loop over `0xa0380000` to `0xa03ffffc` (the PROM's data and stack), which zeroes the word and both flags. It is reached from the re-entry paths at `0xbfc0032c`, `0xbfc00350`, `0xbfc00394` and `0xbfc0045c`; the straight power-on path (`0xbfc002f4` to `0xbfc00320`) calls the routine's tail `0xbfc004bc`, after the loop, and goes on to `0xbfc00ed0`. What zeroes the word at power-on was **not traced**. The calibration needs the flags clear, so a model must start this RAM at zero. |
| `0xbfc17340` | the only other store: `sw $a0, 0x9d4($at)` at the end of the calibration routine `0xbfc17200`. The same routine stores `0xbfc17338` to `0x3809d0` when it was entered from kseg0. |

Which of the two it stores to depends on where the PROM is executing: `0xbfc0fdf4` returns the caller's return address (`jr $ra`, with `move $v0,$ra` in its delay slot at `0xbfc0fdf8`), and an address below `0x80000000` or at or above `0xa0000000` selects `0x3809d4`, one between them selects `0x3809d0`. The load for the divide is at `0xbfc1743c` in the delay routine `0xbfc17354` (argument: microseconds `n`; the trap is `0xbfc17454`), which checks its flag and calibrates on first use, setting the flag **before** the call (`0xbfc17424`), so a calibration that stores zero is never retried: every later delay divides by zero. Rev D has the store at `0xbfc17ee0` and the load at `0xbfc17fdc`; 070-8086-002 has the pair at `0x380a30` and `0x380a34` (flags `0x380a38`, `0x380a3c`), stored at `0xbfc17438` and `0xbfc17440`. No other store reaches the word in any of the three images (a constant-propagation scan of each, plus the one clear above).

**What it measures.** Not the HPC1 `+0x194` counter (no PROM image touches `+0x190` to `+0x197`) and not INT2's counters 0 or 1: it is the INT2 block's **8254 counter 2** timing a software loop. `0xbfc2c558` does this, twice, and keeps the second result:

1. byte store `0xb4` to the 8254 control port (`0x1fb801ff`): counter 2, read and write low byte then high byte, mode 2, binary;
2. byte stores `0x10` then `0x27` to counter 2's data port (`0x1fb801fb`): count `0x2710` = 10000. Each store, and the latch below, is followed by a dummy word read of PIC1 `cpuctrl` (`0xbfa00000`), a write-buffer flush;
3. a loop `bgtz $t5,self; addiu $t5,$t5,-2` from `0x400`: 513 passes of two instructions (1026 instructions), fetched uncached from the ROM;
4. byte store `0x80` to the control port (latch counter 2), then two byte reads of the data port, low then high, giving the count `t3`;
5. after the second pass, byte store `0xb8` to the control port (counter 2 mode 4, which stops it); a result `0x2710 - t3` is returned. If `t3` is above `0x2710` the whole measurement repeats, with no bound.

So the return value is the number of counter 2 ticks that passed during 1026 ROM instructions plus a PIC1 read. Counter 2's tick is 1 microsecond (the 1 MHz input the [INT2 page](../../devices/int2/README.md#8254-timer-block-established) infers), which the PROM's scaling is consistent with: `K` below makes a delay of `n` come out near `n` microseconds only if the unit is one microsecond (**inferred**; no document states the crystal).

**From the measurement to the word** (`0xbfc17200`, `v` = the return value above, the constant `66` at `0xbfc35104`):

- `v` non-zero: `K = 2 * floor(100 * 66 * v / (1024 * 67))`. The `2` is the instruction count of the burn loop `0xbfc2c5fc` (`bgtz` plus its delay slot), taken from the loop's own length.
- `v` zero (the counter never moved): the fallback `0xbfc2c500` reads the TLB `Random` register (CP0 register 1) in two pairs, with three `nop`s between the reads of a pair, and keeps the second pair; it takes the drop (wrapped within its 8 to 63 range) and returns it divided by 4, which is 1 if `Random` falls once per instruction; `K = 8 * that`. If `Random` counts CPU clocks, the 8 equals what the main formula gives for a 25 MHz CPU (**inferred**; the R3000 manual is not held).
- The delay routine then burns `floor(100 * n / K) - 34` passes of the same two-instruction loop (the `34` is `0xbfc35100`). The loop tests before each pass but its delay slot runs on the failing test too, so a positive count `N` gives `N + 1` passes, and a count of zero or less still gives one. 513 passes took `v` microseconds, so `100 * n / K` is about `n * 520 / v` passes for `n` microseconds. Why the constants `34` and `66` are those values is **unknown**; both are plain data words in the ROM.

**What a model must give.**

- `K` is zero, and the trap follows, whenever `v` is in 1 to 10 (`6600 * v` is below `68608`) and also when `v` is 0 and `Random` does not fall by 4 over the four instructions. Two ways a model can reach that: an 8254 counter 2 that does not count down with guest instruction time (a counter driven by host time would see 1026 instructions pass in a few microseconds at most), and a `Random` register that does not decrement per instruction. Which one the failing run hit is not known from the PROM alone: the return value of `0xbfc2c558` (`0xbfc2c5f4`) tells.
- The measurement needs counter 2 to count down from 10000 by at least 11 and fewer than 10000 between the `0x10`/`0x27` load and the latch: 11 ticks or more of guest time over those 1026 instructions. Worked values: `v` 11 gives `K` 2, 32 gives 6, 100 gives 18, 300 gives 56, 1000 gives 192. A value from 11 up to 1486 (`K` 284) leaves a 100 microsecond delay with a positive count; from 1487 that delay runs one pass. A 1 microsecond delay runs 17 passes when `v` is 11 to 20 (`K` 2) and one pass from `v` 21.
- A real board's `v` is **unknown** (nothing measured). An order of magnitude of hundreds, one half to one microsecond per instruction word, follows from a ROM on the HPC1 peripheral bus 16 bits wide (two reads per instruction) and the GIO specification's fifteen clocks for a single-word read on the PIC1 side; **inferred**, not a reason to prefer a value inside the working range.
- A counter 2 data read that returns `0xff` bytes gives `t3 = 0xffff`, above `0x2710`, and the PROM repeats the measurement forever (a hang, not a trap). A data port that reads zero gives `v = 10000`, `K = 1922`, which works.
- Read order matters: low byte first, then high, after the `0x80` latch. The latched value must stay stable across the two reads and the counter must be in mode 2 (reload at 1), so the counter holds a value between 1 and 10000 whenever it is read.

**Other 8254 and serial accesses by the same start-up code.**

- The INT2 init routine (`0xbfc0059c`, called at `0xbfc002f4`) byte-stores zero to INT2 local 0 and local 1 masks (`+0x1c7`, `+0x1cf`) and both VME masks (`+0x1d7`, `+0x1db`), `0x16` to the port register `+0x1df`, then **`0x02`, `0x42`, `0x42` to `0x1fb801f0`**, then `0x03` to the timer acknowledge `+0x1e3`. `0x1fb801f0` is inside the HPC1 window but is not an HPC1 register: it is byte lane 0 of the first word slot of the 8254 block, where the INT2 page puts counter 0's data port on lane 3 (`+0x1f3`). What the three stores do is **unknown**: the chip's data lines are on lane 3, so a lane-0 store may reach nothing. They have no discriminating effect either way: as control words (the 4.0.5G PROM writes the same three bytes to the control port `+0x1ff`) a byte with bits 5:4 clear is a counter-latch command, here for counter 0 and counter 1 twice, which changes no mode or count; the PROM never programs counters 0 or 1, and the kernel loads both fully at start-up. A model may ignore the stores. Rev D (`0xbfc0061c`, `0xbfc00624`, `0xbfc0062c`) and 070-8086-002 (`0xbfc005a0`, `0xbfc005a8`, `0xbfc005b0`) store the same three bytes and the same `+0x1e3` value.
- The writes at `0x1fb80d33` and `0x1fb80d37` (Rev C `0xbfc00554`, `0xbfc00560`, in the routine at `0xbfc00520`, which also drives `+0x1bf` and `+0x1b0`) store byte zero to the two word slots of the fourth 16-byte block at `+0xd30`. That block is not a Z85C30: it is the pair of headphone gain converters (the [HPC1 page](../../devices/hpc1/README.md#serial-windows-keyboard-and-mouse-clock)'s reading; the converter parts are unnamed, **inferred**), cleared as a mute at start-up. No read and no other value is used by the PROM.
- The writes at `0x1fb80d2b` (Rev C `0xbfc02a00`, `0xbfc02a18`, `0xbfc02a30`, `0xbfc02a4c`, last in the routine that starts at `0xbfc02794`) are control-port writes to the Z85C30 at `+0xd20`, channel A, the chip's pointer-then-value protocol: pointer 9 then `0xc0` (write register 9: force hardware reset), pointer 5 then `0x00` (write register 5: transmitter off, DTR and RTS low). They are the only direct accesses to that chip in the image; the PROM also stores a pointer to `+0xd2b` in RAM at `0xbfc215d8`, and no reader of that pointer was traced. The block at `+0xd10` channel B (`+0xd13`) gets the console bring-up in the same routine (WR9 `0xc0`, WR4 `0x44`, WR3 `0xc0`, WR5 `0x60`, WR11 `0x50`, WR12 `0x0a`, WR13 `0`, WR14 `0x01`, WR3 `0xc1`, WR5 `0x68`) and `+0xd0b` gets WR9 `0xc0` and WR5 `0x02` (RTS only; before that, when bit 15 of the word at `0xbfbd0000` is set, `0xbfc00588` selects WR5 and `0xbfc00590` writes `0x6a`). Rev D and 070-8086-002 repeat the `+0xd2b` and `+0xd33`/`+0xd37` stores (`0xbfc02e10` to `0xbfc02e5c` and `0xbfc00584`, `0xbfc00590`; `0xbfc02990` to `0xbfc029dc` and `0xbfc0050c`, `0xbfc00518`).

## Open

See [questions/ip12-pic1.md](../../questions/ip12-pic1.md). Not read for this page: the IRIX 5.3 Ethernet, serial, keyboard and audio drivers against their IP20 counterparts; the PROM's boot menu, environment and console selection; the
CPU clock (NetBSD lists 30, 33 or 36 MHz [public]); the cache line size and tag format (the sizing and cleaning code above does not depend on them), and the R3010 interrupt path.

## Review (2026-11-23)

Independent review of this page (commit `f8d6ae80`) and the edits `59e969d3` made to the reviewed MC, INT2 and IP20 pages. Method and the register-level verdicts are on the [PIC1 page](../../devices/pic1/README.md#review-2026-11-23). Page-specific verdicts:

- **Board id word: CONFIRMED.** `is_hp1 0x5b14` reads `0x1fbd0000` and tests bit 15; `board_rev 0x5b3c` takes bits 14:12 without inversion; `is_hplc` is Indigo with revision 6 or more, `is_vip12` is not-Indigo with revision 7 or more.
- **CPU interrupt numbering: CONFIRMED** from the dispatch table (records at `.data+0x70`, not `0x60`; fixed). The 8254 counter attribution is now backed by the INT2 acknowledge bits the two clock routines write.
- **Address map: one WRONG row.** The PIC1 row listed `0x80008` as graphics DMA; it is the three-way mask register. Fixed. The other PIC1 offsets match the header. The HPC1 offsets, the HPC1 `+0xc0` store (`0xbfc0022c`, in the delay slot of the first probe branch) and the INT2 offsets match the code read.
- **Differences by device.** Real-time clock: the IP12 kernel uses 32-bit word accesses at `+4n` (read in full); this is the same width IP20 software uses, not a difference (the dp8573a page now says so). Cycle counter: CONFIRMED. UNVERIFIED, not re-read: the SCSI flush check beyond `wd93dma_flush`,
  the Ethernet and serial rows, the PROM's `+0xd0b` writes, the `GE` and `VR` names in the PROM tables, NVRAM access counts, and the schematic part table beyond sheets 6 and 8.
- **PROM images: CONFIRMED** hashes and banners (Rev C Jul 9 1992, Rev D Mar 24 1992, 070-8086-002 Feb 14 1992). The Rev D banner date is earlier than Rev C's and the mirror's own version note names that file 070-0800-002; both are recorded in `references/prom-images.md`.

# Intel 82371AB PIIX4 as wired in the Visual Workstation 320 and 540 (functions 0 to 3)

Mode: **spec-backed**. The chip is Intel's PCI-to-ISA, IDE, USB, power management and SMBus southbridge, and its datasheet
and specification update are held (see [documents](../../platforms/visws/documents.md)): *82371AB (PIIX4)* order number
290562-001, April 1997 (preliminary, 284 pages), and *82371AB, 82371EB, 82371MB PIIX4 Specification Update* 297738-017,
January 2002. Page numbers below are printed pages, which equal file pages. The update corrects the datasheet and wins
where they differ. Registers: [registers.md](registers.md) (120 registers). The QEMU model's manual page is `docs/system/i386/sgi/piix4.rst` on the `sgi-origami` branch of the QEMU repository; it rates this chip's facts for the emulator and, on the points below, follows this page. Also called the PIIX4, the 82371AB, the southbridge, the ISA bridge or the "PIIX4 clock" (its RTC). Search names: F3 / function 3 INTPN and PIRQA#, RTC extended index (RTCEI) bit 7 and the NMI enable alias. The board is in
[platforms/visws](../../platforms/visws/README.md).

**Grades.** *Established*: a datasheet or update page states it (cited), or the shipped firmware or Windows NT HAL does it in
a routine read in full; the second kind says what shipped software requires and is not a measurement of the chip.
*Inferred*: a reasoned reading. *Unknown*: nothing held settles it. The registers file carries the same three. A reset
value is a datasheet default; none was read from a board.

## What it is on this machine

- **Position.** PCI device 4 on the bus behind Lithium bridge B; the firmware reaches it through that bridge's address and
  data window pair. Functions: 0 PCI-to-ISA bridge (8259 pair, 8254 timer, two DMA controllers, 256 bytes of clock RAM, the
  reset control and port 92), 1 IDE, 2 USB (UHCI), 3 power management and SMBus.
- **The board wires it unlike a PC.** The 8259 pair's combined output goes to the board's interrupt controller (below), the
  IDE interrupts and the USB interrupt each have an entry of their own, and the flash holding the system firmware sits behind
  the chip's BIOS chip select (inferred; see unknowns). The Super I/O ([ns-pc87307](../ns-pc87307/README.md)) supplies the
  UARTs, floppy and parallel port.
- **Not described here.** The standard 8259, 8254 and DMA register sets, the keyboard data port 0x60 beyond its interrupt-clear read, the USB host controller's I/O registers (the NT 4.0 input
  driver uses them, including the root port status at base +0x10 and +0x12, [USB input driver](../../software/visws/ethernet-and-usb-input.md#2-sgiusb00sys-and-the-pointer); its accesses to the others are not decoded here), and the function 3 device-monitor registers (offsets 0x50 to 0x7f), which no
  held software writes.

## What the firmware, the HAL and Linux do to it

All software expectations; sources are [boot-path.md](../../software/firmware/visws/boot-path.md),
[prom-console-path.md](../../software/firmware/visws/prom-console-path.md), [nt-hal.md](../../software/visws/nt-hal.md) and the Linux
code on [boot-and-detection](../../platforms/visws/boot-and-detection.md).

| When | What | Registers |
|---|---|---|
| Boot block, set-up step for function 0 | nine byte writes through bridge B's window | `f0_pcicmd` 0x0f (special cycle enable and the hardwired bits); `f0_xbcs` byte 0xf4; `f0_pirqrc` first byte 0x09 (PIRQA to IRQ9); `f0_tom` 0xf2 (top of memory 16 MB); both `f0_mbdma` bytes 0x0c (channel 100, disabled); `f0_gencfg` byte 0 = 0x4d and byte 3 = 0x60; `f0_rtccfg` 0x25 |
| Boot block, function 3 | `f3_pmba` written 0x0f80 (reads back 0x0f81), then `f3_pmregmisc` = 1 | the power management block at the base 0xf80 |
| Self-test | bit-walks function 0 bytes 0x09 (result discarded), 0x90, 0x95, 0xb2 and 0x93 through all-ones, all-zeros and a single bit, restoring each; clears and sets `f0_rtccfg` bit 0; writes dword 0x25000000 to offset 0xc8, which lands 0x25 in `f0_rtccfg` (0xcb) and zeros in bytes 0xc8 to 0xca, which are reserved (datasheet Table 4, p.43); reads vendor and device words as one dword and expects 0x71108086; pulses GPO28 | registers hold every pattern: the bytes walked are `f0_pdmacfg`, `f0_ddmabp` and `f0_gencfg` byte 2, all read/write; the byte at 0x09 is `f0_classc_pi`, read only, so its walk changes nothing |
| Main module, function 3 attach (read in full) | clears status; writes `f3_smbba` = 0x0fd0, sets `f3_pcicmd` bit 0, writes `pmen` 0x0100, `pmcntrl` 0x1401 and `gpen` 0, then `f3_smbhstcfg` = 0x09; makes one six-byte SMBus block write to slave address 0x69 through the SMBus block at 0xfd0 (control 0x54) | the SMBus base is 0xfd0; neither HAL build touches it |
| Main module, IDE attach | `f1_pcicmd` 5, `f1_mlt` 0x80, `f1_idetim` dword 0xc077c077, `f1_sidetim` 0; on board type 1 byte 0x43 = 0x40 | decode enabled and fast timing on both channels; on the 540 the secondary channel's decode is then off |
| Main module and Linux | read `gpireg` byte 2 as (value >> 2) and 0xf for the board type; main module also reads byte 1 bit 7 | GPI21 to GPI18, GPI15 |
| HAL | reads `pmsts`, writes `pmen` 0x0100 and `pmcntrl` 1, suspends by writing `pmcntrl` 0x2000, writes bit 0 of GPOREG byte 1 (GPO8), sets `f0_rtccfg` bit 2 before the extended clock RAM, reboots by writing 0x06 to the reset control register on all but the earliest boards | |
| Linux | powers off with `pmcntrl` 0x2000 and, up to 2.6.20, a shutdown special cycle through the host bridge; reboots with 0x06 to `rc`; reads `gpireg` byte 2 | |

- The PROM chooses between two clock RAMs, the PIIX4's 256 bytes and the Super I/O's 64 bytes, by bit 0 of the PIIX4's RTC configuration register (`0xcb`): its `dumpcmos` shows them separately and `dumpcmos -3` the 307's (established, PROM; the PROM's own decode is not archived). A model that served both from one array would show the same bytes in both.
- NT 4.0 and Windows 2000 shut the machine down through the power-management block (`pmcntrl`, see the HAL row above) on both the 320 and the 540 (established, from emulator runs).


## Board wiring

- **Board id, GPI21 to GPI18.** `gpireg` bits 21:18, port 0xfb2 bits 5:2: 0 on a 320, 1 on a 540 in the firmware's and Linux's
  reading. The pins are the chip's non-multiplexed inputs, so they are always inputs (established, Table 1, p.36). That SGI
  strapped them to the board type is the software's reading; no held source gives the wiring (inferred). On the 540 the
  Linux expression cannot produce type 1 under its own checks ([boot-and-detection](../../platforms/visws/boot-and-detection.md)).
- **Port 0xfb1 bit 7 (GPI15).** The boot block reads it as a floppy-recovery request and the main module as a password override jumper (inferred from software, [boot-path.md](../../software/firmware/visws/boot-path.md)).
- **Front-panel line, GPO28.** `gporeg` bit 28 (port 0xfb7 bit 4) is non-multiplexed. The self-test clears it, pulses it
  once after the UARTs are up, and the main module sets it at start and clears it after processor start. Whether it drives an
  LED or a beeper is unknown ([boot-path.md](../../software/firmware/visws/boot-path.md)).
- **8259 pair to the board's interrupt controller.** The master 8259's output is one level input to the Cobalt interrupt
  controller, entry 12, vector 0xb9 in all three HAL route tables (established, from the HAL; Linux installs its master handler
  on the same line). Neither HAL nor Linux gives the ISA IRQs entries of their own: each polls the master (command 0x0c),
  follows IRQ 2 into the slave, issues a specific end of interrupt and re-injects the interrupt on the local APIC. The PROM
  initialises the pair edge-triggered with vector bases 0x08 and 0x70, the HAL with bases 0 and 8, all inputs masked.
  Entry 12 shares a number with bridge B device 4 pin A, which is never wired ([interrupts.md](../../platforms/visws/interrupts.md)).
- **Inputs shared with another pin function.** A GPI shared with another function reads as an input only when its select bit chooses it, otherwise the bit is indeterminate (Table 1, p.36, and GENCFG, pp.65 to 67; established): GPI0 with GENCFG bit 0 clear (EIO mode), GPI2 to GPI4 with bits 8 to 10 clear, GPI5 with XBCS bit 8 clear, GPI6 with bit 14 clear, GPI7 with bit 16 clear, GPI8 to GPI10 with bits 23 to 25 set, GPI11 with bit 15 set, GPI12 with bit 27 set. GPI1 and GPI13 to GPI21 are always inputs. GENCFG resets to 0, so the firmware's write of `0x4d` to its byte 0 (bit 0 set) takes GPI0 off the pin. The board-type bits GPI18 to GPI21 are unaffected.
- **IDE and USB bypass the 8259.** The IDE channels use Cobalt entries 4 (primary) and 2 (secondary; the 540 has one channel);
  the HAL's tables give the primary entry 5 or 1 on earlier boards. USB uses entry 7 on pin D. The power button and SMBus
  interrupt are routed to ISA IRQ 9 (`f3_smbhstcfg` interrupt select 100; the HAL's soft-power handler is installed on the
  vector of ISA IRQ 9), which on the 8259 route reaches the processors through entry 12 (inferred).
- **Flash.** The reset vector is in the flash; the firmware's `f0_xbcs` write opens the 0xfff80000 region to the BIOS chip
  select only after code runs from the flash, so the flash is behind the reset-decoded top 64 KiB of the BIOS chip select
  (inferred).
- **Port 92 and A20.** The boot processor never writes port 92; the application processors set bit 1 (FAST_A20). The
  datasheet text for that bit is reversed relative to its own table; specification update documentation change 11 (p.54)
  corrects it: 1 deasserts A20M#.

## Where sources disagree or say more than the datasheet

- **Function 3 interrupt pin (`f3_intpn`) and line (`f3_intln`).** The datasheet says function 3 has pin A, read only, default
  01h (p.120). Specification update spec change 1 (p.13) retitles the register "INTPN Register Not Implemented" and says:
  "the INTPN register indicates the PCI interrupt pin PIRQA# is used for routing Serial Interrupts. However, Serial Interrupts
  are hardwired to IRQ9. This register is not implemented." Its default is 00h, so this unit resets it to 0 and treats pin A as
  superseded. The update's words are "Serial Interrupts"; reading them as the power management and SMBus interrupts is ours
  (inferred). Spec change 9 (p.15) likewise makes INTLN not implemented and reserved. Answer: pin A (value 1) is the
  1997 datasheet's reading and matches a model that reports 1; the 2002 update says a real part reads 0 (established).
- **Extended clock index bit 7 (`rtcei`).** The datasheet calls it reserved. Spec change 2 (p.13) makes it an aliased copy of
  the NMI enable bit of port 0x70 (NMIEN bit 7): the bit always reads the current NMI enable state, it is not separate storage
  (established, update p.13; the datasheet's
  Table 5 calls the register read/write). The update's words are "must always reflect the state of the NMI Enable bit, NMIEN[7] in IO space 70h", so the bit follows port 0x70 bit 7 and has no reset value of its own. Port 0x70 bit 7 resets to 1, NMI disabled (datasheet p.84, established), so the alias reads 1 after reset (inferred from the alias). What a read of the index gives in bits 6:0 is not stated by either document (unknown; would be settled by a read of port 0x72 on a real chip). The QEMU manual page calls the bit reserved, which is the 1997 datasheet's wording and predates the update; the page is out of date there and should follow the update, while the model already implements the alias.
- **The firmware writes the SMBus base.** The main module's function 3 attach, read in full, writes `f3_smbba` = 0x0fd0 and
  `f3_smbhstcfg` = 0x09 and runs one block transaction (see the table above). Neither HAL build touches them.
- **XBCS clears two chip selects.** The firmware's 0xf4 write sets bits 7, 6 and 2 and the coprocessor and mouse functions
  and also clears bits 1 and 0, the external keyboard and RTC chip selects. With the Super I/O's keyboard controller
  decoding its own ports this fits the board using that controller (inferred).
- **GPOREG default.** The datasheet gives 7FFFBFFFh (p.148) and the update's erratum 3 (p.23) gives the actual value per bit:
  bit 31 none, bits 30:15 and 13:0 set, bit 14 clear. They agree; this unit cites both.
- **Datasheet inconsistencies.** MBDMA defaults to 04h while its bit 3 reads 1 (the PROM writes 0x0c); the extended index is
  write only in its register page and read/write in Table 5; the USB base address (`f2_usbba`) is given default 00h while its bit 0 is hardwired to 1 (p.108), so this unit resets it to 1 (inferred); the PM timer is R/W in the register summary (p.51) and read only in its description (p.139); GENCFG bit 29 is printed "GPO2" and is GPO24 in the GPO table;
  Tables 1 and 2 label GENCFG and XBCS "PCI Function 1" but both are function 0 registers (pp.57, 65).

## The board's clocks and the 8254 (which chip keeps time)

Read in PROM 1.1005 (self-test module `test+`, boot block, main module `1.1005@`) and `halborg.dll` 1.3 by disassembly; the Linux trees 2.4.37.11, 2.6.23 and 2.6.39 add only the 8254 use below.

- **Two clock RAMs sit behind ports `0x70` and `0x71`, and RTCCFG bit 0 chooses.** With bit 0 set the PIIX4's own clock answers (datasheet p.67, [registers](registers.md)). The PROM's `dumpcmos`
  command prints "PiiX4 256 byte CMOS contents" (`1.1005@0x1101770`; standard bank through `0x70`/`0x71`, upper bank through `0x72`/`0x73`) and "307 64 byte CMOS contents"
  (`1.1005@0x1101860`), the second with RTCCFG bit 0 cleared around the reads (indices 0 to `0x3f`; the bit is set again afterwards), so the ports are forwarded to the ISA bus, where the PROM names the answering device "307", the Super I/O
  ([the Super I/O page](../ns-pc87307/README.md#clock-and-straps)). Established (strings and code). The self-test uses it too: it reads
  standard bytes `0x30` to `0x3f` of that second RAM against a fixed 16-byte tag with bit 0 clear (`test+0x49a0`, writing the tag when it is absent) and keeps a one-byte-pair marker in its bytes `0x2e` and `0x2f` (`test+0x40ea` to
  `test+0x4192`: if neither holds `0xa5` it writes `0xa5` to both, sets bit 0 and sets Cobalt CPU `+0x18` bit 0, which resets the machine on the earlier boards; either way it zeroes both bytes, then sets bit 0).
  That reads as a power-on latch that forces one reset after the second RAM has lost its contents (inferred). Whether the 307's clock also keeps time, and whether it has a battery of its own, is unknown.
- **The clock that keeps the time for software is the PIIX4's.** The PROM writes RTCCFG `0x25` (bit 0 set: early in the self-test, `test+0x46ba`, and again in the boot block's step `0x1a`) and leaves bit 0 set; its time-of-day reads (`1.1005@0x1101ca0`,
  `test+0x98c9`), its state bytes (`0x40` to `0x4f`, `0x60` to `0x68`, the whole extended bank) and the NT HAL's `HalQueryRealTimeClock` (`1.3@0x80019320`) and `HalSetRealTimeClock` (`0x800194f0`) all go through ports `0x70` to `0x73` with bit 0 set. The HAL never touches bit 0; it sets bit 2 before the extended bank
  (`1.3@0x800196e0`, see above). Established (what the software uses); that the PIIX4's integrated clock is the board's time-of-day chip is inferred from this.
  The XBCS write of `0xf4` in the boot block's step `0x1a` clears bit 0, the external clock chip select. The self-test runs before that write, with XBCS at its reset value `0x03`; what an external clock select would reach is not shown by any software (unknown).
- **The 8254.** Every use the shipped software makes of it is internal to the PIIX4: the PROM's own code never touches ports `0x40` to `0x43` or `0x61` (the embedded legacy BIOS image programs the speaker through `0x42`, `0x43` and `0x61`, [prom-console-path.md](../../software/firmware/visws/prom-console-path.md#embedded-legacy-bios), and runs only when an add-in card with an option ROM is present); the HAL's only access (`KeQueryPerformanceCounter` `1.3@0x800139d7`) is on a path guarded by a byte (`0x80020224`) that nothing sets, so it is dead
  (the counter is the TSC). Linux 2.6.23's time-stamp calibration (`native_calculate_cpu_khz` in `arch/i386/kernel/tsc.c`, with `include/asm-i386/mach-default/mach_timer.h`) programs counter 2 in mode 0 through ports `0x43` and `0x42`, sets the gate through port `0x61` bit 0, and polls port `0x61` bit 5, so the model must provide the
  counter 2 output at port `0x61` bit 5 (established). An emulator run of the embedded legacy BIOS shows it polling port `0x61` bit 4 (the refresh toggle, datasheet p.83) in a loop and never getting past it while the bit stays fixed; the polling is established from that run only, not read in the image, and settling the loop's exit needs the BIOS image's start-up timer code read from the listing. No software reads counter 0 or relies on its output reaching interrupt 0: Linux takes interrupt 0 from the Cobalt timer, and the PROM starts with every 8259 input masked. The wiring of the 8254's outputs inside the chip is the datasheet's; any board-level use of OUT0 or OUT2 beyond that is unknown.
- **Ports `0x72` to `0x77` with RTCCFG bit 2 clear (the datasheet conflict above).** No shipped software depends on it. The PROM's first access to port `0x72` is the self-test's (`test+0x40d3`), after an earlier write (`test+0x46ba`) has set bit 2; the HAL
  sets bit 2 before its first access; a search for accesses to ports `0x74` to `0x77` found none in the PROM's self-test, boot block and main module, in `halborg.dll` 1.3, or in the Visual Workstation files of the three Linux trees (their generic clock code uses `0x70` and `0x71`). Valid end state: no software dependency (routes tried listed here); what the chip does stays unknown without a read on a real chip.

## Unknowns

- Unknown: which silicon stepping the board carries (`f0_rid`; the update lists the values); would be settled by a read of function 0 offset 0x08 on a real board (last resort, the owner's approval) or a package photograph with its S-spec marking (the update's marking table, p.6).
- Unknown: board strap levels, GPI18 to GPI21 on each product, CONFIG1 and CONFIG2 (`f0_gencfg` bits 2 and 3 are read only); would be settled by the board schematic or a read of `gpireg` and `gencfg` on each product.
- Unknown: what GPO28, GPO8 and the other outputs drive (GPO28 is the front-panel LED or beeper line, the `0xfb7` bit 4 pin); would be settled by the 320/540 service manual or a board trace.
- Unknown: which chip select the flash sits on, and what the reset decode is before the first XBCS write. The datasheet fixes the chip's side: at reset BIOSCS# is generated for `0xffff0000` to `0xffffffff` but not for `0xfff80000` to `0xfffeffff`, which need XBCS bits 7 and 6, both clear at reset (XBCS at 0x4e, reset 0x0003, p.57; BIOS memory decode, p.155); the firmware writes 0xf4 there in its set-up. Whether other board logic selects the flash before that write, and whether any read in that range comes first, would be settled by a trace of the first flash reads against that write, or the board schematic.
- Unknown: what drives the A20GATE input on this board. Port 0x92 resets to 0x00 (p.87), so with bit 1 clear A20M# follows A20GATE and the chip has no fixed reset state (pp.21 and 26). The boot processor reaches above 1 MiB with no write to port 0x92, so A20GATE is high or something else holds A20M# high (inferred); no keyboard controller is identified in held sources. Would be settled by the board schematic or a bus capture of A20M# and A20GATE.
- Unknown: whether the real chip powers off on the control write alone or waits for the stop grant cycle, and whether a shutdown special cycle is required (the HAL sends none; Linux and the firmware send one); would be settled by a power-off on a real board with a bus analyser, or the PIIX4 power-management description if it settles the stop grant behaviour (not found in pp.139 to 148).
- Unknown: where accesses to ports 0x72 to 0x77 go with `f0_rtccfg` bit 2 clear (the register text says forwarded to ISA, Table 5 says aliases of the index and data ports); would be settled by a read of those ports on a real chip.
- Unknown: the bytes at 0x96 and 0x97. The PROM walks byte 0x95 only, but each walk reads the whole dword and writes it back with one lane changed ([prom-console-path.md](../../software/firmware/visws/prom-console-path.md)), so 0x94 (the channel 5 to 7 slave pointer, `f0_ddmabp`) and 0x96 to 0x97 are rewritten with what was read; the datasheet lists nothing at 0x96 and 0x97. Would be settled by a read of the dword at 0x94 on a real chip.
- Unknown: the meaning of the six bytes the PROM writes to the SMBus slave at address 0x69 (inferred to be a clock generator); would be settled by the board schematic naming the part at that address, or a bus capture. Whether the main module waits for or checks the SMBus host status after the transaction was not read; a disassembly of the attach routine settles it.
- Unknown: whether the PIIX4's own clock keeps time and keeps its RAM while RTCCFG bit 0 is clear and ports `0x70` and `0x71` go to the ISA bus; would be settled by reading the time registers on a real chip after a stretch with the bit clear.
- Unknown: what the board connects to pin F3 (IRQ9OUT or GPO29). XBCS bit 8 selects IRQ9OUT when set and GPO29 when clear (datasheet Table 2, p.38, and p.58); the firmware writes only the low XBCS byte (`0x4e` = `0xf4`), so bit 8 stays at its reset 0 and the pin is GPO29 (inferred: no other XBCS write is recorded). Would be settled by the board schematic or a trace of that pin.
- Unknown: whether a UHCI global or host controller reset clears the frame list base. The datasheet gives the register's default as undefined (section 6.2.5) and does not say what either reset does to it. The QEMU manual page reports that the NT 4.0 input driver writes the base once and not again after a reset (inferred). Would be settled by reading the base after each reset on a real chip.
- Unknown: whether the Lithium bridge window ignores the low two address bits of an access (the PROM's PCI bus B test walks function 0 bytes through it); would be settled by the Lithium specification.

## Short answers: the VisWS real-time clock and the USB controller

- **Which chip is the VisWS real-time clock?** The PIIX4's own integrated clock (function 0, 256 bytes of clock RAM behind ports `0x70`/`0x71` with RTCCFG bit 0 set), not an external clock chip; the NS87307 Super I/O's clock behind the same ports (RTCCFG bit 0 clear) is not what the HAL and the PROM's time-of-day code read. Inferred from which clock the shipped software uses, see "The clock that keeps the time for software is the PIIX4's" above.
- **Why does the PROM self-test report "Real-time clock is not running" in some boots?** The test reads seconds and minutes once, later reads them again with no wait for a clock edge, and fails if both are equal; the boot passes only when a second boundary falls between the two reads, so the failure is a race between the guest's start-up speed and the clock. The mechanism is established from the self-test's code (the clock-check row; see [the PROM console path](../../software/firmware/visws/prom-console-path.md#rtc-row)). That the part is not at fault is inferred. How often it happens depends on timing: the check passed in 3 of 30 runs on the QEMU model, where the two reads are about 0.25 s apart (QEMU `docs/system/i386/sgi/visual-workstation.rst` at `d21ddde88792`); that is a model figure, and the elapsed time on a real machine is unknown, to be settled by timing the two reads on one.
- **UHCI (function 2) and the XP USB delay.** The controller has two root ports and the NT 4.0 and 2000 input driver enumerates root ports only ([USB input driver](../../software/visws/ethernet-and-usb-input.md#2-sgiusb00sys-and-the-pointer)). Why Windows XP takes 9 to 17 minutes to enumerate the input path in a model run is **unknown**: no held source covers XP's USB stack on this board. It would be settled by a trace of the guest's frame list and port-status reads during enumeration (which root-hub requests wait on a status change that never arrives) or by the XP USB stack's own debug output.

## Register map

The 120 registers of the four PCI functions and the power management, SMBus, bus-master and fixed ISA port blocks are listed in `registers.md` in this directory (generated from `registers.toml`), each with its offset, width, access and grade; the datasheet's register chapters are pp.53 to 148 (function 0 at 53, IDE 89, USB 102, function 3 at 120 on). Functions and their roles on this machine are in [What it is on this machine](#what-it-is-on-this-machine). The standard 8259, 8254 and DMA controller registers are generic PC and are not listed there.

## Reset values

- Register defaults are the datasheet's, in `registers.md`; none was read from a board. The NMI enable (port 0x70 bit 7) resets to 1, NMI disabled, and the extended index's bit 7 aliases it, so it reads 1 after reset (datasheet p.84 and update p.13; the alias reading is inferred); the other index bits are undefined at reset. Examples the board relies on: XBCS 0x0003 (p.57), port 0x92 0x00 (p.87), NMISC 0x00 (p.83), PIRQRC 0x80 (routing disabled, p.59), reset control 0x00 (p.88), SERIRQ control 0x10 (p.59). Where the 2002 update differs it wins (see the disagreements section above for INTPN, INTLN and GPOREG).
- Reset types (p.88): a hard reset asserts CPURST, PCIRST# and RSTDRV and resets the core and suspend well logic; a soft reset asserts INIT only. Power good also starts a hard reset. Both are driven by writing the reset control register (port 0xcf9) with bit 2 rising, bit 1 choosing hard or soft; shipped software writes 0x06 for a hard reset (established).
- Established: the boot block writes the registers it needs (the list above) and never reads a reset value first, so no software dependency on an unwritten default was found except XBCS before the first write (see Unknowns).

## Interrupts

- Two cascaded 8259 controllers (ICW registers, pp.74 to 76) with edge or level selection per IRQ through the ELCR; the PIRQ[A:D]# inputs can each be routed to one of 11 IRQs through PIRQRC at 0x60 to 0x63, and the IRQ chosen must be level sensitive (p.59). The serial interrupt option (SERIRQ) is enabled through SERIRQC at 0x64 (p.59). Established for the chip. Specification change 1 (p.13) says Serial Interrupts are hardwired to IRQ9; that the power management and SMBus interrupts are the ones meant is inferred ([the disagreements](#where-sources-disagree-or-say-more-than-the-datasheet)).
- NMI sources are reported in NMISC (port 0x61): SERR# in bit 7, IOCHK# in bit 6, each enabled by its own bit 2 or 3 clear, with the NMI enable alias in port 0x70 bit 7 (p.83; update change 2, p.13). Port 0x70 is write only unless function 2 offset 0xff bit 4 (`f2_miscsup`) is set, when a read of port 0x70 returns the RTC index in bits 6:0 and bit 7 is indeterminate (datasheet p.109). The alias in port 0x72 bit 7 is the documented read of the enable state, and a read of port 0x72 is a read of that bit plus undocumented index bits (see [the disagreements](#where-sources-disagree-or-say-more-than-the-datasheet)).
- Board: the master 8259's output goes to Cobalt entry 12; IDE and USB do not use the 8259; the IDE bus master uses IRQ14 and 15 for its status bit (p.100). All in [Board wiring](#board-wiring); established for the vector numbers.
- The PROM initialises the 8259 pair edge-triggered with vector bases 0x08 and 0x70, the HAL with 0 and 8, all inputs masked (above).

## DMA and descriptor formats

- The ISA DMA controllers (two 8237-compatible blocks, pp.68 to 74) and the distributed DMA slave base pointer (DDMABP, p.64) are generic PC; no held software uses ISA DMA on this board except for the floppy and parallel port on the Super I/O ([the Super I/O page](../ns-pc87307/README.md#dma)).
- The IDE bus master reads an in-memory table of 8-byte descriptors: bytes 0 to 3 the region's physical address (dword aligned, not crossing 64 KiB), bytes 4 and 5 the count (0 means 64 KiB), bit 7 of byte 7 marking the last entry; the table is 64 KiB aligned and cannot sit on ISA (pp.195 to 196, Figure 8; the bus master registers are BMICX, BMISX and BMIDTPX, pp.99 to 101). Established for the chip.
- Established: the main module's IDE attach writes the IDE command register with 5 (I/O decode and bus master enable) and the timing registers; whether any software starts a bus master transfer on this board is not shown by the held sources.
- The USB function is a UHCI host controller with its own frame list and descriptors. The NT 4.0 input driver runs it ([USB input driver](../../software/visws/ethernet-and-usb-input.md#2-sgiusb00sys-and-the-pointer)); the frame list and descriptor formats are the standard UHCI ones and are not repeated here.

## Error behaviour

- NMISC reports SERR# and IOCHK# NMI sources (p.83). Function 0 reports PCI master abort, target abort and SERR# in its status register (p.54 to 55). The IDE bus master sets its DMA error bit when it meets a target or master abort and the transfer stops (BMISX bit 1, p.100). Established for the chip.
- Established: none of the held software reads an error register; the HAL and firmware only clear status or acknowledge interrupts.
- Unknown: how this board's Lithium bridge answers a PIIX4 master abort and whether any PIIX4 error reaches the processors as an NMI; would be settled by the Lithium specification and a trace of an induced bad access. The chip's side is fixed: NMISC bit 7 latches PCI SERR# and an NMI follows unless NMISC bit 2 is set or port 0x70 bit 7 is 1, which it is at reset (p.83 to 85). The HAL's clock index writes (for example 0x0a, [hal-hot-path](../../software/visws/hal-hot-path.md)) have bit 7 clear, so after its first clock access NMI is enabled and such an error could reach the processors (inferred from the shared port 0x70 bit; the HAL's own NMI handling was not read).

## Timing and ordering

- Ordering the firmware relies on: the XBCS write that opens the 0xfff80000 region comes only after code runs from the flash (above); RTCCFG bit 0 chooses which clock RAM answers ports 0x70 and 0x71 and bit 2 must be set before the extended bank is used; RTCCFG is set before the first time-of-day read ([the clocks section](#the-boards-clocks-and-the-8254-which-chip-keeps-time)).
- The power-management block at 0xf80 is enabled by writing `f3_pmba` then `f3_pmregmisc` before `pmen` and `pmcntrl` are written (boot block step, table above; established). The SMBus block transaction is started through its control register after setting the slave address (main module, same table).
- Generic timing (IDE modes, PCI, SMBus clock) is in the datasheet's electrical chapters and is not repeated.

## Revision differences

- The 82371AB is described in the 1997 preliminary datasheet and the 2002 update, which wins (above). Steppings A-0, A-1 and B-0 exist for the 82371AB; the 82371EB (PIIX4E) and 82371MB (PIIX4M) share the vendor and device ids 8086:7110 and differ by revision number (specification update, p.6). Their added power-management and thermal items are marked for those variants only in the summary table (p.9 and p.10).
- Which of them this board carries is unknown (see Unknowns).

## Errata and driver workarounds

- The specification update lists 23 errata on p.10, almost all "no fix" and applying to every stepping: for example burst events missing LVL2 or LVL3 reads (1), PCI accesses to an external IDE device not causing power management events (2), general-purpose outputs defaulting to wrong values (3, used above for GPOREG), device trap (6), bus master IDE timeout (10), IDE prefetch (15), SMI# timing (16), the ACPI timer (20, fixed in later steppings), daylight savings time (21) and several USB items (4, 7, 11, 13, 19, 22, 23). Established for the chip.
- Software workarounds in held software: none was identified for any listed erratum. The HAL reads the time stamp counter, not the ACPI timer (see the 8254 section), which sidesteps item 20 (inferred; the code does not say why).
- The boot block's PIIX4 writes (table above) were compared with each workaround in the specification update (297738-017, printed pp. 21 to 31). None matches one: the nine function 0 byte writes and the two function 3 writes set decode, base addresses and the clock RAM select, and the update's workarounds ask for other things. Erratum 3 (general-purpose outputs default wrong) asks the BIOS to write the right GPO value before enabling a multiplexed pin as an output; the self-test pulses GPO28 and the HAL writes GPO8, neither a documented restore of a default. Erratum 15 (IDE prefetch) lists disabling PIO prefetch as a workaround, and the main module's IDE timing `0xc077c077` leaves the prefetch-and-posting bit set for both drives, so that workaround is not applied. Errata 6 (device trap) and 10 (bus-master IDE timeout) are workarounds for an SMI handler and a bus-master IDE driver, which would not show as boot-block writes (inferred from the compared lists). Unknown: whether any write of a driver not read here is a workaround; would be settled by reading that driver's PIIX4 writes against the same update.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [What the firmware, the HAL and Linux do to it](#what-the-firmware-the-hal-and-linux-do-to-it) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | Not applicable: an x86 PCI part on an x86 board with no byte-swapping layer between it and the processors; registers and descriptors are little-endian throughout |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What the firmware, the HAL and Linux do to it](#what-the-firmware-the-hal-and-linux-do-to-it) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): the part applies no pixel format and computes nothing visible to software beyond timers and counters, which are in the register descriptions.

Checklist: complete

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 9 gaps fixed, 11 hardware-only, 14 model approximations listed below.

- Index port read (0x72): the model returns ones in bits 6:0 and the NMI-disable state in bit 7; the value of bits 6:0 on a read is unknown.
- Extended index after reset: the model sets 0; bits 6:0 have no reset value in the register file (unknown).
- Ports 0x72 and 0x73 with RTCCFG bit 2 clear: the model leaves them unclaimed; whether they forward or alias is unknown.
- Own clock with RTCCFG bit 0 clear: the model keeps counting and keeps its RAM; unknown.
- Shared GPI pins not selected as inputs read 0; the page says the bit is indeterminate.
- GPO outputs drive their pins whatever the pin's other function; the register file says the other function holds until GENCFG or XBCS selects the output.
- Reset control bit 1: the model resets the whole machine either way; the page says bit 1 selects an INIT-only soft reset (established, p.88).
- NMISC status bits 7 and 6 and NMI disable bits 3 and 2 are not modelled; port 0x61 bit 4 toggles on every read, where the page says it is the refresh toggle.
- Shutdown special cycle is neither generated nor decoded; the page says the command register's special cycle enable makes the chip assert INIT (established).
- Power off on the control write alone; whether the stop grant cycle is required is unknown.
- GENCFG bit 1 does not change the class code sub-class; the register file says it reads 0x80 with positive decode.
- GENCFG bits 2 and 3 (CONFIG1, CONFIG2) read 0; the page calls their values unknown.
- USB frame list base survives a host controller reset; whether the part keeps it is unknown.
- Hot-plug ports 0xafe0, 0xaf00 and 0xae00 are answered; no held source places them on the board.

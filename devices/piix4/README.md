# Intel 82371AB PIIX4 as wired in the Visual Workstation 320 and 540 (functions 0 to 3)

Mode: **spec-backed**. The chip is Intel's PCI-to-ISA, IDE, USB, power management and SMBus southbridge, and its datasheet
and specification update are held (see [documents](../../platforms/visws/documents.md)): *82371AB (PIIX4)* order number
290562-001, April 1997 (preliminary, 284 pages), and *82371AB, 82371EB, 82371MB PIIX4 Specification Update* 297738-017,
January 2002. Page numbers below are printed pages, which equal file pages. The update corrects the datasheet and wins
where they differ. Registers: [registers.md](registers.md) (120 registers). Search names: F3 / function 3 INTPN and PIRQA#, RTC extended index (RTCEI) bit 7 and the NMI enable alias. The board is in
[platforms/visws](../../platforms/visws/README.md).

**Grades.** *Established*: a datasheet or update page states it (cited), or the shipped firmware or Windows NT HAL does it in
a routine read in full; the second kind is a **software expectation**, what shipped software requires, not a measurement
of the chip. *Inferred*: a reasoned reading. *Unknown*: nothing held settles it. The registers file carries only these
three; the words "software expectation" appear here and in each register's text. A reset value is a datasheet default;
none was read from a board.

## What it is on this machine

- **Position.** PCI device 4 on the bus behind Lithium bridge B; the firmware reaches it through that bridge's address and
  data window pair. Functions: 0 PCI-to-ISA bridge (8259 pair, 8254 timer, two DMA controllers, 256 bytes of clock RAM, the
  reset control and port 92), 1 IDE, 2 USB (UHCI), 3 power management and SMBus.
- **The board wires it unlike a PC.** The 8259 pair's combined output goes to the board's interrupt controller (below), the
  IDE interrupts and the USB interrupt each have an entry of their own, and the flash holding the system firmware sits behind
  the chip's BIOS chip select (inferred; see unknowns). The Super I/O ([ns-pc87307](../ns-pc87307/README.md)) supplies the
  UARTs, floppy and parallel port.
- **Not described here.** The standard 8259, 8254 and DMA register sets, the keyboard data port 0x60 beyond its interrupt-clear read, the USB host controller's I/O registers (no held
  software touches them at register level) and the function 3 device-monitor registers (offsets 0x50 to 0x7f), which no
  held software writes.

## What the firmware, the HAL and Linux do to it

All software expectations; sources are [boot-path.md](../../software/visws/boot-path.md),
[prom-console-path.md](../../software/visws/prom-console-path.md), [nt-hal.md](../../software/visws/nt-hal.md) and the Linux
code on [boot-and-detection](../../platforms/visws/boot-and-detection.md).

| When | What | Registers |
|---|---|---|
| Boot block, set-up step for function 0 | nine byte writes through bridge B's window | `f0_pcicmd` 0x0f (special cycle enable and the hardwired bits); `f0_xbcs` byte 0xf4; `f0_pirqrc` first byte 0x09 (PIRQA to IRQ9); `f0_tom` 0xf2 (top of memory 16 MB); both `f0_mbdma` bytes 0x0c (channel 100, disabled); `f0_gencfg` byte 0 = 0x4d and byte 3 = 0x60; `f0_rtccfg` 0x25 |
| Boot block, function 3 | `f3_pmba` written 0x0f80 (reads back 0x0f81), then `f3_pmregmisc` = 1 | the power management block at the base 0xf80 |
| Self-test | bit-walks function 0 bytes 0x09 (result discarded), 0x90, 0x95, 0xb2 and 0x93 through all-ones, all-zeros and a single bit, restoring each; clears and sets `f0_rtccfg` bit 0; writes dword 0x25000000 to offset 0xc8; reads vendor and device words as one dword and expects 0x71108086; pulses GPO28 | registers hold every pattern: the bytes walked are `f0_pdmacfg`, `f0_ddmabp` and `f0_gencfg` byte 2, all read/write |
| Main module, function 3 attach (read in full) | clears status; writes `f3_smbba` = 0x0fd0, sets `f3_pcicmd` bit 0, writes `pmen` 0x0100, `pmcntrl` 0x1401 and `gpen` 0, then `f3_smbhstcfg` = 0x09; makes one six-byte SMBus block write to slave address 0x69 through the SMBus block at 0xfd0 (control 0x54) | the SMBus base is 0xfd0; neither HAL build touches it |
| Main module, IDE attach | `f1_pcicmd` 5, `f1_mlt` 0x80, `f1_idetim` dword 0xc077c077, `f1_sidetim` 0; on board type 1 byte 0x43 = 0x40 | decode enabled and fast timing on both channels; on the 540 the secondary channel's decode is then off |
| Main module and Linux | read `gpireg` byte 2 as (value >> 2) and 0xf for the board type; main module also reads byte 1 bit 7 | GPI21 to GPI18, GPI15 |
| HAL | reads `pmsts`, writes `pmen` 0x0100 and `pmcntrl` 1, suspends by writing `pmcntrl` 0x2000, writes bit 0 of GPOREG byte 1 (GPO8), sets `f0_rtccfg` bit 2 before the extended clock RAM, reboots by writing 0x06 to the reset control register on all but the earliest boards | |
| Linux | powers off with `pmcntrl` 0x2000 and, up to 2.6.20, a shutdown special cycle through the host bridge; reboots with 0x06 to `rc`; reads `gpireg` byte 2 | |

## Board wiring

- **Board id, GPI21 to GPI18.** `gpireg` bits 21:18, port 0xfb2 bits 5:2: 0 on a 320, 1 on a 540 in the firmware's and Linux's
  reading. The pins are the chip's non-multiplexed inputs, so they are always inputs (established, Table 1, p.36). That SGI
  strapped them to the board type is the software's reading; no held source gives the wiring (inferred). On the 540 the
  Linux expression cannot produce type 1 under its own checks ([boot-and-detection](../../platforms/visws/boot-and-detection.md)).
- **Front-panel line, GPO28.** `gporeg` bit 28 (port 0xfb7 bit 4) is non-multiplexed. The self-test clears it, pulses it
  once after the UARTs are up, and the main module sets it at start and clears it after processor start. Whether it drives an
  LED or a beeper is unknown ([boot-path.md](../../software/visws/boot-path.md)).
- **8259 pair to the board's interrupt controller.** The master 8259's output is one level input to the Cobalt interrupt
  controller, entry 12, vector 0xb9 in all three HAL route tables (established by the HAL; Linux installs its master handler
  on the same line). Neither HAL nor Linux gives the ISA IRQs entries of their own: each polls the master (command 0x0c),
  follows IRQ 2 into the slave, issues a specific end of interrupt and re-injects the interrupt on the local APIC. The PROM
  initialises the pair edge-triggered with vector bases 0x08 and 0x70, the HAL with bases 0 and 8, all inputs masked.
  Entry 12 shares a number with bridge B device 4 pin A, which is never wired ([interrupts.md](../../platforms/visws/interrupts.md)).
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
  Table 5 calls the register read/write).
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
  (`1.3@0x800196e0`, see above). Established as what the software uses; that the PIIX4's integrated clock is the board's time-of-day chip is inferred from this.
  The XBCS write of `0xf4` in the boot block's step `0x1a` clears bit 0, the external clock chip select. The self-test runs before that write, with XBCS at its reset value `0x03`; what an external clock select would reach is not shown by any software (unknown).
- **The 8254.** Every use the shipped software makes of it is internal to the PIIX4: the PROM never touches ports `0x40` to `0x43` or `0x61`; the HAL's only access (`KeQueryPerformanceCounter` `1.3@0x800139d7`) is on a path guarded by a byte (`0x80020224`) that nothing sets, so it is dead
  (the counter is the TSC). Linux 2.6.23's time-stamp calibration (`native_calculate_cpu_khz` in `arch/i386/kernel/tsc.c`, with `include/asm-i386/mach-default/mach_timer.h`) programs counter 2 in mode 0 through ports `0x43` and `0x42`, sets the gate through port `0x61` bit 0, and polls port `0x61` bit 5, so the model must provide the
  counter 2 output at port `0x61` bit 5 (software expectation). No software reads counter 0 or relies on its output reaching interrupt 0: Linux takes interrupt 0 from the Cobalt timer, and the PROM starts with every 8259 input masked. The wiring of the 8254's outputs inside the chip is the datasheet's; any board-level use of OUT0 or OUT2 beyond that is unknown.
- **Ports `0x72` to `0x77` with RTCCFG bit 2 clear (the datasheet conflict above).** No shipped software depends on it. The PROM's first access to port `0x72` is the self-test's (`test+0x40d3`), after an earlier write (`test+0x46ba`) has set bit 2; the HAL
  sets bit 2 before its first access; a search for accesses to ports `0x74` to `0x77` found none in the PROM's self-test, boot block and main module, in `halborg.dll` 1.3, or in the Visual Workstation files of the three Linux trees (their generic clock code uses `0x70` and `0x71`). Valid end state: no software dependency (routes tried listed here); what the chip does stays unknown without a read on a real chip.

## Unknowns

- Which silicon stepping the board carries (`f0_rid`; the update lists later values).
- Board strap levels: GPI18 to GPI21 on each product, CONFIG1 and CONFIG2 (`f0_gencfg` bits 2 and 3 are read only).
- What GPO28, GPO8 and the other outputs drive.
- Which chip select the flash sits on, and what the reset decode is before the first XBCS write.
- Whether the real chip powers off on the control write alone or waits for the stop grant cycle, and whether a shutdown
  special cycle is required (the HAL sends none; Linux and the firmware send one).
- Where accesses to ports 0x72 to 0x77 go with `f0_rtccfg` bit 2 clear: the register text (forwarded to ISA) and Table 5
  (aliases of the index and data ports) conflict.
- The bytes the PROM walks at 0x94 and 0x96 to 0x97 (the walk reads the whole dword and writes it back with one lane changed;
  the datasheet lists nothing at 0x96 and 0x97).
- The meaning of the six bytes the PROM writes to the SMBus slave at address 0x69 (inferred to be a clock generator).

## Short answers: the VisWS real-time clock and the USB controller

- **Which chip is the VisWS real-time clock?** The PIIX4's own integrated clock (function 0, 256 bytes of clock RAM behind ports `0x70`/`0x71` with RTCCFG bit 0 set), not an external clock chip; the NS87307 Super I/O's clock behind the same ports (RTCCFG bit 0 clear) is not what the HAL and the PROM's time-of-day code read. Inferred from which clock the shipped software uses, see "The clock that keeps the time for software is the PIIX4's" above.
- **Why does the PROM self-test report "Real-time clock is not running" in some boots (5 of 11 on one model)?** The test reads seconds and minutes once, later reads them again with no wait for a clock edge, and fails if both are equal; the boot passes only when a second boundary falls between the two reads, so the failure is a race between the guest's start-up speed and the clock, not a fault of the part. Established from the self-test's code (the clock-check row); see [the PROM console path](../../software/visws/prom-console-path.md#rtc-row).
- **UHCI (function 2) and the XP USB delay.** The controller has two root ports and the NT 4.0 and 2000 input driver enumerates root ports only ([USB input driver](../../software/visws/ethernet-and-usb-input.md#2-sgiusb00sys-and-the-pointer)). Why Windows XP takes 9 to 17 minutes to enumerate the input path in a model run is **unknown**: no held source covers XP's USB stack on this board. It would be settled by a trace of the guest's frame list and port-status reads during enumeration (which root-hub requests wait on a status change that never arrives) or by the XP USB stack's own debug output.

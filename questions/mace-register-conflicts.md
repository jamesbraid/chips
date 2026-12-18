# MACE: where the census, the specification and the public drivers disagree

Question. The MACE units merge two sets of facts: the census of what the IRIX 6.5.30 IP32 binaries do with each offset
(`devices/mace/census/`), and the field layouts, resets and access the MACE I/O ASIC Specification, chip revision 2.0,
prints. Where the two, or a public driver, say different things about one row, which value is right? Each entry gives
both readings, what the unit carries, and what would settle it.

Status: **unknown** for each entry below unless it says the specification settles it. The units carry the specification's
value, graded established as a published statement, because a binary's access shows what software does and a driver
comment shows what its author believed; neither is a reset or a bit meaning.

- **PCI error address is written by software.** The specification calls it read-only (table 83), and
  [`mace_pci`](../devices/mace_pci/registers.toml) `error_addr` is `r`. The census shows two stores to it in the `ide`
  diagnostic, and NetBSD writes 0 to it at attach (`pci_mace.c`), as does Linux's `mace_init` (`pci-ip32.c`). Both stores may be a discarded write or a clear that the
  page does not print. Route: read the two `ide` routines around those stores for what follows each write (a readback
  would show whether the diagnostic expects it to clear). No IRIX routine writes it outside the kernel: the statement that none does holds for the kernel only.
- **Which polarity lights the LEDs.** The specification (table 54) and the public Linux header say bits 4 and 5 of
  [`mace_isa`](../devices/mace_isa/registers.toml) `misc` are active low: 0 lights the LED. The NetBSD header comments
  say 1 lights it. The kernel's LED routine stores bit 4 set and bit 5 clear for argument 0 and clears both bits for any
  other argument (`devices/mace/README.md`, "Other established sequences"). The standalone PROM's LED-on routine sets both
  bits and then clears the requested ones, its LED-off routine sets them, and the PROM debug-card diagnostics also set a bit to
  turn that LED off. The kernel's stated rule (it never lights red alone and never turns the LED off) holds only if clear means
  lit. That supports active low (software expectation, [the page](../devices/mace_isa/README.md)), against the NetBSD header
  comments and the register comment in the IRIX header, which say 1 lights it. The unit follows the specification. Which
  colour each bit drives is unknown. Route: a photograph or description of an O2 front panel LED state in a known boot phase.
- **Compare timers are numbered 1 to 3 in the register table and 0 to 2 in the interrupt status.** The register table,
  Linux (`compare1` to `compare3`) and NetBSD (`MACE_COMPARE1` to `MACE_COMPARE3`) number the compare registers from 1.
  The interrupt status table (printed page 125, "Count/Compare Timer #0" to "#2") and Linux
  (`MACEISA_TIMER0_INT` to `TIMER2_INT`) count the same three latches from 0; the timer chapter itself numbers its
  interrupts 1 to 3. [`mace_timer`](../devices/mace_timer/registers.toml) uses
  `compare1` to `compare3`, and `mace_isa` uses `timer_compare0` to `timer_compare2` for the status fields, so
  `compare1` sets status bit 13 by order. That pairing is inferred: no source matches a register to a status bit. This
  is a naming split, not a disagreement about behaviour; recorded so nobody pairs `compare1` with `timer_compare1`.
- **Ring base bits 14:1 and the revision flag at bit 4.** The specification (table 53) gives bits 14:1 as reserved,
  read-only, read as zero. `pckm_attach` reads the register and treats bit 4 as a flag (`mace_rev`) that changes how the PS/2
  code treats status bit 6. [`mace_isa`](../devices/mace_isa/registers.toml) `ringbase` keeps the specification's layout
  and says so. The revision-strap entry in [README.md](README.md) holds the routes tried.
- **PCI error flags: where the DEVSEL timing sits.** The specification (table 84) puts it at bits 3:2, reset 1. The Linux
  header defines its mask at `0xc0`, bits 7:6 (`arch/mips/include/asm/ip32/mace.h:43-46`). The unit follows the specification (`devsel_timing`). Linux does not use
  the bits, so nothing in a public driver tests them. Route: a PCI configuration status register comparison (the
  config-space status register keeps DEVSEL at bits 10:9, which neither source matches).
- **PCI error flags bit 22.** The specification calls it Signaled System Error, read-only. Linux names the bit `RSVD`.
  The unit carries the specification's field. No shipped code tests the bit (census).
- **Linux's I2C layout.** The Linux header's `struct mace_i2c` puts `control` at offset 8 and `data` at 0x10. The
  specification, and the shipped video driver, put them at 0x10 and 0x18, with an alias of `config` at 8.
  [`mace_i2c`](../devices/mace_i2c/registers.toml) uses the specification. No Linux driver reads the structure
  (`devices/mace/coverage.md`).
- **The Ethernet range at `0x100`.** The census join and our transcription of the register map
  (`references/documents/specs/mace-specification.registers.md`) label `0x280100` to `0x2801f8` Internal RAM. The
  specification itself does not: its register table 37 calls the range MCL Receive FIFO, and its receive table 46
  and the note above it describe the range as 32 aliases of the receive message-cluster FIFO data port, with no
  index. NetBSD (`MEC_MCL_RX_FIFO`) and Linux (`rx_fifo`) both name one register there.
  [`mace_ethernet`](../devices/mace_ethernet/registers.toml) `mcl_rx_fifo` follows table 46 and the drivers; the census
  has one word written at `+4` by `ide`. Route: a read of the range after two different pushes, which needs hardware;
  no shipped software reads it back.
- **Timer counter access.** The specification's prose (printed page 147) calls the universal system time counter
  read-only; its register table (printed page 148) labels it read/write.
  [`mace_timer`](../devices/mace_timer/registers.toml) `ust` follows the table. The shipped kernel only reads it
  (`update_ust`), so the code cannot tell. Route: the specification's errata, or a driver that writes the counter on a
  fitted part.
- **Peripheral status access.** The specification (printed page 125) marks status bits 16, 22 and 28 read/write and the
  other listed bits read-only. Linux writes the status register to zero during interrupt setup (`ip32-irq.c`). The unit
  [`mace_isa`](../devices/mace_isa/registers.toml) `int_status` records the table and leaves the write-side
  effects open, as the source does.
- **Calendar-clock user RAM stride.** The census row for the clock's base register `0x0e` and the unused
  `read_dallas_nvram` disagree about whether the RAM is one byte apart or 256 bytes apart. It is carried unchanged on
  [`mace_isa_ext`](../devices/mace_isa_ext/registers.toml) `rtc`, which is at the specification's 256-byte spacing;
  the entry in [README.md](README.md) ("calendar-clock user RAM stride") holds the routes.

Not an open conflict: the ring base register's reset. The merged unit gives it reset 0x1 from table 53 (bit 0 reset to
one, the rest zero); the CRIME unit alone left it unrecorded. The specification's reset column also gives the PCI
error flags 0x6 and the PCI control register 0, which the merge added.

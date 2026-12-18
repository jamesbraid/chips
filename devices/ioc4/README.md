# IOC4

Also called: SGI IOC4 (PCI `10a9:100a`, the string OpenBSD prints for it), the base I/O controller of the IO9 and IO10 cards,
the Origin 350, Onyx 350, Tezro and Altix 350 base I/O PCI chip, the IP35 and IP53 IOC4; its Linux drivers are `ioc4`,
`ioc4_serial` and `sgiioc4` (`PATA_SGI_IOC4`), OpenBSD's is `iof`, and IRIX names the keyboard and mouse node `ioc4pckm`.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no specification is held). PCI I/O controller of IP35-class
base I/O boards: four serial ports with ring-buffer DMA, an ATA controller, a keyboard and mouse port, general purpose
I/O pins and an external interrupt input and output. It has no Ethernet, parallel port or one-wire port; IOC3 is the
earlier chip of the family ([../ioc3/README.md](../ioc3/README.md)).

The register offsets, widths and accesses were read from the IRIX 6.5.30 IP35 driver objects `ioc4.o` (attach, interrupt enable), `sio_ioc4.o`
(serial, a member of `sduart.a`), `ide.o` (the ATA driver, whose IOC4 path is read here and whose other controller paths
are not), `ioc4_pckm.o` (keyboard and mouse) and `ioc4_ei.o` (external interrupt). They are relocatable objects, so a
routine is cited as `name` at its offset in the object. No other build carries IOC4 code. Each section says where
else a fact comes from: the IP35 and Altix PROMs, the public Linux drivers (field layouts and roles, as a software
definition), OpenBSD, or a product guide. The register names are the public Linux names for the offsets the code reached.

Field layouts and driver behaviour from the SGI Linux drivers: [registers-extra.md](registers-extra.md), [linux-driver-notes.md](linux-driver-notes.md).
The ATA channel as the SLES 9 kernel, later Linux and the PROM's EFI use it (task file, DMA table and sequences, interrupts,
ATAPI, installer): [ata.md](ata.md).
The OpenBSD driver for the serial ports, PS/2 controller and clock: [openbsd.md](openbsd.md).
Which registers depend on the byte lane, for a little-endian host: [byte-lanes.md](byte-lanes.md).
The NVRAM and calendar clock on the byte bus: [bytebus-clock.md](bytebus-clock.md).
The UART input clock: [uart-clock.md](uart-clock.md).

Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`), config
[`tools/configs/ioc4.json`](../../tools/configs/ioc4.json), header [`generated/c/ioc4.h`](../../generated/c/ioc4.h).

## Short answers (registers `0x20`, `0x28` and the serial control word)

- **`0x28` is the external interrupt output register** (the IOC4 counterpart of the IOC3's `0x2c`): bits 15:0 pulse interval, 18:16 mode (7 toggle), bit 30 diagnostic, bit 31 output. The kernel only writes 0 to it when it connects the external interrupt handler and never reads it. The IP35 PROM reads it and writes it back with bit 30 cleared during start-up, so the read must complete without a fault; no code checks the value read, so a register that reads as written and keeps bit 30 clear satisfies firmware and IRIX. Modes 0 to 6 and what bit 30 does are unknown. Bit 31 is the live output level (the public header's name is "current value"; Linux polls it in toggle mode). No software writes it deliberately: IRIX and Linux store values with bit 31 clear, and the PROM writes back what it read, so whether a write to bit 31 is ignored is unknown; a write of 1 with mode 0, then a read, would settle it. **Inferred** (the layout is the public Linux driver's), **software expectation** for the accesses. See [PROM accesses](#prom-accesses-to-0x20-0x28-0x30-0x34-0x38-software-expectation-as-code-roles-inferred).
- **`0x20` is not read-only.** It is the control register: bits 3:0 (byte-bus strobe width) are read-write, and the firmware and the kernel write `0xf` to it (the PROM also writes 1, then 0, and 8). Bits 9:4 report the requester currently granted the bus and the no-serial-request and no-ATA-request flags; they are status and a write to them has no known effect. The serial reset routine polls bit 7 (no serial request) after a port reset, so the model must set it when no serial engine wants the bus.
- **Serial control word bit `0x20000` (bit 17) is hardware flow control enable**, not a transceiver mode: the PROM writes `0x100201ff` and `0x000201ff` to all four ports (flow control on, receive high-water mark `0x1ff`, ring DMA enable on in the first and off in the second). **Software expectation** as code; the bit meaning is the public driver's.
- **"DMA disabled on port 0 with ring work pending"** is a normal transient, not a fault: IRIX (as for the IOC3) stores transmit entries into the ring and advances the producer index with ring DMA enable (bit 28) clear when transmit is disabled, and the PROM clears bit 28 after zeroing the producer and consumer words. Nothing may move until bit 28 is set; the guest sets it when it starts transmit or enables receive. **Software expectation** for the IOC3 driver path (see the [IOC3 page](../ioc3/README.md#short-answers)); the IOC4 driver uses the same ring protocol per the public driver (not re-read for this point).

## What this census covers, and what it does not

- The drivers keep the window pointer in a per-device record (`ioc4_attach` stores it at record +16); the scan seeds each record
  as a base and follows the pointer fields, as for IOC3. It reaches **31 register rows from 154 access sites**. Configuration
  space rows appear at `0x200000` plus the configuration offset.
- The ATA registers are not in the census: `ide.o` reaches them through accessor routines that take a base, an index and a
  value (`xide_getb`, `xide_putb` and the word forms), so the offsets are read by hand below from every call site that passes
  a constant index.
- Keyboard and mouse data registers are read by hand (the scan loses the join at the port choice, as in IOC3). Serial ports 1
  to 3 repeat port 0 at fixed distances read from `ioc4_serial_attach`.
- Census rerun (2026-11-10, retools at the pinned commit, 154 sites) does not reach `0x204` to `0x210` either:
  `pckm_pollcmd` (`ioc4_pckm.o`, same shape as the IOC3 routine) stores and loads through a per-port pointer chosen at
  run time. Software expectation from that routine, not census-visible; `generated/c/ioc4_extra.h` carries the four offsets.
- Reset values are unknown for every register.

## What identifies the chip (software expectation)

- `ioc4_init` (`ioc4.o` `0x1dc`, read in full) registers the PCI driver for vendor 4265 (`0x10a9`), device 4106 (`0x100a`).
- `ioc4_attach` (`0x204`, read in full; it returns 0, or -1 when either mapping fails) maps configuration space (space argument 7, 84 bytes) and base-address window 0
  (space argument 8, 928 bytes, `0x3a0`). Which spaces 7 and 8 name is inferred from what is stored through each.
- The ATA driver reads the configuration halfword at offset 0 into one record field and at offset 2 into another, and
  `xide_chip_init` (`ide.o` `0x914`) compares the second with `0x10a9` and the first with `0x100a`. Because the mapping is
  big-endian, the halfword at `+0` is the high half of the little-endian identification word: the device id, with the
  vendor id at `+2`. Software expectation.
- Revision: `ioc4_attach` (returns 0 or -1) reads the configuration byte at 8 (`pciio_config_get`) and compares it with 79 (below);
  `device_inventory_add` receives the same byte. Software expectation.

## Register inventory

Offsets are from base-address window 0 unless a row says `cfg`. **E** software expectation (the routine read in full, or the code
constant is itself the fact), **I** inferred, **U** unknown. Widths are 32-bit words except as stated.

### Graded register table

| offset | register | width | access | who touches it, what the code does | grade |
|---|---|---:|---|---|---|
| cfg `0x0` | device and vendor id | 2 | r | `xide_attach`, `xide_chip_init` compare the halves with `0x100a` and `0x10a9` | software expectation |
| cfg `0x4` | command and status | 2, 4 | rw | `ioc4_attach` reads the word and writes it back ORed with `0x146` | software expectation |
| cfg `0x8` | revision | 4, 1 | r | `ioc4_attach` compares the byte with 79 | software expectation |
| `0x0` | PCI error address, low | 4 | rw | `ioc4_dma_error_intr` reads it: bit 0 valid, bit 1 chooses the word RX or TX in the message, bit 5 multiple errors, bits 31:6 address, bits 4:2 serial port number; `ioc4_error_handler` reads and writes it | software expectation |
| `0x4` | PCI error address, high | 4 | r | `ioc4_dma_error_intr` joins it to the low word | software expectation |
| `0x8` | serial interrupt status | 4 | rw | `ioc4_attach` writes all ones; `ioc4_pending_intrs` and `ioc4_serial_intr` read it | software expectation |
| `0xc` | other interrupt status | 4 | rw | `ioc4_attach` writes all ones; `ioc4_dma_error_intr` writes a port's bit; `xide_intr_clear` reads and writes it | software expectation |
| `0x10`, `0x14` | serial, other interrupt enable set | 4 | rw | `ioc4_write_ireg` writes them; `ioc4_pending_intrs` reads them | software expectation |
| `0x18`, `0x1c` | serial, other interrupt enable clear | 4 | w | `ioc4_write_ireg` | software expectation |
| `0x20` | control: bits 3:0 byte-bus strobe width (rw), 6:4 granted requester, 7 no serial request, 8 no ATA request, 9 ATA won (status) | 4 | rw | `ioc4_attach` writes `0xf`; `hardware_init` polls bit 7; the IP35 PROM writes `0xf`, `8`, and `1` then `0` (see "PROM accesses" below) | polled bit 7 software expectation; nibble role inferred from the public driver's field widths |
| `0x24` | miscellaneous control: bits 3:0 PCI bus speed (0 is 33 MHz, 1 is 66 MHz) | 4 | rw | `ioc4_attach` read-modify-write (below) | inferred (role from a shipped development header; see [devices/ioc4/coverage.md](coverage.md)) |
| `0x28` | external interrupt output control: bits 15:0 count, 18:16 mode (7 is toggle), 30 diag, 31 output value (public Linux layout) | 4 | rw | `ioc4_eiattach` writes 0 (the census, which covers IRIX only, therefore lists it write-only); the IP35 PROM reads it and writes it back with bit 30 cleared (see "PROM accesses" below) | inferred |
| `0x30`, `0x34` | GPIO control set, clear | 4 | w | `ioc4_attach` writes `0x30` to `0x30`; `ioc4_eiattach` writes `0x200` or `0xff00` to `0x30` and 2 to `0x34` | inferred |
| `0x38` | GPIO pin data (SGI Linux `gpdr`: bits 7:0 state of the eight generic pins) | 4 | rw | no IRIX kernel routine touches it; both PROMs write 0 to it before they set the pin directions (see "PROM accesses" below); the public Linux driver declares it and never reads or writes it | software expectation (name and layout, SGI Linux v5.3 `include/linux/ioc4.h`); read and write behaviour unknown |
| `0x40 + 4n` | GPIO pin n | 4 | w | `ioc4_set_proto` writes 0 or 1 to a pin number kept in the port's record | inferred |
| `0x100` to `0x11c` | ATA command block, 8 words | 4 | rw | `ide.o` (below), index n at `0x100 + 4n` | inferred |
| `0x120` | ATA control block | 4 | rw | `ide.o` (below) writes it; the ATA driver notes read the alternate status through it ([ata.md](ata.md#2-ata-task-file-registers)) | inferred |
| `0x140` to `0x160` | ATA DMA block, 9 words | 4 | rw | `ide.o` (below), index n at `0x140 + 4n` | software expectation for six indices (1, 2, 5, 6, 7, 8; roles in [coverage.md](coverage.md) and `registers-extra.toml`); indices 0, 3 and 4 are named by the public Linux IDE driver (timing, then current memory address low and high) but are unknown here as hardware behaviour, because no routine reaches them on this part: `xide_pktDMA_start` (IP35 `ide.o`, sha256 `1e61f46697355749673539c0b4a90a3112f7f87d95c5b47d99e45e0ab74baa8c`, re-read) accesses indices 0, 3 and 4 only on the branch for vendor halfword `0x1095` (record +286); the branch for `0x10a9` uses indices 1, 2, 7 and 8. Checked in the `linux-5.3` pin: the SGI IDE driver defines but never accesses indices 0, 3 and 4, so the end state is unknown with no software dependency in anything held |
| `0x200` | keyboard and mouse control | 4 | rw | `ioc4_pckm_attach` stores `0xc00000`; `pckm_sendok` polls bits 0 and 1; `pckm_restart` sets bit 18 or 19 | software expectation |
| `0x204`, `0x208` | keyboard, mouse receive | 4 | r | `pckm_pollcmd` reads one by port | software expectation |
| `0x20c`, `0x210` | keyboard, mouse transmit | 4 | w | `pckm_pollcmd` writes one by port | software expectation |
| `0x300` to `0x30c` | serial ring bases: ports 0 and 1 low, high; ports 2 and 3 low, high | 4 | w | `hardware_init` | software expectation |
| `0x310` to `0x324` | port 0 control, TX producer, TX consumer, RX producer, RX consumer, RX timer | 4 | rw | `sio_ioc4.o` (below); ports 1 to 3 at `+0x1c`, `+0x38`, `+0x54` | software expectation |
| `0x328` | port 0 shadow | 4 | rw | `set_DTRRTS`, `ioc4_query_DCD`, `ioc4_query_CTS` | inferred |
| `0x380` to `0x385` | UART 0 registers 0 to 5 | 1 | rw | `sio_ioc4.o`; UARTs 1 to 3 at `+8`, `+0x10`, `+0x18` | software expectation |
| `0x387` | UART 0 register 7 | 1 | w | `set_baud_ti` stores a computed value | inferred |

**59 register kinds** (the GPIO pins as one family; the four serial ports' repeats are not counted again; the ATA command
block counts eight kinds and the DMA block nine): **32 software expectation, 22 inferred, 5 unknown** as graded by the code alone. The coverage pass
([devices/ioc4/coverage.md](coverage.md)) moves `0x24` to inferred and the DMA block roles (indices 1, 2, 5, 6, 7, 8) to
a software expectation from a public driver, and `0x38` to a software expectation for its name (SGI's Linux header; the PROMs write it, no IRIX routine does); the unknowns left are DMA indices 0, 3 and 4 (named by the
public driver as timing and the current memory address, which no IOC4 path reaches).

### Interrupt registers (`0x8` to `0x1c`): software expectation

- `ioc4_write_ireg` (`0x94`, read in full) is the only writer of the four enable registers. `ioc4_write_ireg(record, bits, op,
  type)`: type 0 selects the serial pair, type 1 the other pair; op 0 stores `bits` to the enable-set register (`0x10`, `0x14`) and
  op 1 to the enable-clear register (`0x18`, `0x1c`). It holds the record's lock throughout. No shadow, no polling mode: IOC4
  has none of the IOC3 enable logic.
- `ioc4_attach` (returns 0 or -1) clears every enable (`ioc4_write_ireg(record, 0xffffffff, 1, type)` for both types) and then writes all ones to `0x8`
  and `0xc` (the acknowledge pattern, inferred as for IOC3).
- `ioc4_pending_intrs` (`0x14c`) reads `0x8`, `0xc`, `0x10` and `0x14`; read for its accesses only.
- Serial pass-through bits (inferred, OpenBSD): the OpenBSD driver enables only four bits in the serial interrupt word, one per port,
  for the port's own 16550 interrupt: `0x40` (port 0), `0x4000` (port 1), `0x400000` (port 2) and `0x40000000` (port 3). The
  `SIO_IR_SRC_UART_n` constants in `devices/ioc4/registers-extra.toml` name them. The OpenBSD driver is the only source
  (`sys/arch/sgi/pci/iofreg.h` lines 51-54, `iof.c` lines 220-300). It enables them through the serial enable-set word at `0x10`
  (`IOC4_SIO_IES`), disables them through the enable-clear word at `0x18` (`IOC4_SIO_IEC`) and acknowledges through `0x8` (`IOC4_SIO_IR`),
  as the driver's code reads.
- Keyboard and mouse interrupt (software expectation from the OpenBSD driver, `iofreg.h` line 58 and `iof.c` lines 220-300): bit 6 (`0x40`) of the
  other-interrupt word is the keyboard and mouse source. The driver masks and acknowledges it through that word. IOC3 raises the same interrupt from a different
  parent source (bit 22), so the IOC3 parent wiring does not carry over. Constant `OTHER_IR_KBM`.
- `ioc4_dma_error_intr` (`sio_ioc4.o` `0x734`, read in full) writes the port's mask word to `0xc` first, reads `0x0`, and if bit 0 is set
  prints the port and address (bits 31:6 of the low word with the high word as bits 63:32; the port character is `'1'` plus twice
  the value in bits 4:2, and bit 1 picks the word RX or TX printed after it, inferred from the order of the two strings) and, when bit 5 is
  set, a second message; then it re-enables the port's bit through `ioc4_write_ireg(record, mask, 0, 1)`.
- `xide_intr_clear` (`IP35/usr/cpu/sysgen/IP35boot/ide.o` at 0x1634, 524 bytes, read in full) clears and reports an ATA interrupt. It takes the
  controller record and returns 0, 1 or 2. The first test is the vendor halfword at +286 of the record. For 4245 (0x1095, the CMD649-class
  controller) it reads the configuration byte at 0x50, prints it ("cmd649 BEFORE intr"), writes the same byte back, reads it again, prints it
  ("AFTER intr") and returns 0. For any other vendor than 4245 and 4265 it returns 0 at once. For 4265 (0x10a9, this part) it reads index 3 of
  the interrupt block (`0xc`, a byte access through the accessor, which for this vendor loads the word) and masks bits 1:0. With both clear it
  prints "interrupt NOT from IDE device...returning" and returns 1. Otherwise it prints "interrupt from IDE device", and when bit 1 is set it
  also: stores 1 in the byte at +271 of the record, prints "Other IR Reg ... gives ATA_MEMERR", reads index 0 (`0x0`) and index 4 (`0x10`) of
  the block and the PCI command and status word at configuration offset 4, prints the three values labelled "err_addr_low", "err_addr_high" and
  "status_cmd_reg", prints "ATA Error (from PCI Regs)" when `(low word & 0x1e) == 8`, writes `0x146` to configuration offset 4 (whatever that test
  gave) and stores 1 to index 0 of the block. When bit 1 is clear it stores 0 in the byte at +271 instead. Both ways it then stores 3 to index 3,
  reads index 3 back, prints it and returns 2. Software expectation. The value read from index 4 is only printed, never tested, and index 4 is `0x10`,
  which the table above gives as the serial interrupt enable set register, not the high half of the error address: the shipped message names it
  the high word, the public driver puts that word at `0x4`, and the difference changes nothing but a debug line. Inferred: that the
  `0x146` write is the same command-register restore `ioc4_attach` performs, and that the store of 1 to index 0 acknowledges the error latch
  (no routine reads it back).

### Control, GPIO and the unnamed `0x24`

- `ioc4_attach` (returns 0 or -1) stores `0xf` to `0x20` and `0x30` to `0x30` (software expectation). `hardware_init` reads `0x20` repeatedly and leaves the loop
  when bit 7 is set (software expectation); inferred: no serial channel is the current bus requester.
- `ioc4_attach` reads the configuration byte at 8 (`pciio_config_get`, offset 8, width 1: the revision byte) and compares it unsigned with 79 (`sltiu` at `0x35c`).
  **If it is 79 or more** (the `beqz` at `0x360` on the `sltiu` result jumps to `0x538`) it calls `pciio_businfo_get` and `pciio_businfo_bus_speed_get` (both in `pciio.o`: the second returns the word at +12 of the record the first returns) and,
  when the result is exactly 1, ANDs the 32-bit word at `0x24` with `0xfffffffffffffff0` (`lw` at `0x554`, `sw` at `0x564`), clearing bits 3:0 (software expectation, read in full; no other routine of the IP35
  objects touches `0x24`). A revision below 79, or any other speed value, skips the clear and the word is never written.
  **What the speed value is (software expectation, read in full: `pcibr_businfo_get` `pcibr.o` `0x44ec`, 232 bytes, and `pic_attach2` `pic.o` `0x888` to `0x8a8`).** For a PIC the bus-information record is the
  16 bytes at the bridge record +2728: words for multiple masters (+0), ASIC type (+4), bus type (+8) and bus speed (+12). `pic_attach2` stores a halfword at record +116
  built as the mode value (`pcireg_mode_get`, 1 for PCI-X) in bit 0 and the speed value (`pcireg_speed_get`, bits 5:4 of the control register) shifted left one in bits 2:1.
  `pcibr_businfo_get` then, for chip type 2: stores ASIC type 4; bus type 2 and multiple masters 1 when halfword bit 0 is set (PCI-X), bus type 1 and multiple masters 0 otherwise;
  and stores bus speed 1 for halfword 0 (speed field 0, conventional PCI), 2 for halfwords 2 and 3 (speed field 1, PCI or PCI-X), 3 for halfword 5 (speed field 2, PCI-X) and 4 for halfword 7 (speed field 3, PCI-X);
  for halfwords 1, 4 and 6 it stores no speed and the word keeps the zero the record was allocated with. So the clear happens on a conventional-PCI bus whose speed field is 0, on an IOC4 of revision 79 or later.
  For chip type 1 (XBridge) the same routine stores bus speed 1 when the halfword at record +116 is zero and 2 otherwise; how that halfword is set for an XBridge was not read.
  Inferred: speed field 0 is the 33 MHz setting (the values 1 to 4 line up with 33, 66, 100 and 133 MHz); the code stores only the numbers. Unknown: what bits 3:0 of `0x24` do and why the
  attach clears them only on later IOC4 revisions on a slow bus; no string in the object or the pciio objects explains it, and a guess at the reason would rest on the two tests alone.
- `ioc4_eiattach` (`ioc4_ei.o` `0x4b4`, returns 0 or -1) stores 2 to `0x34`, `0x200` to `0x30`, then `0xff00` to `0x30`, writes `0xff800000` to `0xc`, 0 to
  `0x28`, and connects its handler (software expectation). The two stores to `0x30` are on one path in sequence. Inferred: edge select
  bits and the output held low.

### PROM accesses to `0x20`, `0x28`, `0x30`, `0x34`, `0x38` (software expectation as code; roles inferred)

IP35 PROM, SGI Version 6.210 built Aug 26 2004, unpacked segment loaded at `0xc00000001fc00000` (no symbols; routines named
by effect, addresses low 32 bits). Read as instructions, not run.

- Every one of these accesses to `0x20`, `0x28`, `0x30`, `0x34` and `0x38` is a 32-bit `lw` or `sw` at the plain offset (checked at
  `0x1fc2af88` (+0x20), `0x1fc2af90` (+0x28), `0x1fc2afb0` (+0x38), `0x1fc2afbc` (+0x30), `0x1fc2c138` (+0x20),
  `0x1fc2c13c` (+0x38), `0x1fc2c144` (+0x30), `0x1fc2c150` (+0x28), `0x1fc2c160` (+0x34), `0x1fc4757c` and `0x1fc45f0c`;
  software expectation); only the UART set-up at `0x380` and up uses `sb`.
- `0x1fc2af84`: `0x20` <- 1, `0x20` <- 0, read `0x28`, store it back with bit 30 cleared (`lui 0x4000; not; and`), `0x20` <- `0xf`,
  `0x38` <- 0, `0x30` <- `0x1000f0`.
- `0x1fc4757c`: read `0x28`, clear bit 30, `0x20` <- 8, `0x38` <- 0, `0x34` <- `0xfff7f`, `0x30` <- `0x1000f0`, then the UART set-up
  at `0x380`. `0x1fc45f0c`: read `0x28`, clear bit 30, `0x30` <- `0x1000f0`.
- `0x1fc2c10c` (shared with IOC3): for PCI id `0x100a10a9` it stores `0xf` to `0x20`, 0 to `0x38`, `0x1000f0` to `0x30`; whether the
  `+0x28` access at `0x1fc2c150` is on the IOC4 or the IOC3 branch is not traced.
- The kernel never reads `0x28`: `ioc4_eiattach` stores 0 as a plain write. So the firmware needs the read to complete and the
  write to be accepted, and tests no value. The public driver uses the register only to run toggle mode (mode 7) and read bit 31
  for clock calibration; no firmware seen does.
- Public layout (Linux 4.9 `ioc4.h`, `ioc4.c`; a driver's naming, not a measurement): `0x30` bits 7:0 pin direction, 15:8 edge
  select, 20 interrupt-output enable; so `0x1000f0` sets direction for pins 4 to 7 (the transceiver-mode pins) and the enable.
  The public Linux driver puts the external interrupt output on pin 0 (software expectation for what that driver does, from its own name for the pin; the board wiring of pin 0 is inferred, as on the board-wiring bullet below). The PROM value leaves pin 0's
  direction bit clear, so the PROM does not set pin 0 up that way.
- **Unknown:** modes 0 to 6 of `0x28`; what bit 30 does (the driver calls it the timebase control; the PROM clears it, nothing
  sets it); the value read before any write; what the 1-then-0 pulse in `0x20` does; reset values of all of these. A register
  capture of `0x0` to `0x5c` right after PCI reset, then writes of each mode with the pin observed, would settle them.

### Serial ports (software expectation: `hardware_init`, `ioc4_serial_attach`, `ioc4_enable_tx`)

- **Layout** (`ioc4_serial_attach` `0xbdc`, read through the four ports' pointer setup): each port record keeps a pointer to its register
  block (record +64), its UART (+72) and the chip window (+56). Port 0: block `0x310`, UART `0x380`. Port 1: `0x32c`, `0x388`. Port
  2: `0x348`, `0x390`. Port 3: `0x364`, `0x398`. The records are allocated together (672 bytes, 168 each).
- **Reset** (`hardware_init` `0x8f8`, read in full): store `0x80000000` to the port's control register; wait until `0x20` bit 7 is set;
  store 0; read the TX consumer (`+8`), mask `0xff8`, store to the TX producer (`+4`) and a record copy; read the RX producer
  (`+12`), mask `0xff8`, store to the RX consumer (`+16`) and a record copy; then the UART: 0 to registers 3 and 1, `set_baud_ti`, 3 to
  register 3, 1 then 7 to register 2, 0 to register 4; `0xa0` to the RX timer (`+20`) and the control word `0x180` last. Before the
  first control write it waits for UART register 5 bit 5, 3 microseconds a try. The sequence matches IOC3's except for the control
  word (IOC3 stores `0x10180`) and the wait (bit 7 here, bit 22 and a requester field there). Software expectation.
- **The polled value is the numeric bit 7 of a 32-bit word, not `0x80000000` (software expectation).** `hardware_init` loads `+0x20` with `lw` and tests
  `andi 0x80` (`sio_ioc4.o` `0x93c` to `0x984`); `0x80000000` is the value it first stores to the port's control register (`0x930` to `0x934`). The loop has no
  counter, so a path that reverses the word on the way back to the processor (delivering `0x80000000` for a register holding `0x80`) makes the guest spin
  forever. Every access to this chip in the IP35 objects is a plain-offset word, or a byte at `UART + n`; none is lane-corrected in software. Lane evidence
  for the surrounding PIC is in [PIC: processor PIO byte lanes](../pic/facts-outside-census.md#processor-pio-byte-lanes-what-the-irix-6530-ip35-kernel-does).
- **Ring base**: `hardware_init` stores the ring's bus address as high word then low word ORed with 1, to `0x304` and `0x300` when the
  port is the first of its pair, or to `0x30c` and `0x308` for the pair that starts at port 2; the other two ports write nothing
  (the first pair's configuration entry compares with the table start, the second with the start plus 80 bytes). Software expectation.
- **Control word bits (public layout, Linux `ioc4_serial.c`)**: 8:0 receive high-water mark, 16 transmit timer busy, 17 hardware flow control
  enable, 18 and 19 post a receive record on DCD or CTS change, 21 diagnostic, 27 drain receive buffer, 28 ring DMA enable, 29 pause,
  30 pause state, 31 reset. The IP35 PROM writes `0x100201ff` (`0x1fc4554c`) and `0x000201ff` (`0x1fc455b8`) to the four control words
  (`0x310`, `0x32c`, `0x348`, `0x364`) and `0x80000000` (`0x1fc455d4`): so bit 17 (`0x20000`) is flow control, not the RS-232/RS-422
  choice, which is the pin pair at `0x40 + 4n` (software expectation as code; bit meaning is the public driver's). The PROM routine at `0x1fc455b8`
  clears DMA enable without a pause step (it zeroes the producer and consumer words first); whether it waits for pause state was not
  checked. `hardware_init` after its reset word discards queued ring entries by copying consumer to producer and producer to consumer, so
  software expects nothing to survive a reset. **Unknown:** whether the chip finishes an in-flight transfer when bit 28 clears, and the
  hardware behaviour at each CTS level with flow control on.
- **Pause and indices**: as for IOC3 (`ioc4_enable_tx` `0x22ec` stores `0x20000000` to the control register and polls bit 30).
- **Mode select**: `ioc4_set_proto` (`0x33c4`, returns 0 or 1) writes 0 or 1 to `0x40 + 4 * pin`, the pin is the byte at +0x24 of the port's configuration record, which is 4, 5, 6 and 7 for ports 0 to 3 (extracted from the `.data` of `sio_ioc4.o`; see devices/ioc4/coverage.md, "Serial transceiver select").
- **UART registers**: line control at UART+3, divisor latch at +0 and +1, FIFO control at +2, modem control at +4, line status at +5
  (software expectation, from `hardware_init` and `set_baud_ti`), register 7 as IOC3.

### ATA controller (software expectation offsets; inferred roles)

What a task-file or data read returns with no drive attached is unknown: no IRIX, PROM or public-driver path records one, and no source here says the chip floats the lines to a fixed value. A model that returns a fixed byte for an empty channel is making an approximation. A read of `0x100` to `0x11c` on an IOC4 with nothing on the cable would settle it.

`xide_attach` (`ide.o` `0x264`, read for the IOC4 path) maps four pieces of the window and keeps their pointers in the controller
record: record +504 for offset `0x0`, 32 bytes (the interrupt block); +480 for offset `0x100`, 32 bytes; +488 for `0x120`, 4 bytes;
+496 for `0x140`, 36 bytes. Software expectation. The register accessors (`xide_getb` `0x9154`, `xide_putb` `0x905c`, `xide_getw` `0x91b4`,
`xide_putw` `0x90b0`, `xide_getdw` `0x9218`, `xide_putdw` `0x9104`) test the controller's vendor halfword against `0x10a9`; for IOC4
they address `base + 4 * index` with a 32-bit load or store (the byte and halfword forms mask the loaded word and store the
value as a whole word); for the other vendors they address `base + index` with byte lane swapping (`index ^ 3`, `index ^ 2`).
Software expectation.

- **Interrupt block** (record +504): `xide_chip_init` (`0x914`) and `xide_attach` store 3 to index 5 (`0x14`, interrupt enable set
  for the other group) and read it back; `xide_intr_clear` (returns 0, 1 or 2) and `xide_interrupt_check` (`0x1840`) read index 3 (`0xc`) and test bits 1:0;
  `xide_intr_clear` writes index 3 and index 0 back. Roles inferred: bit 0 ATA interrupt, bit 1 ATA memory error.
- **Command block** (`0x100`, record +480): `xide_piocommand`, `xide_device_reset`, `xide_bus_reset` and `xide_execute_device_diagnostic`
  read and write indices 0 to 7 as byte or word accesses (index 0 as a halfword in `xide_piocommand` and `xide_send_pktbytes`, index 7 read
  as status in `xide_get_status` and `xide_bus_reset`, index 6 written four times by `xide_bus_reset`). Inferred: the eight ATA task
  file registers in their usual order.
- **Control block** (`0x120`, record +488): accessed by `xide_bus_reset`, `xide_piocommand` and `xide_execute_device_diagnostic`, mostly
  writes; inferred: the ATA device control register. (The index arguments the call-site pass could recover for this base are
  stale values of an earlier argument, so no index is claimed.)
- **DMA block** (`0x140`, record +496; software expectation: `xide_pktDMA_start` `0x2d30`, 892 bytes, `xide_pktDMA_complete` `0x30ac`, 612 bytes and `xide_dma_init` `0x6290`, 908 bytes, read in full; these three and `xide_attach`'s pointer stores are the only routines of `ide.o` that load the record's DMA pointer).
  Each routine first compares the controller's vendor halfword (record +286) with `0x1095` (another vendor's controller, which gets its own path) and `0x10a9` (this chip); any other value returns 0. Index n is the 32-bit word at `0x140 + 4n`.
  - `xide_dma_init` touches no register on this chip: the `0x10a9` case falls through to `return 0` (its other path computes a transfer-mode value from the drive's identify words and writes the other controller's registers and PCI configuration bytes 81 and 83 to 86).
  - `xide_pktDMA_start`, this chip's path, in order: read index 7; if bit 3 is set, write 2 to index 7 and re-read it up to 100 times (a `delay` call before each read) until bit 1 reads clear, printing a message on the 100th failure; read index 7 again, and if bit 4 is set write 2 to it and poll bit 1 up to 100 times without the delay call (same message on failure);
    write the low 32 bits of the 64-bit bus address held at request +32 to index 1 and the high 32 bits to index 2; clear 128 bytes at controller +392 (`bzero`; the end-of-transfer area, below and [coverage.md](coverage.md)); write the 32-bit word at controller +388 to index 8; set the byte at request +224 to 64; write 1, or 5 when bit 0 of the halfword at +18 of the request's command record is set, to index 7 (the last access, the start).
  - `xide_pktDMA_complete`, this chip's path: write 2 to index 7 and poll bit 1 clear up to 100 times; read index 7 (byte), index 5 and index 6 (both read as 32-bit words and masked to 16 bits by the halfword accessor); print them and their bits 4:1; return 16 (an error code) when index 7 bit 4 is set or the byte at controller +271 (the latch `xide_intr_clear` sets on a memory error) is nonzero; otherwise return 0. The only other effect is a warning, printed when index 6 plus 8 (the whole values) is below index 5, and skipped when both values have zero in their low 9 bits (whole-value compare, then the return 0 is the same either way). Return values for the other vendor's path are not read here.
  - Roles (software expectation, as [coverage.md](coverage.md) grades them: the public Linux driver's index names agree with what the shipped code does at each index; no specification and no string in the objects names them, so a role is not established. [registers-extra.toml](registers-extra.toml)'s established grades for these indices and the control word are for the access and the bit position, not for the role): 1 and 2 are the low and high halves of the bus address of the DMA list (the 64-bit address held at request +32, which the start writes there); 8 is the bus address of the 128-byte end-of-transfer area (what the start stores from +388 after clearing the area at +392), a completion flag area and not a second table ([coverage.md](coverage.md)); 7 is a control and status byte, written 2 to clear or abort, 1 or 5 to start (bit 2 is set for one transfer direction), with bit 1 busy while it clears, and bits 3 and 4 tested before a new transfer, bit 4 an error; 5 and 6 are counters (their low 9 bits are what the completion compares).
    Indices 0, 3 and 4 are not accessed on this chip by any `ide.o` routine; the other vendor's path writes 0, 2, 3 and 4 of the same base with its own meaning, which does not carry over.
- Public Linux IDE driver (software expectation, inferred): the driver names the word at `0x148` inconsistently. Its index table calls it
  the high descriptor pointer, while its C structure calls it the low one. The driver never reads or writes it, so the name is not a
  fact about the chip. A PROM repeat of the write-one-then-read test would show whether that word holds anything.
  The QEMU manual page cites an IP35 PROM 6.210 IOC4 ATA diagnostic that writes each single-bit value and all ones to this word and reads each back; that routine is **unknown** on this page, not read. Reading it in the 6.210 image (find the stores to the DMA block base plus `0x148`) would settle what the PROM expects the word to return.
- The same driver uses 16-byte physical-region descriptors and a 128-byte end-of-transfer area that the chip writes. The IRIX list builder
  also makes 16-byte entries, a 64-bit address then a 64-bit word with the byte count and the end flag in bit 31, stored big-endian, and the 128 bytes the IRIX start
  clears are that area (software expectation, [coverage.md](coverage.md)). So the formats agree; what the chip does with a 64-bit address is unknown.

### Keyboard and mouse (software expectation)

`ioc4_pckm_attach` (`ioc4_pckm.o` `0x5c`) stores `0xc00000` to `0x200`. `pckm_sendok` (`0x1b20`) reads it and waits for bit 0 (port 0) or
bit 1 (port 1) to clear; `pckm_restart` (`0x2298`) ORs bit 18 or 19 into it, stores the value back, reads and stores it back again. The
receive words are `0x204` (port 0) and `0x208` (port 1), the transmit words `0x20c` and `0x210`, by the displacements `pckm_pollcmd`
adds. Same structure and constants as IOC3's `0x9c` to `0xac`, at `0x200` to `0x210`.

Control word bits named by the public driver (public-driver naming, not measured; the constants are in `devices/ioc4/registers-extra.toml`):

- Bits 0 and 1 are keyboard and auxiliary transmit pending (software expectation). The driver waits for each to clear before the next write.
- Bit 4 is keyboard data line state, bit 5 keyboard clock line state, bit 8 auxiliary data line state and bit 9 auxiliary clock line state
  (software expectation as names by two public headers: OpenBSD `sys/arch/sgi/dev/iockbcreg.h` lines 24-31, shared by IOC3 and IOC4, and Linux
  `arch/mips/include/asm/sn/ioc3.h` lines 274-287, IOC3). 
- Bits 3:2 (line control of the last write) and 15:14 (state-machine idle) are names only, in the Linux IOC3 header (`ioc3.h` lines 277-278
  and 289-290). No public driver writes or reads them (inferred).
- Whether any of these bits is read-only on the chip is unknown. Nothing public shows a write to them has no effect.

### Connectors (established from the product guides; which device is attached is unknown)

- The PS/2 daughtercard exists only on a base compute module (007-4566-001 pages 120 and 222).
- Tezro: the I/O daughtercard, "an extension of the IO9 board", provides two PS/2 ports for keyboard and mouse (Tezro guide 007-4564-001,
  page 32).
- Onyx 350: the standard system components list a four-connector USB keyboard and mouse PCI card (007-4632-001, pages 8 and 29). USB
  is the default keyboard connection there; PS/2 is listed for existing infrastructure. That card is not an IOC4. The same guide
  (page 29) says the base modules also come with two PS/2 ports, so the PS/2 pair exists there as well.
- None of these guides maps connector order to the keyboard and auxiliary controller ports, and none measures the wiring. Which
  controller port drives which connector is unknown.

## Routines in the IP35 `ioc4.o` build

The four routines below have the same instruction words as copies in the IP27 `ioc3.o` build, which is described on
[the IOC3 page](../ioc3/README.md#routines-in-the-ip27-ioc3o-build). Each is read here from its own body. Relocations
come from `objdump -dr` on the object.

- `ioc4_console_vhdl_get` (`IP35/usr/cpu/sysgen/IP35boot/ioc4.o` at 0x1014, 24 bytes) loads the pointer in the small-data slot at
  -30720 from `gp` (a relocation against `.sbss`). It returns the word at +0 of that pointer. With a null pointer it returns -1: the
  `li v0,-1` in the delay slot of the `beqz` at 0x1018 runs before the branch, so the -1 stands on that path, and the `lw` at
  0x1020 is skipped. Software expectation: the six words and the `.sbss` relocation match the IP27 `ioc3.o` copy at 0x1210.
- `ioc4_subdev_enables` (`IP35/usr/cpu/sysgen/IP35boot/ioc4.o` at 0x1124, 44 bytes)
  keeps its doubleword argument in its frame and calls `ioc4_subdev_ptr` with `a0` unchanged and the create flag set in
  the delay slot. A non-null pointer gets the saved doubleword at +0; a null return skips the store.
  The 11 words match the IP27 build, except that the call reloc names
  `ioc4_subdev_ptr` where the IP27 copy names `ioc3_subdev_ptr`. Software expectation.
- `ioc4_subdev_enable` (`IP35/usr/cpu/sysgen/IP35boot/ioc4.o` at 0x1150, 68 bytes)
  calls `ioc4_subdev_ptr` with `a0` and the create flag, as the enables routine does.
  On a non-null pointer it ORs bit `a1` into the doubleword at +0.
  The bit is 1 shifted left by the low five bits of `a1` (a 32-bit `sllv`).
  The update is a load-linked, OR and store-conditional loop, repeated through a branch-likely (`beqzl`) while the store fails.
  The 17 words match the IP27 build except the call reloc (`ioc4_subdev_ptr` where the IP27 copy names `ioc3_subdev_ptr`). Software expectation.
- `ioc4_subdev_disable` (`IP35/usr/cpu/sysgen/IP35boot/ioc4.o` at 0x1194, 72 bytes)
  is the clear-bit form of the enable routine. It calls `ioc4_subdev_ptr` the same way, with `a0` and the create flag.
  On a non-null pointer it inverts the 32-bit `sllv` mask with `nor` and ANDs it into the doubleword at +0 through the
  same load-linked and store-conditional loop. The 18 words match the IP27 `ioc3_subdev_disable` copy except the call reloc. Software expectation.

## Against the public drivers (reported after the reading above)

Sources: Linux v5.3 `include/linux/ioc4.h`, `drivers/misc/ioc4.c`, `drivers/tty/serial/ioc4_serial.c`, `drivers/ide/sgiioc4.c`
(the `linux-5.3` pin) and the 2.4 `arch/ia64/sn/io/sn2/ioc4` code (the `linux-2.4.37` pin). OpenBSD's `iof` driver
(serial, PS/2 and clock, no ATA) is listed in [openbsd.md](openbsd.md); NetBSD has no IOC4 driver. The PIC and Bedrock side of IP35 is in
[../pic/README.md](../pic/README.md).

| point | IRIX reading | public drivers | result |
|---|---|---|---|
| interrupt registers `0x0` to `0x1c` | as in the table | `ioc4_misc_regs`: error address low and high, serial and other status, enable set and clear pairs in the same order | agree |
| `other_ir` bits 1:0 | ATA interrupt and memory error written as 3 to the enable set | `ioc4_other_int`: `ata_int` bit 0, `ata_memerr` bit 1 | agree |
| error address low | bit 0 valid, bit 1 RX or TX word, bits 4:2 port number, bit 5 multiple, bits 31:6 address | `ioc4_pci_err_addr_l`: valid, `master_id:4` (bits 4:1), `mul_err`, address 31:6 | agree on valid, multiple and address; IRIX splits bits 4:1 into bit 1 (RX or TX word) and bits 4:2 (port number), Linux calls bits 4:1 one master identifier |
| control `0x20` | stores `0xf`, waits for bit 7 | `cmd_pulse:4` (bits 3:0) and `sio_diag_idle` at bit 7 | agree on the polled bit; the stored `0xf` is a four-bit field, equal to the public `cmd_pulse` width. Grade: software expectation that `ioc4_attach` stores `0xf` to `0x20` (re-read in the IP35 `ioc4.o`, sha256 `e15e32c04c3260244fb2995f636128dadc4145d4d98aded4e2bbc2caa6c941f8`) and that `hardware_init` polls bit 7; inferred that the four stored bits are the public `cmd_pulse` strobe (agreement of a width and a value, not of a decoded field); the field names are in `ioc4_extra.h` |
| `0x24` | bits 3:0 cleared at revision 79 or later on a conventional-PCI bus with speed field 0 (bus speed value 1) | `unused1` | **differ**: IRIX uses it; a shipped development header names it a PCI bus speed field (inferred) |
| serial layout | ring bases `0x300` to `0x30c` (pair order low then high), ports at `0x310` and every `0x1c`, UARTs at `0x380` and every 8 | `struct ioc4_serial`: `sbbr01_l`, `sbbr01_h`, `sbbr23_l`, `sbbr23_h`, then four 7-word ports, then four UARTs | agree |
| ring base write | high word, then low word ORed with 1 | `IOC4_SBBR_L_SIZE` 1 means 4 KB rings; the driver writes high then low plus the size bit | agree |
| reset wait | `0x20` bit 7 | `IOC4_SIO_CR_SIO_DIAG_IDLE` | agree |
| UART byte lane | line control at UART+3 | `ioc4_uartregs` puts line control first | differ in lane, as expected: IRIX is big-endian and Linux ia64 little-endian, so the lane order mirrors; all eight registers differ by XOR 3 ([byte-lanes.md](byte-lanes.md)); layouts software expectation, the lane rule inferred |
| ATA windows | `0x0` (32 bytes), `0x100` (32), `0x120` (4), `0x140` (36) | `IOC4_INTR_OFFSET 0`, `IOC4_CMD_OFFSET 0x100`, `IOC4_CTRL_OFFSET 0x120`, `IOC4_DMA_OFFSET 0x140`, `IOC4_CMD_CTL_BLK_SIZE 0x20` | agree |
| ATA interrupt indices | block indices 3 (status) and 5 (enable set) | `IOC4_INTR_REG 3`, `IOC4_INTR_SET 5`, `IOC4_INTR_CLEAR 7` | agree; and the four-byte stride |
| ATA DMA words | 32-bit stores at indices 1, 2 and 8 and at 7 (the accessor is named for a byte, but on this part it stores the whole word) in `xide_pktDMA_start`; reads of 5, 6 and 7 in `xide_pktDMA_complete` | `IOC4_DMA_PTR_L 1`, `PTR_H 2`, `DMA_CTRL 7`, `BC_DEV 5`, `BC_MEM 6`, `ADDR_H 4`, `TIMING 0` | agree on 1, 2, 5, 6 and 7; IRIX also writes index 8, which is not in the names read; indices 0 and 4 are not touched on this chip |
| DMA error read of index 4 | `xide_intr_clear` reads index 4 after index 0 and only prints it, labelled the high word | high word is at `0x4` (index 1) | **differ**; the read has no effect except a debug line, so the contract is unaffected (the routine is read in full) |

## Against SGI's Altix Linux code (linux-5.3 pin 4d856f72c10e)

SGI wrote the Linux IOC4 driver for its Altix I/O boards, where the chip sits behind a PIC. Under the evidence rule for the
Altix generation (SGI's own platform code defines what it declares) the names and layouts below are software expectation as
software definitions, never as measurements of silicon. Files read in full: `include/linux/ioc4.h` (the
miscellaneous register block), `drivers/misc/ioc4.c` (the master driver), and the register definitions and attach path
of `drivers/tty/serial/ioc4_serial.c`.

| point | this page | SGI Linux v5.3 | result |
|---|---|---|---|
| register block extent | window 0 from `0x0`, 928 bytes | `struct ioc4_misc_regs` covers `0x0` to `0x5c`: error address low and high, serial and other interrupt status, enable set and clear pairs, control, one unused word at `0x24`, external interrupt output at `0x28`, an unused word at `0x2c`, pin control set and clear, **pin data at `0x38`**, an unused word at `0x3c`, eight pin words from `0x40` | agree on every offset; `0x38` gains the name `gpdr` (register entry `gpdr` in the extra unit); `0x24`, `0x2c` and `0x3c` are unused in the SGI header (the IRIX bus-speed use of `0x24` is not in any SGI Linux file) |
| attach order | clear all enables, acknowledge both status words, write `0x146` to the command word | `ioc4_probe`: enable device and bus master (memory and master bits), then set parity-error and system-error response in the command word, then write all ones to other and serial enable-clear, then all ones to other and serial status | agree; `0x146` is the three bits Linux sets by two routes (`0x140` explicit, `0x6` through enable and master): inferred equal |
| control word | `ioc4_attach` stores `0xf` to `0x20` | `ioc4_serial.c` stores `0xf << 0` to the control word on attach | agree; the field is `cmd_pulse`, bits 3:0, the byte-bus strobe width |
| pin control | `ioc4_attach` stores `0x30` to the set word; the PROM stores `0x1000f0` | `ioc4_serial.c` sets direction bits 7:4 (`0xf0`) for the four transceiver-select pins; `ioc4_clock_calibrate` sets direction bit 0 and bit 20 | the PROM value is direction `0xf0` plus bit 20 (`GPCR_INT_OUT_EN`), the same pins as Linux; the IRIX kernel value `0x30` sets only pins 4 and 5, which is narrower than Linux's four (not a conflict: the kernel serial driver there may set the other two elsewhere; not read). Pin roles are software expectation (`GPIO_PIN_*` constants) |
| transceiver select | pin number byte 4 to 7 per port, 0 or 1 written to `0x40 + 4n` | `ioc4_set_proto` writes 0 (RS-232) or 1 (RS-422) to pin word `rs422_select_pin`, pins 4 to 7 | agree, and the 0 and 1 senses are software expectation |
| other interrupt bits | bit 6 keyboard and mouse (OpenBSD); IRIX writes `0xff800000` to acknowledge in the external-interrupt attach | `ioc4_other_int`: bit 0 ATA pass-through, 1 ATA memory error, 5:2 one serial memory error per port, 6 keyboard and mouse, 22:7 reserved, 23 external-interrupt output latch, 31:24 generic pins | agree on bit 6; the IRIX value is exactly bits 31:23, the latch plus the eight pin interrupts, so the external-interrupt attach acknowledges the output section and every pin; `OTHER_IR_*` constants carry the layout |
| serial interrupt bits | four UART pass-through bits at `0x40`, `0x4000`, `0x400000`, `0x40000000` (inferred from OpenBSD) | each port owns one byte: bit 0 TX empty, 1 RX full, 2 RX high-water, 3 RX timer, 4 delta DCD, 5 delta CTS, **6 pass-through**, 7 explicit TX complete | the four bits are the pass-through bit of each port byte: **software expectation** for the role (`SIO_IR_SRC_UART_n`) |
| external interrupt output | count 15:0, mode 18:16 with 7 toggle, bit 30 diagnostic, bit 31 value | `ioc4_clock_calibrate`: sets direction bit 0 and bit 20 in the pin control word, writes zero to the output word, then count 63 with mode 7, and polls bit 31 for rising edges over 256 cycles; one count tick is 520 PCI clocks and a half cycle lasts count plus 1 ticks | agree; new software expectation facts: the tick length (`EXTINT_COUNT_DIVISOR`), that bit 31 reads back the live output, and that writing zero is how the driver returns the block to its power-on state |
| card variants | none | `ioc4_variant` names three boards by what shares the bus: a QLogic ISP12160 at PCI slot 3 on the same bus (IO9), a Vitesse VSC7174 at slot 3 (IO10), neither (PCI-RT, with no ATA or SCSI function wired); the id table also matches PCI class code `0x0b4000` | new; the Altix 350 guide (007-4660-002, printed pages 72 and 73) says the base I/O PCI card has serial on the IO10 and SCSI on the IO9, with an Ethernet port and real-time interrupt pins on either, which fits IOC4 behind both (the guide does not name the chip); other products are not stated. The IRIX serial and ATA paths do not branch on any of this. |
| serial ring base | high word then low word ORed with 1 | writes the high word then the low word ORed with `IOC4_SBBR_L_SIZE` for 4 KB rings | agree (also stated above) |
| error address, master field | bit 1 RX or TX word, bits 4:2 port number, ATA test `(low & 0x1e) == 8` | `master_id` bits 4:1: 0 and 1 serial port 0 TX and RX, up to 6 and 7 for port 3, **8 ATA**, 9 to 15 undefined | **question** ([Error behaviour](#error-behaviour)): the Linux table agrees with IRIX on port and word but puts the ATA master at field value 8, which is `(low & 0x1e) == 0x10`, where the IRIX test compares with 8 (serial port 2 TX in the Linux table) |
| DMA byte swap | IRIX leaves Device bit 19 clear; earlier 2.4 Linux asked the PIC to swap | v5.3 `ioc4.c` and `sgiioc4.c` carry no endian call; the PIC provider only turns the swap bit on in a 32-bit mapped address when the Device register it was given by the PROM already has bit 19 set, and never sets the 64-bit swap attribute | agrees with the section below that the sense is a PROM-owned Device register value the kernel does not choose; what the Altix PROM programs for an IOC4 slot is unknown |

Unchanged by the files read here: the keyboard and mouse registers (none of them drives these), the reset values, and
the field behaviour behind every `cmd_pulse` and `diag` name. The ATA block was compared against `sgiioc4.c` in the
previous section.

## IOC4 behind a PIC: how its DMA bytes are numbered (public Linux)

Labels as above. Question: does the IOC4 take its DMA bytes in plain address order, or does it number them as an IOC3
does, big-endian across the PCI lanes, so that a set Device bit 19 (swap) on a big-endian host would scramble them?
Short answer: **the chip numbers bytes big-endian across the lanes, the first byte of a 32-bit word on lane 31:24
(inferred from four independent public facts below); on a big-endian host that means bit 19 must be clear, the
lane-preserving map, and no bridge swap is relied on.** Sources: SGI's Linux 2.4 SN2 tree
(`8ef7d46c94d54ae907217463caf30ad4de88211b`, an Itanium, little-endian host with a PIC) and mainline Linux
(`5e647d79be7717edaf9928ebd57e2d482b9e310d`, 2.6.16; `c9bace5bce3ea330dec7696e4bf54b2f48b5cba8`, earlier cited as 4.19-era). That commit's files could not be fetched when this was checked, so every line number below cited for `c9bace5` was read in the `linux-5.3` pin (`4d856f72c10e`), which holds the same driver files at the same lines (`ioc4_serial.c` 588-607, `sgiioc4.c` 406, 446, 451, 465, both confirmed there).

1. **The 2.4 SN2 IOC4 drivers ask the PIC to swap, on a little-endian host (software expectation as what the code does).**
   `arch/ia64/sn/io/sn2/ioc4/ioc4.c` line 293 calls `snia_pciio_endian_set(pci_handle, PCIDMA_ENDIAN_LITTLE,
   PCIDMA_ENDIAN_BIG)`: device little, desired big. `drivers/ide/pci/sgiioc4.c` lines 126 to 129 makes the same call under
   the comment "Enable Byte Swapping in the PIC". The routine behind it, `pcibr_dvr.c` lines 3694 to 3716, sets
   `BRIDGE_DEV_SWAP_BITS` (Device bits 20:19) whenever the two arguments differ and clears them when equal. The ring
   mapping, `sio_ioc4.c` lines 458 to 472, asks for `PCIIO_BYTE_STREAM`, with `PCIIO_DMA_A64` in the 64-bit variant, which
   sets address bit 55 (`pcibr_dvr.c` lines 2766 to 2772) or the translated-map swap. So SGI's own Linux driver runs
   IOC4 with the swapper on when the host is little-endian.
2. **The IDE descriptor table is written big-endian (software expectation).** `sgiioc4.c` in 2.4 (lines 544, 588, 594, 608), in
   mainline 2.6.16 (lines 474, 518, 523, 537) and later (the `linux-5.3` pin and `c9bace5`, lines 406, 446, 451, 465) says the scatter-gather entry
   "should be in the BIG-ENDIAN format" and stores address, length and end flag through `cpu_to_be32`. On an
   Itanium host that puts the most significant byte at the lowest address.
3. **The serial rings carry no byte conversion (software expectation).** `ioc4_serial.c` (`linux-5.3` pin and `c9bace5`) keeps each ring entry as two
   32-bit halves seen either as words or as four data bytes and four status bytes indexed alike (lines 588 to 607;
   filled at 1432 to 1453), allocates the rings with `pci_alloc_consistent` (line 1148) and has no `cpu_to_*`, `*_to_cpu`
   or swab call anywhere in the file; `sgiioc4.c` converts only the descriptor words and the table base address (lines 392, 397, 446, 451, 465), never the data bytes. Status masks use a repeated-byte pattern (line 603), so
   they carry no order. Character `i` is `data[i]` and its status is `sc[i]`, in address order; the file contains no
   endianness register or bit for the chip, and neither do `drivers/misc/ioc4.c` or `include/linux/ioc4.h`.
4. **The base-I/O chip family agrees (software expectation, other chips).** On big-endian hosts public Linux clears Device bit 19
   for the IOC3 and sets it for ordinary cards (`pci-sgipic.c` line 432; mainline `pci-ip27.c`), and OpenBSD clears it
   for IOC3, IOC4 and RAD1 (`xbridge.c` lines 2456 to 2467). The IRIX 6.5.30 IP35 `ide.o` leaves the IOC4 slot alone
   (flags zero, no 64-bit flag; see the bit 19 section above) and the PROM expects the Device registers with bit 19
   clear.

Reading them together (inferred; each step is a fact above, the combination is not stated by any source):
a big-endian host with the bit clear presents a word's first byte (its lowest address) on lane 31:24, and the IOC4 treats
lane 31:24 as its first character and the most significant byte of a descriptor word: IRIX works with the bit clear.
A little-endian Itanium host presents the first byte on lane 7:0, so SGI's Linux needs the swapper set to move it to
lane 31:24, and does ask for it (point 1) while also storing descriptors big-endian in address order (point 2). Both
hosts then deliver the same lane order to the chip. The alternative, a chip that takes bytes in address order, would
need the swapper on for the big-endian host and off for the Itanium: the opposite of both the IRIX flags and the
Linux 2.4 calls. The mainline kernels dropped the `endian_set` call; where the Device register comes from there is
not read, so they are silent on the sense.

So: the IOC4 is an IOC3-style chip, numbering bytes big-endian across the lanes inside the chip. **Unknown:** the chip's
register-level behaviour (no specification held), and the Itanium host's own lane presentation (that it puts byte 0
on lane 7:0 is inferred from the host being little-endian, not read). A bit-19 flip on the PIC therefore also flips the
IOC4's own byte order, exactly as for the IOC3 behind a Bridge.

## What the Altix PROM does to the IOC4

SHub 1 PROM 4.43 build 44607 (`snprom-4.43-44607/boot/efi/snprom.bin`, sha256 `035274812b5065bde3f1b3227a23c05637d8a13f7cab7736ddde4718d46f02eb`),
SAL runtime component, function `early_ioc4_nvram_init` (runtime link address `0x32bb0`; called from `ioc4_init` `0x32db0`), read in full in Ghidra
with the repository's IA-64 module. **Software expectation** (code read); the roles are the ones on this page.

- PCI command register: OR in `0x6` (memory space, bus master); latency timer `0xff`.
- Skipped entirely when the processor-id register holds the simulator signature (`0xaeeeeeee8badbeef`). The caller `ioc4_init` also skips
  this and the PCI set-up when config register `0x10` already reads non-zero.
- Otherwise: `0x20` <- 0, then `0x20` |= `0xf`; `0x38` <- 0; `0x30` <- `0x1000f0`. Same values as the IP35 PROM above (the 0x20 pulse reduced to the
  final `0xf`; no `0x28` access).
- No other register is touched: no serial, ATA, keyboard, byte-bus (NVRAM and clock) or interrupt register, in spite of the routine's name.
  The 10.54 EFI's IOC4 driver only runs the ATA task file ([ATA page](ata.md)).
- The PROM's board scan accepts the IOC4 at PCI device numbers 1 to 4 in 4.43 and only 0 to 2 in 10.40 and 10.54 (the error text for slot 3 and up).
- The same function runs for the IO9 and the IO10; nothing in the PROM depends on which card holds the chip.

**Against Linux (public driver files read; the hardware reading is inferred, from this page's Altix section).** SGI's `ioc4_probe`, `ioc4_serial` and `sgiioc4` touch the rest of the
block: enables and status, the serial rings and UARTs, the ATA registers, the pin words `0x40..0x5c`, and the extra
clock calibration through `0x28`. Both cards give the same register traffic; `ioc4_variant` only labels the card, and the serial and IDE
drivers skip only the PCI-RT variant. The PROM leaves the serial, keyboard, ATA and NVRAM blocks entirely to the OS. Whether the IO10 wires
the transceiver-select pins `4..7` (set as outputs by both the PROM and Linux) is **unknown**.

## Reset expectations

Unknown: the power-on value of every register, because no specification is held and no routine of IRIX, the PROMs or the public
drivers is shown to depend on one (the status bit and the PROM's configuration check below are not reset values); a read of `0x0` to `0x160` and of PCI configuration space after a PCI reset and
before any firmware write would settle it (a physical read, needing the owner's agreement). The Library holds no IOC4
document (searched 2026-12-13 for an IOC4 specification, programmer's reference and erratum).

What software does rely on, none of which is a reset value:

- `ioc4_attach` writes the control, pin-control, enable and status registers before use (see [Bring-up sequence](#bring-up-sequence)).
- Bit 7 of `0x20` must read set when no serial engine wants the bus, or the serial reset loop never ends (software expectation: `hardware_init`).
- The IP35 PROM reads `0x28` before it first writes it and tests nothing about the value (software expectation: the accesses above).
- The IP35 PROM's configuration check expects the dword at configuration `+4` to read `0x02200000` under mask `0xfff7ffff`
  (Status `0x0220`, Command 0) when its mode bit `0x40` is clear (software expectation, PROM 6.210 disassembly). Whether that
  is the power-on value, and whether revisions `0x4f` and `0x53` differ, no source says. Routes tried: the public Linux
  drivers (they only read and write the word after enable), a 2005 `lspci -v` listing of a revision `0x4f` IOC4 (no raw dword,
  after driver start), the 2009 OpenBSD Origin 350 report (revision `0x53`, no Status) and the PCI specification (no IOC4
  value). Unknown: that value; would be settled by a trace of the PROM's configuration accesses to the IOC4 before its check
  (`0x1fc42940`), or a configuration read before any firmware write.
- PCI Status bit 5 (66 MHz capable) and bits 10:9 (DEVSEL timing) are read-only by the PCI Local Bus Specification (revision
  2.1, 6.2.3), and a public `lspci -v` listing of a revision `0x4f` IOC4 shows 66 MHz capable and medium DEVSEL after driver
  start (observed on that capture; it is not a reset image).

## Interrupts

The chip has one PCI interrupt pin; ATA, the four serial ports, keyboard and mouse and the external interrupt latch all raise it
([ata.md](ata.md#4-interrupts)). Register behaviour is under [Interrupt registers](#interrupt-registers-0x8-to-0x1c-software-expectation).

- Sources (software expectation: SGI Linux field names, [linux-driver-notes.md](linux-driver-notes.md#interrupts)): the serial word
  has one byte per port (TX empty, RX full, RX high-water, RX timer, delta DCD, delta CTS, UART pass-through, explicit TX
  complete); the other word has bit 0 ATA, bit 1 ATA DMA error, bits 5:2 serial DMA error, bit 6 keyboard and mouse, bit 23
  external interrupt output latch, bits 31:24 generic pins.
- Status bits are cleared by writing 1; enables are set and cleared by writing 1 to the set and clear words. Level sources (RX
  high-water, TX empty) are masked until the ring is serviced; whether a write acknowledges them is not shown by the driver
  (software expectation, Linux).
- The OpenBSD capture of an Origin 350 lists the IOC4 at logical device 0 on interrupt 0 of the PIC's first bus (observed);
  the PIC pin the IOC4's INTA uses on an Altix 350 is chosen by the PROM and is unknown here, see [Board wiring](#board-wiring).
- Unknown: whether the keyboard and mouse interrupt is edge or level and its timing relative to an acknowledge, and whether
  the UART pass-through bit follows the UART's interrupt level or latches it; a published register description or a bus
  capture would settle it.

## Bring-up sequence

Orders below are those the code issues; each is a software expectation (shipped objects or public drivers), not a requirement
measured on silicon. Registers are named as in the [register table](#graded-register-table). Steps are grouped by purpose; the order inside IRIX attach is given after the list.

1. PCI set-up. IRIX reads the command word at configuration `+4` and writes it back ORed with `0x146`; the Altix PROM ORs in
   `0x6` and sets the latency timer to `0xff` (skipped when configuration `0x10` is already non-zero). Linux enables the device
   and bus master, then sets parity and system error response.
2. Interrupts. Write all ones to both enable-clear words (`0x18`, `0x1c`), then all ones to both status words (`0x8`, `0xc`);
   the ATA driver then writes 3 to the other enable-set word (`0x14`).
3. Control and pins. `0x20` <- `0xf`; `0x30` <- `0x30` (IRIX kernel) or `0x1000f0` (PROMs, which also write `0x38` <- 0). The IP35 PROM also
   pulses `0x20` with 1 then 0 and writes `0x28` back with bit 30 cleared.
4. `0x24`: cleared in bits 3:0 only on revision 79 or later on a bus with speed value 1 ([Control, GPIO and the unnamed `0x24`](#control-gpio-and-the-unnamed-0x24)).
5. Each serial port: write `0x80000000` to its control register, wait for `0x20` bit 7, write 0, copy the consumer and producer
   words across, program the UART, write the ring base (high word first, then low word ORed with 1), set the receive timer, set
   ring DMA enable last ([Serial ports](#serial-ports-software-expectation-hardware_init-ioc4_serial_attach-ioc4_enable_tx);
   [linux-driver-notes.md](linux-driver-notes.md#serial-ring-dma)).
6. ATA: the sequences are in [ata.md](ata.md#3-dma-engine). Keyboard and mouse: `0xc00000` to `0x200`
   ([Keyboard and mouse](#keyboard-and-mouse-software-expectation)). External interrupt: `ioc4_eiattach` order under
   [Control, GPIO](#control-gpio-and-the-unnamed-0x24).
- Order inside IRIX `ioc4_attach`, by instruction address of the census sites: revision byte read `0x2b4`, command read `0x368`
  and write-back `0x380`, `0x20` at `0x38c`, `0x30` at `0x398`, status `0x8` at `0x3b0` and `0xc` at `0x3c0`, the `0x24` clear
  at `0x554` (reached by the revision branch). Unknown: where the two enable-clear calls fall in that order; would be settled by
  reading the call sites of `ioc4_write_ireg` in `ioc4_attach`.

## DMA and descriptor formats

- Serial rings (software expectation, SGI Linux; the IRIX base writes agree): one 16 KB block per port pair, four rings in the
  order transmit of the even port, receive of the even port, transmit of the odd port, receive of the odd port, aligned to the
  block. Base bit 0 set selects 4 KB rings (the build default; 1 KB rings are a driver option). An entry is 8 bytes: four data
  bytes then four status or control bytes, one per data byte. Index masks are `0xff8` (4 KB) and `0x3f8` (1 KB); a ring whose
  consumer is one entry ahead of the producer is full. Details: [serial-dma.md](serial-dma.md#ring-pointers),
  [linux-driver-notes.md](linux-driver-notes.md#serial-ring-dma).
- ATA: a 16-byte big-endian table entry (zero, address, zero, bit 31 end flag with a 16-bit length), words 1, 2, 5, 6, 7 and 8 of
  the DMA block, and a 128-byte ending area the chip writes once its last data write has landed: [ata.md](ata.md#3-dma-engine).
  The IRIX list entries are the same 16-byte shape as the Linux ones; the IRIX 128 bytes are the ending area, not a table ([coverage.md](coverage.md)).
- Unknown: whether the chip finishes an in-flight serial transfer when ring DMA enable clears, and what a 64-bit table address does;
  would be settled by a bus capture or a published register description.

## Byte order

- DMA data: the chip numbers bytes big-endian across the PCI lanes, so on a big-endian host the bridge swap bit stays clear
  (inferred; [reasoning above](#ioc4-behind-a-pic-how-its-dma-bytes-are-numbered-public-linux)). ATA table entries are stored
  big-endian in memory; serial ring entries carry no byte conversion and are taken in address order (software expectation, public Linux).
- CPU access: every register but the UART and byte-bus windows is a 32-bit word at its plain offset; byte-wide windows move by
  XOR 3 on a little-endian host ([byte-lanes.md](byte-lanes.md#short-answer)). IRIX loads the whole word and masks for ATA task-file
  reads, and polls the numeric bit 7 of a word, not `0x80000000`.
- Unknown: the keyboard and mouse registers' effective byte order on the target bus (the public bus-space macros do not select
  one and no XBridge or PIC source names the IO9 tag and swap setting), and whether the UART and byte-bus windows
  take anything but byte accesses; would be settled by a revision-matched capture ([byte-lanes.md](byte-lanes.md#unknown)).

## Error behaviour

- PCI DMA errors (software expectation, Linux and IRIX): a bus error on ring or ATA DMA latches the address in `0x0` and `0x4`
  (bit 0 valid, bit 5 more than one, a master field in bits 4:1) and raises the other status bit for that unit (bit 1 ATA, bits
  5:2 serial port); the unit's DMA is halted. IRIX prints the port and address, writes the port's bit back to `0xc` and
  re-enables it; the IDE path latches a flag, reads the PCI command word and writes `0x146` back to it.
  [linux-driver-notes.md](linux-driver-notes.md#error-capture), [ata.md](ata.md#4-interrupts).
- ATA drive errors: word 7 of the DMA block bit 4; IRIX returns 16 from its completion when it or the memory-error latch is set.
- Serial line errors arrive as per-byte status in each ring entry and in the shadow word (overrun, parity, framing, break,
  modem-valid): [serial-dma.md](serial-dma.md#port-shadow). The IP35 PROM 6.210 serial DMA diagnostic waits for bit 7 in the four
  status bytes of one entry, then requires bits 7 and 6 (`0xc0`) in all 126 entries it compares (software expectation, PROM
  listing); Linux names the two bits data-valid and modem-valid and accepts either. Unknown: which status value a real IOC4
  writes for a loopback byte, and whether modem-valid is set on every received byte; a bus capture of the receive ring during
  that diagnostic on hardware would settle it.
- Unknown: the master-field value for ATA. Re-read of `xide_intr_clear` (`ide.o` `0x1724` to `0x172c`): it masks the error word with `0x1e` and compares with 8; that compare only selects the "ATA Error (from PCI Regs)" debug line, and the routine then writes `0x146` and acknowledges either way, so which numbering is right changes only a message, not what IRIX does. SGI's Linux header numbers bits 4:1 as 0 and 1 for serial port 0 transmit and receive up
  to 6 and 7 for port 3, and 8 for ATA; in that numbering ATA is `(low & 0x1e) == 0x10` and `(low & 0x1e) == 8` is port 2
  transmit, but the IRIX test compares with 8. The IRIX message also builds the port character from twice the value in bits 4:2,
  which for ports 0 to 3 gives characters 1, 3, 5 and 7 rather than 1 to 4. Both routines were re-read against the mask constants and the two numberings still disagree; a captured error word from an IOC4 with a failing ATA DMA would settle which holds. What the chip does with a second error while the valid bit is set, and how it answers a refused width or an unmapped offset, are unknown;
  hardware tests with a revision-matched IOC4 would settle them.

## Timing and ordering

All software expectations except where stated.

- Serial reset: store reset, then poll `0x20` bit 7 with no retry limit; it must come from the chip, not from the store.
- Ring order: fill entries, set ring DMA enable, then write the producer; base register high word then low; nothing moves until
  enable is set. Pause: store pause, poll pause state (bit 30) before UART line or modem control (`ioc4_enable_tx` does this
  with `0x20000000`).
- Before the first control write IRIX waits for UART register 5 bit 5 (3 microseconds a try). Receive timer unit 1/16000 s;
  the Linux driver sets 10 ms (160). The timer starts on the first byte after the consumer write with bit 31.
- ATA: stop then poll clear (200 tries, 1 microsecond apart), then wait up to 200 microseconds for the ending area, because a
  register read can overtake the last DMA write on an Altix ([ata.md](ata.md#3-dma-engine)).
- Clock calibration: one external-interrupt count is 520 PCI clocks; toggle mode, count 63, 256 cycles timed against the host.
- Keyboard and mouse: wait for the write-pending bit to clear before the next transmit. OpenBSD allows the busy condition to
  have ended by its next poll and specifies no completion duration.
- Unknown: how long the write-pending bits stay set, what the `0x20` pulse of 1 then 0 does and its width, bus arbitration
  latency, and transmit character timing; would be settled by a hardware capture with timing.

## Revision differences

- Revisions seen: `0x4f` (79, a public `lspci` listing) and `0x53` (the OpenBSD Origin 350 report); IRIX compares the revision
  byte with 79, so both pass the `0x24` clear's revision test ([Control, GPIO and the unnamed `0x24`](#control-gpio-and-the-unnamed-0x24)).
- Linux calls the value a firmware revision: the IDE driver requires 46 or more of the standard revision byte, and the serial driver 62 or more of the halfword it reads at configuration offset 8. That halfword is the revision byte with the programming-interface byte above it, which is zero for class code `0x0b4000`, so both read the same number (inferred)
  ([linux-driver-notes.md](linux-driver-notes.md#arbitration-and-bus-clock)).
- Unknown: what changed in the silicon between revisions (why the clear needs 79, what differs below 46 or 62); a published
  IOC4 erratum or revision note would settle it ([questions entry](../../questions/README.md): settled-unknown 2026-11-26).

## Software expectations

- "Software expectation" means what a shipped object or public driver does or defines. Nothing on this page rests on a hardware
  specification page or a measurement of the IOC4, so no register's role is graded established except the product-guide connector
  statements and the M48T35 datasheet reading on [bytebus-clock.md](bytebus-clock.md). The generated [registers.toml](registers.toml) and [registers-extra.toml](registers-extra.toml) use "established" for something narrower: that a load or store in the cited routine reaches that offset with that width (their headers say so; the 155 established rows there are access and bit-position facts, and reset values are unknown throughout). The register table here rates the role, which is why the same offset reads software expectation here and established in the toml.
- IRIX 6.5.30 IP35 objects `ioc4.o`, `sio_ioc4.o`, `ide.o`, `ioc4_pckm.o` and `ioc4_ei.o`: see the register table, the
  [Short answers](#short-answers-registers-0x20-0x28-and-the-serial-control-word) and the sections above.
- IP35 PROM 6.210: [PROM accesses](#prom-accesses-to-0x20-0x28-0x30-0x34-0x38-software-expectation-as-code-roles-inferred);
  the Altix PROM: [What the Altix PROM does](#what-the-altix-prom-does-to-the-ioc4); the PROM does not touch serial, keyboard,
  ATA or byte-bus registers on Altix.
- Linux: [linux-driver-notes.md](linux-driver-notes.md), [ata.md](ata.md); OpenBSD: [openbsd.md](openbsd.md); lane
  and clock expectations: [byte-lanes.md](byte-lanes.md), [uart-clock.md](uart-clock.md), [bytebus-clock.md](bytebus-clock.md).
- Linux serial driver set-up (software expectation, SGI Linux): receive threshold three quarters of the ring's entry count and a
  10 ms timer at initialisation; opening a port lowers the threshold to one entry; line configuration requests a two-tick receive
  timeout on a 100 Hz tick and the 16 kHz timer clock, 320 counts. Rings are four 4 KiB per pair (16 KiB) by default or four
  1 KiB (4 KiB), at region offsets `0`, `R`, `2R`, `3R`. The driver may clear DMA enable when transmit goes idle with no
  receive wanted, masks the RX threshold interrupt until the ring is drained, and pauses DMA around line and modem-control
  changes. These are the driver's set-up, not power-on state or latency.
- The L1 controller is a separate endpoint reached through Bedrock's local register interface, not an IOC4 subdevice, so a working
  IOC4 UART does not by itself show that L1 console selection or early PROM output works. Unknown: whether IRIX 6.5.30 uses UART
  PIO, serial DMA or the L1 as its active console on the target configuration; would be settled by a console boot record that
  names the path.

## Algorithms

- Receive packing (inferred, one driver comment): received bytes collect until four arrive or the receive timer expires, then one
  8-byte entry is written and the producer advances; the drain bit flushes a partial entry, and the driver skips the flush when any
  entry is already present (it never completes with fewer than two free entries).
- Ring full: consumer one entry ahead of the producer (software expectation).
- Error master decode: bit 1 RX or TX word, bits 4:2 port (IRIX) against a bits 4:1 master id (Linux); see Error behaviour.
- Clock measurement and UART divisor (software, not the chip): period = 2 x 64 x 520 PCI clocks, below 20 ns per clock means
  66.67 MHz else 33.33; divisor = (clock + 8 x baud) / (16 x baud) ([uart-clock.md](uart-clock.md)).
- No packet filter, hash or CRC is known: no register, driver or PROM access in the sources read implies one (inferred from absence).

## Errata and driver workarounds

- Linux ATA: a register read can overtake the last DMA write on an Altix, so the driver polls the ending area; later Linux port
  forces PIO because the chip does not reliably raise the interrupt at ATAPI DRQ (the port author's statement, unmeasured).
- Linux serial: the receive flush is ignored while an entry is present; interrupt status is ANDed with the enable word under a
  lock, because an enable change between reads would hide a pending source; the PCI clock is measured instead of read.
- IRIX: the `0x24` clear is gated on revision 79 and speed value 1, with no stated reason.
- IRIX debug message: the error-read in `xide_intr_clear` labels `0x10` as the high address word (it is the serial enable set
  register; the public driver puts the high word at `0x4`); nothing depends on it.
- Unknown: no published IOC4 erratum sheet is held (Library searched 2026-12-13); one would settle which of these are chip
  defects and whether others exist. The PIC's 32-bit write erratum PV854697 is the PIC's, not the IOC4's.

## Board wiring

- Serial transceiver: GPIO pins 4 to 7 select RS-232 (0) or RS-422 (1) for ports 0 to 3, and the PROMs set their direction
  (`0x1000f0`: direction bits 7:4 and bit 20, interrupt output enable). Pin 3 senses a keyboard and mouse connection, pin 0 is
  the external interrupt output and pin 1 its input (software expectation for the SGI Linux driver's use, inferred for the board wiring; the pin bytes 4 to 7 are read from the IRIX
  data, [coverage.md](coverage.md)).
- PCI placement: on an Origin 350 the OpenBSD capture shows the IOC4 at logical device 0 (observed), and a Tezro prints
  pci id 1 on widget 15 head 0 ([platforms](../../platforms/ip35/pic-option-connector-map.md)). Linux names device 3 and OpenBSD
  device 2 for the ISP12160 because the PIC occupies configuration device 0 and OpenBSD adds one, so both select PIC
  configuration window 3; Linux tells the IO9 from other IOC4 boards by finding that ISP12160 at device 3 on the same bus (a
  driver heuristic, not an identity register; software expectation). None of this identifies a chassis connector, IO9 wiring or
  the IOC4's interrupt pin.
- Connectors: PS/2 only on a base compute module's daughtercard, see [Connectors](#connectors-established-from-the-product-guides-which-device-is-attached-is-unknown).
- Byte bus: only device 0 is used (clock and NVRAM); the population beyond it is unknown ([bytebus-clock.md](bytebus-clock.md#unknown)).
- Unknown: the IOC4's PCI interrupt pin letter and the PIC pin it reaches on each board, which PS/2 connector is which port,
  which transceiver-select pins the IO10 wires, and the IO9 and IO10 serial connectors and DVD channel; a board schematic or
  a boot log listing the devices would settle them
  ([IP35 base I/O wiring](../../questions/ip35-io9-pci-wiring.md), [Altix 350 base I/O cards](../../questions/altix-base-io-cards.md)).

## Keyboard and mouse receive word, and the Onyx4 USB card

The IOC4 PS/2 receive word is the IOC3 layout as the shared OpenBSD controller code (`iockbc`) uses it: up to three received characters packed with per-slot valid bits, the IOC3-only source and
overflow fields masked off, and the pull and clamp fields of the control word (inferred; IOC4 matching IOC3 rests on the shared driver code). On an idle attached PS/2 device the line bits (4, 5, 8, 9) are probably high and the idle bits (14, 15)
probably set (inferred from the control-word layout, weak). The Onyx4 USB PCI card is documented in SGI 007-4634-002 (p. 70); the Onyx 350 USB card is on 007-4632-001 (pp. 8, 29) (observed, vendor guides).
Unknown: whether an expired receive timer over an empty serial ring raises its interrupt source; would be settled by the IOC4 specification or a hardware test.

## Further serial and keyboard facts from the datasheets

**Receive status values (inferred).** Adding up the public status-byte names (data valid `0x80`, modem valid `0x40`, DCD `0x20`, CTS `0x10`), a byte received with carrier detect and clear to send asserted would read `0xf0`, and `0xd0` with only clear to send; the PROM 6.210 loopback diagnostic masks the status to `0xc0`, which both satisfy. No source records a value read from a chip, so these are sums of names, not measurements: a bus capture of the receive ring under external and looped-back lines would settle them. Whether modem-valid is set on every
externally received byte is unknown (no source exercises it); Linux checks carrier-detect transitions on every modem-valid slot, so the reported state must be accurate.

**PS/2 control register status bits.** Control bits 0 to 5, 8, 9, 14 and 15 (mask `0xc33f`) are the bits the public names give a status role. Bits 0, 1, 4, 5, 8 and 9 are status by the public drivers' naming
(write-pending, keyboard and auxiliary data and clock line state: established as names); bits 2 and 3 (line control of the last write) and 14 and 15 (state-machine idle) are
inferred from Linux's names only, and no driver writes or relies on them. Hardware values on an idle attached device are not known, and neither is which of these bits ignore a write; a read of the control word with a keyboard and mouse attached and idle, then with nothing attached, and a write that sets each of them, would settle both.

**Serial timer.** The receive timer is the sixth word of each port's block: `0x324` for port 0, then `+0x1c` per port (`0x340`, `0x35c`, `0x378`). Bits 11:0 are the reload count and bits 27:16 the current count, ticking at 16 kHz. IRIX writes `0xa0` (10 ms) at port reset; the public Linux driver writes 160 at initialisation, and when it changes the line timeout it caps the count at `0xfff`, the largest the field holds (software expectation, Linux v5.3 `ioc4_serial.c` and the IRIX `hardware_init`). Neither reads the current count.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register inventory](#register-inventory) |
| reset values | [Reset expectations](#reset-expectations) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the IOC4 is a serial, ATA, PS/2 and pin controller with no display, texture or pixel path |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Open

- **`0x24`**: the role is inferred (bus speed field). The IP35 PROM 6.210 makes the same revision 79 and speed field 0 clear, and picks the UART clock
  from the PIC speed field, not from this register ([uart-clock.md](uart-clock.md)). Open: why the clear is gated on revision 79, the reset value and what
  values above 1 mean. IRIX clears only for bus-speed value 1 (conventional 33 MHz PCI) and never writes the word otherwise, so no software
  reaches a value above 1; a read of `0x24` right after PCI reset on a 33 MHz and a 66 MHz bus, on revisions below and above 79, would settle the reset value and
  the field.
- **ATA DMA block**: roles are a software expectation from the Linux driver and the IRIX accesses agree ([devices/ioc4/coverage.md](coverage.md));
  index 8 is the end-of-transfer flag area, not a second table. `xide_pktDMA_complete` (IP35 `ide.o`, read in full above) does not wait on that area and never reads index 8: its only wait is the poll of index 7 bit 1 clear, up to 100 reads (software expectation); `xide_intr` scans the area for a positive byte, up to 30 passes, then clears it ([coverage.md](coverage.md)). The ending area's contents beyond "non-zero when the engine is done" are unknown.
- **ATA error line**: the interrupt service is read in full (the `xide_intr_clear` entry above): mask 3 on the other-interrupt word, bit 1 the memory error, and the `(low word & 0x1e) == 8` test only selects a debug line. What is left is that the compare value 8 (which only picks a debug line) differs from where the public driver's table puts the ATA master (a field that masks to `0x10`). The two request words at +0xa4 and +0xa8 are the leading and trailing byte counts of a block-size rewrite ([devices/ioc4/coverage.md](coverage.md)).
- **Ports 1 to 3 GPIO pins** are 5, 6 and 7 (extracted; devices/ioc4/coverage.md). The other words of the 0x28-byte per-port record (nine words before the pin byte) are not read.
- **`ioc4_error_handler` and `ioc4_intr`/`ioc4_intrd`** are read for their accesses only.
- **Interrupt dispatch (software expectation, IP35 `ioc4.o` `ioc4_intr` at `0xa2c`, `ioc4_pending_intrs` at `0x14c` and the connect calls, read in full).** The dispatcher handles two words in turn: word 0 is `sio_ir` ANDed with its enable set, word 1 is `other_ir` ANDed with its enable set and with `0xfffffffc` (so `other_ir` bits 1:0, the ATA error bits, never reach it). It walks the handlers registered for that word, calls each whose registered mask meets the pending bits, then removes those bits and prints a diagnostic for any bit nobody claimed. The masks come from the registering calls: the serial driver (`sio_ioc4.o`, in `sduart.a`) claims `sio_ir` `0xff`, `0xff00`, `0xff0000` and `0xff000000` for ports 0 to 3 (a byte per port) and `other_ir` `0x4`, `0x8`, `0x10` and `0x20` for ports 0 to 3 (bits 2 to 5); the keyboard and mouse driver (`ioc4_pckm.o`) claims `other_ir` `0x40` (bit 6); the external interrupt driver (`ioc4_ei.o`) claims `other_ir` `0x2800000` (bits 25 and 23). The ATA error line is taken by the disk driver's own clear routine on mask 3, not through this table. Not read: the rest of the per-port record words.
- **Keyboard and mouse control bits 2, 3, 14 and 15**: names only (see Keyboard and mouse). Their behaviour is not settled by any source here.
- **Serial pass-through bits**: the role is a software expectation from the SGI header (`intr_pass`, bit 6 of each port byte; see the
  section on SGI's Altix Linux code). Open: whether the chip raises the bit from the UART interrupt level or latches it; a
  published register description would settle it.
- **Error address master field**: [Error behaviour](#error-behaviour).

## Evidence check: Altix SN2 cross-check and comparison table

Independent review on 2026-11-14 by a reviewer who did not write these pages. Revisions: chips commits 4924130..b536f7d, read at main 15a5a4e484. Grading rule: the SN2 paragraph of the evidence order in `retools/tools/README-analysis.md` (SGI's Linux platform code ranks first for this generation, and a fact it defines is `established` as a software definition). Sources: the Linux v5.3 files the page cites, fetched singly from the tagged tree (`drivers/misc/ioc4.c` and `include/linux/ioc4.h` at v4.19, where they still exist).

**Reviewed commits.** The one changed row of the interrupt and error comparison table ("card variants"), in e7a9bc0, and the whole `questions/altix-io-sn2-cross-check.md` as of b536f7d.

**Checked.** `ioc4_variant` in `drivers/misc/ioc4.c` (v4.19): IO9 is an IOC4 card with a QLogic ISP 12160 at slot 3 of the same bus, IO10 is one with a Vitesse VSC 7174 at slot 3, PCI-RT has neither; the class code in the id table is `0x0b4000` under mask `0xffffff`; the sgiioc4 module is requested for every variant but PCI-RT. These match the row and the claims in the cross-check questions file. The error master-id question was also checked against `include/linux/ioc4.h` (v4.19): the field is bits 4:1 and value 8 for ATA is `(low & 0x1e) == 0x10`, as stated. The questions file's other entries were checked against their sources too: master-id (above), the PV854697 header note, the TIO chiplet comment against the SHub 2 macro, the TIOCA overlap and the TIOCE M40S window; the PROM-side claims of the 32-bit write question were not re-read. The Altix 350 guide pages cited in the row were not re-read: we hold them as a different printed range (`references/documents/INDEX.md` lists printed pp. 66 to 72 for revision 002), so the "pages 72 and 73" citation is unchecked here.

**Meaning of MIPS-side entries.** Unchanged: the diff is a single table cell that gains the Altix 350 sentence; the IRIX column and every other row are untouched.

**Findings.**
- Judgement, left: the row says the guide fits "IOC4 behind both" IO10 and IO9. The driver supports that for the IOC4 plus companion-chip pairing, not for the guide; the row already says the guide does not name the chip. Wording is accurate.
- Judgement, left: the INDEX lists pp. 66 to 72 and 105 to 107 for 007-4660-002; the question file cites pp. 72 and 73. One of them should be reconciled by whoever next opens the guide.

**Cleared scope.** The card-variant row and the driver claims it makes. Not cleared: the guide page citation.

## Field layouts and SGI Linux driver notes

Independent review on 2026-11-15 by a reviewer who did not write these pages. Revisions: chips commits eaceba1, 3038dc9, 46ebe57 and 23e3238 (parent 7d9a943). Sources re-fetched at Linux v5.3: `include/linux/ioc4.h`, `drivers/misc/ioc4.c`, `drivers/tty/serial/ioc4_serial.c`, `drivers/ide/sgiioc4.c`. No binary was read: every claim in these pages rests on the Linux files, so Ghidra was not needed; the IRIX cross-references (`xide_pktDMA_*`, the PROM value `0x1000f0`) predate these commits and were not re-derived.

**Confirmed (more than 60 facts, each against the file).**
- Register map of `ioc4_misc_regs`: offsets 0x0 to 0x40 and the stride of `gppr`; serial block at 0x300 (base pairs, seven words per port, UART at 0x380); ATA command 0x100, control 0x120, DMA block 0x140 with indices 0 to 8; interrupt words at 0x8, 0xc, 0x10 to 0x1c.
- Field layouts: error address low (valid 0, master id 4:1, multiple 5, address 31:6), serial interrupt byte (all eight bits), other interrupt (bits 0, 1, 5:2, 6, 23, 31:24), arbitration control (strobe 3:0, requester 6:4, bit 7, ATA bits 8 and 9), external interrupt output (count 15:0, mode 18:16, diag 30, value 31), generic pin control (dir 7:0, edge 15:8, enable 20), serial control bits, receive timer fields, receive consumer arm bit, shadow bits, ring status and control bytes, ring-size bit, producer and consumer masks, scatter entry length word (end flag bit 31, 16-bit length), ATA DMA control bits 0 to 4.
- Constants: 520 clocks per count, calibration count 63, 256 cycles, 25 to 75 MHz limits and 66 MHz fallback, 1/16000 s timer unit and 160 for 10 ms, UART clock choice and divisor formula, class code 0x0b4000, firmware revision limits 62 (halfword at config offset 8) and 46 (revision byte), `0x146` PCI command write-back, `0xf` strobe write, 0x03 enable-set at ATA attach.
- Behaviour: reset sequence order in `port_init`, ring layout (16 KB block, four rings in the stated order, 8-byte entries), full-ring red zone, drain handling and the arm-then-drain rationale, interrupt handler pattern (mask owned bits, run, re-enable), level handling of rx high, scatter list build (64 KB splits, big-endian, last-entry flag), end-of-transfer area (128 bytes cleared, polled for non-zero), stop-then-poll sequence, probe-time mask and acknowledge of everything.

**Mechanical fixes made in this commit.**
- `linux-driver-notes.md`: the error-capture order was stated as acknowledge-then-read for both drivers; the IDE driver reads the address first and acknowledges afterwards. Fixed.
- `linux-driver-notes.md`: the ATA byte-count comparison was misdescribed ("compared; a difference of more than 8 is reported"); the driver only warns when a low nine-bit remainder is non-zero and the device count exceeds the memory count by more than 8. Fixed.
- `linux-driver-notes.md`: "reading the ATA status register clears the bits as a side effect" overstated the driver, which clears them itself by writing 3. Now says the chip-side behaviour is unknown.
- `registers-extra.toml`: `ATA_DMA_CONTROL` said "byte accesses" (the Linux driver uses 32-bit accesses); `ATA_DMA_LIST_HIGH` and `ATA_DMA_LIST_LOW` docs said the SGI driver's "packet-DMA start routine" writes them, which is an IRIX routine. Now say what the Linux driver does (writes the low word only) and point to `coverage.md` for IRIX.
- This page: the ATA DMA block row still said "6 inferred" and asked for a Linux check that the new pages performed; updated to established, with the result of the check (indices 0, 3 and 4 are defined and never accessed). The page's grading has since moved these roles to software expectation (Software expectations section).

**Findings not fixed (judgement).**
- `SIO_IR_PORT_WORD` text and the notes state that transmit empty is a level source masked until serviced; the driver only masks it, and whether a write acknowledges it is not shown. The field table marks it inferred; the notes paragraph does not.
- `GPCR_WORD` `dir` is described as 1 = output. The header comments say only "pin direction"; the driver comments call the mode-select pins outputs when set. Reasonable, but derived from comments rather than a stated polarity.
- Several fields are graded established when they are header names only (for example `diag` in the external interrupt word and `rx_ring_cts`). The grade says the layout is the vendor's; what the chip does is unknown and the descriptions say so.
- Reset values: none are stated by the Linux files, and none are claimed. Correct, but the field tables carry no reset column at all.

**Cleared scope.** The field layouts in `registers-extra.toml`, the constants and `linux-driver-notes.md` as statements of what the SGI Linux v5.3 drivers define and do. Not cleared: any IRIX or PROM cross-reference (not re-read), and chip behaviour beyond what a driver shows.

## Evidence check: the Altix PROM section

Independent review of the section "What the Altix PROM does to the IOC4" (chips commit 80f1819). The 4.43 SAL runtime
decompile confirms every register write listed (command `|= 6`, latency `0xff`, `0x20` pulse to `0xf`, `0x38` zero, `0x30`
`0x1000f0`), the simulator skip, and that the routine touches nothing else. Added: the caller skips it when config `0x10`
is already non-zero. The Linux statements were re-read at v2.6.18 (`ioc4_variant`, serial and IDE attach skip PCI-RT only).


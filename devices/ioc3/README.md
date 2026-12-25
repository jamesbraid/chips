# IOC3

Also asked for as: IOC3, base I/O controller, BaseIO IOC3, Super I/O (the serial and parallel part it fronts), `ioc3` (IRIX and Linux), `ioc` and `iec` (OpenBSD chip and Ethernet), `ef` (IRIX Ethernet driver), the SGI part `099-0126-003` (LSI Logic `L2A0366`, silicon revision C), and by board: IO6 and IO6G BaseIO, MIO, MENET, the Origin 200 and Octane system boards, IO7 of the I-brick, IO8 of the Origin 300 and the Fuel I/O.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no specification is held). Builds read: IP27 (the primary build: the offsets cited below are its), IP30 and IP35. PCI I/O controller of the Origin
200/2000 BaseIO, Octane (IP30) and Origin 300-class (IP35) base I/O boards: two serial ports with ring-buffer DMA, a 10/100 Ethernet MAC with an MII, a keyboard and mouse port, a parallel port, a
one-wire port, general purpose I/O pins and an external interrupt input and output. The three carry byte-different copies of
the same driver objects; the IP27 offsets are cited (from the `IP27boot` objects) and the other two agree unless a difference is stated.

Every fact below was read from the IRIX 6.5.30 driver objects `ioc3.o` (attach, interrupt enable, subdevice mask),
`sio_ioc3.o` (serial, a member of `sduart.a`), `if_ef.o` (Ethernet), `ioc3_pckm.o` (keyboard and mouse), `ioc3ei.o`
(external interrupt), `nic.o` (one-wire) and `ecpplp.o` (parallel port). They are relocatable objects, so a routine is
cited as `name` at its offset in the object. The public Linux and OpenBSD drivers were read afterwards, to report
agreement and conflict, never to supply a fact; the register names used here are the public Linux names for the offsets
the code reached (see "Against the public drivers").

Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`), config
[`tools/configs/ioc3.json`](../../tools/configs/ioc3.json), header [`generated/c/ioc3.h`](../../generated/c/ioc3.h). IOC4, the
later chip of the same family, is in [../ioc4/README.md](../ioc4/README.md).

## What this census covers, and what it does not

- The drivers reach the chip through pointers kept in per-device records, not through accessor routines. The scan seeds
  each record as a base (the record's own fields are not registers; `record_skip_above` in the config drops them) and
  follows the pointer fields the attach routines store: `ioc3_attach` (returns 0 or -1) keeps the window pointer at record +24 and the
  configuration-space pointer at +16, and the serial, Ethernet and keyboard objects keep their own copies. The census
  reaches **65 register rows from 760 access sites** (the three builds summed; [census.md](census/census.md) has the current figures). Configuration-space rows appear at
  `0x200000` plus the configuration offset.
- Read by hand below because the scan does not follow them: the keyboard and mouse data registers (`pckm_pollcmd` picks
  one of four offsets by port and the scan loses the join), the parallel-port registers (`ecpplp.o` adds the `0x20000`
  window offset in a register-to-register add), the one-wire register (its pointer arrives as an argument), and the
  second serial port, which repeats the first at fixed distances (see "Serial ports"). Per-port families are recorded at
  port A.
- Census rerun (2026-11-10): `ecpplp.o` is now seeded (its routines load the window pointer from their own record, `ld` at
  record +24, like the attach routines), so the parallel-port DMA registers `0x80` to `0x98` and the parallel-port data
  control and extended control bytes (`0x20152`, `0x2015a`) are census rows and generated defines; the other IOC3 rows
  gain their `ecpplp.o` sites. Still not census-visible, and carried by `generated/c/ioc3_extra.h`: one-wire `0x30`, where
  `nic_access_mcr32` (`nic.o`) receives the register address as an argument, so no window pointer reaches its accesses and
  seeding it with `0x30` would assume the answer (the routine is shared with the Hub and Bridge drivers); and keyboard and
  mouse `0xa0` to `0xac`, where `pckm_pollcmd` (`ioc3_pckm.o`) stores through a per-port pointer chosen at run time.
- No routine reads a reset value before writing it. The only declared source is a default table in an IRIX diagnostic; see [Reset expectations](#reset-expectations).

## Unresolved window-pointer sites (triaged)

The scan lists each call that passes the window pointer in an argument register when the callee is not seeded
(`unresolved.tsv`, summed into [census.md](census/census.md)). The report's "151 rows" counts one per
argument register that still holds the pointer. The calls are 119 distinct ones: 50 in IP27, 19 in IP30 and 50 in IP35 (census scan of the listed objects). Each callee
below was read in the IP27 build (the kernel `unix`, or the `nic.o` object for the two `nic_` routines), and in the IP30
build where the same routine exists. The IP35 builds have no kernel in the tree, so a routine named only there rests on
the IP27 body and is inferred.

| callee | calls (IP27 / IP30 / IP35) | what the body does with the pointer | grade |
|---|---|---|---|
| `flushbus` | 4 / 3 / 4 | IP27: `sync` and return; the argument is never read. IP30: two dummy loads, at `0xffffffffaff50000` (the HEART register at offset 0x50000) and `0xffffffffb8000000` (HEART widget 8, offset 0), then `sync`. Neither is an IOC3 access. | established (IP27, IP30); IP35 inferred |
| `spl7` | 10 / 0 / 10 | Reads CP0 Status, ands it with `0x100a5`, returns the old Status in v0. The `mtc0` in the return's delay slot writes the masked value. The argument is never read. | established (IP27); IP35 inferred |
| `us_delay` | 3 / 3 / 3 | Takes a microsecond count in a0. IP27: scales it by 1.25 and busy-waits on a counter doubleword read through a literal-pool pointer. IP30: a calibrated loop (the count times 904 is stepped down by a factor word loaded from the low kernel address `0xffffffffffffc4b8` after each ten-step inner loop), with no counter read. The scan's pointer is in a2, which neither build takes as an argument (the IP30 call sets a0 to 1 in its delay slot). The window is not read. | established (IP27, IP30); IP35 inferred |
| `qprintf` | 1 / 1 / 1 | Saves its argument registers to its frame and calls through a function pointer (`jalr`) with a pointer to them. It does not dereference an argument. | established (IP27); IP30, IP35 inferred |
| `hub_check_pci_equiv` | 2 / 0 / 2 | Takes two addresses. It returns 0 unless `hub_check_window_equiv` accepts them (that routine compares bits 31:24 of both, or accepts when `hub_check_is_widget0` holds for both; the latter was not read) and their low 24 bits are equal; then it passes bits 39:32 of each to `check_nasid_equiv` and returns its answer. It only compares the two values, and its own memory accesses are frame slots, so it never dereferences the window. The IP30 kernel has no such routine. | established (IP27); IP35 inferred |
| `hwgraph_path_add` | 1 / 1 / 1 | Hardware-graph path work through the hwgraph routines. The fact sheet lists its own memory accesses as kernel data words, frame slots and one store to its third argument; the window is not read. | inferred (body not read in full) |
| `sio_unlock_port` | 1 / 0 / 1 | Loads the lock record that the port record's field at `+32` points to, tests bit 1 of the flag byte at record `+28`, clears that bit and calls `mutex_spinunlock` with the saved level from `+24`; when the bit is clear it clears bit 2 and calls `mutex_unlock` on the record `+8`. The window is not read. The IP30 kernel's copy is the same code; the IP32 `serialio.o` copy (84 bytes) reaches a 32-bit lock record at `+16` of the port record, clears the same two flag bits at record `+16` and calls `splx` or `mutex_unlock`, with no `mutex_spinunlock`. | established (IP27, IP30, IP32); IP35 same object bytes as IP27, inferred |
| `nic_ioc3_vertex_info` | 1 / 1 / 1 | Takes the vertex in the first argument and two window pointers: the second is window `0x30` (one-wire control) and the third window `0x34` (GPIO control set). When the third is nonzero it stores `0x200000` through it, a write to the GPIO control-set register that sets bit 21; it then calls `nic_vertex_info_set` with the vertex as the third argument. The second pointer is passed on unchanged to `nic_vertex_info_set`, which was not read. The same bit is set by `nic_get_eaddr` (below), and the public Linux driver writes its one-wire enable bit to the same register before using the one-wire port, so the bit is inferred to be the one-wire enable. | established (IP27, store and arguments); IP30 same code at its address, read; bit meaning inferred |
| `nic_get_eaddr` | 1 / 1 / 1 | Takes the one-wire pointer (window `0x30`) in the first argument, the GPIO control-set pointer (window `0x34`) in the second and an output buffer in the third. When the second is nonzero it stores `0x200000` through it (the same bit as `nic_ioc3_vertex_info`), then calls `nic_eaddr` with the one-wire pointer, up to twice while it returns nonzero, and prints a message on a final failure. The one-wire access lies below `nic_eaddr`, which was not read, so the link to the one-wire register is inferred. | established (IP27 store and call sequence; IP30 same code, read); one-wire link inferred |
| scan-indirect, named by relocation (`ecpplp.o`) | 7 / 7 / 7 | The scan reports `jalr` through a register, but the relocation that built the register names the callee, at the same addresses in all three objects. `ioc3_write_ireg`: `plp_dma` `0x2f30`, `plpintr` `0x26c0`, `0x2780`, `0x280c`, `0x2828`; it takes a record, bit mask and operation in a0 to a2. `mutex_unlock`: `plp_dma` `0x2ee0`. `us_delay`: `plp_dma_reset` `0x3164`. The window pointer the scan saw is in a register none of the three takes as an argument. | established |
| indirect | 19 / 2 / 19 | A call through a function pointer loaded from a driver table: IP27 `ioc3_read` loads `80($2)` into `$6` and calls `jalr $6`, after a compare with the constant `0x53435241`. The target is set at run time and no body is read here. | unknown |

The 40 indirect calls sit in the serial driver (`ioc3_serial_intr` 19, `ioc3_read` 6, and two each in `ioc3_open`,
`ioc3_enable_hfc`, `ioc3_serial_kill`, `ioc3_unmap`, `set_DTRRTS` and `hardware_init`) and in the interrupt dispatcher
(`ioc3_intrd`, 3). Their targets are unknown. A route is to trace each table's store at attach time.

## Short answers

Answers to the questions asked most about the IOC3 (Origin 200/2000 BaseIO, Octane system board, Origin 300 and Fuel I/O, I-brick IO7), grouped by topic. Ratings: **established** means read in the shipped IRIX
driver source or the shipped objects and PROM diagnostic source; it says what a guest or the firmware does, not a measurement of the chip. **Inferred** and **unknown** are as in [AGENTS.md](../../AGENTS.md).

**Registers the serial and reset code touch**

- **`+0x28` is the SuperIO control register.** Bit 0 resets the SuperIO block. Bits 7:1 and 14:8 hold the DMA poll addresses of the two UARTs (the byte offset divided by 8, so `0x178` is `0x2f` and `0x170` is `0x2e`). Bits 18:15 set the byte-bus strobe length. Bits 21:19 name the internal requester that currently wants the PCI bus (0 transmit A, 1 receive A, 2 transmit B, 3 receive B, 4 parallel port; the Ethernet engine is not shown) and bit 22 reads 1 when no such requester is active. Bits 22:19 are read-only. The attach code stores `0x7ae5e` (both UART bases and a strobe length of `0xf`). **Established.** The reset wait in the serial driver writes the reset word `0x80000000` to port A's control register (`+0xb8`) and then reads `+0x28` until bit 22 is set or the requester field is 4 or more; with the field at 0 to 3 and bit 22 clear it waits (a stored `0x7ae5e` reads as requester 0, "transmit A", so it never leaves the loop unless the model reports idle). A model must therefore report bit 22 set whenever its serial engines have no pending PCI request. **Established** (driver source). The same loop is in the 6.5.30 IP27 kernel set's serial object: the port reset routine (at object offset `0x7b4`) reads `+0x28` in a loop at offsets `0x808` to `0x838`, with the same exit tests (read from the disassembly with relocations). **Established** (shipped binary).
- **`+0x2c` is the interrupt-output register**, not part of the serial engine: bits 15:0 pulse interval, 18:16 mode (0 low, 4 high, 5 one pulse, 6 repeated pulses, 7 toggle), bit 30 diagnostic, bit 31 current output. It neither gates nor reports serial DMA. The firmware's serial DMA diagnostic clears bit 30 with a read-modify-write before it starts, so a read must return and a write must keep the other bits. **Established** (header and diagnostic source).
- **PCI Command/Status reset values the firmware's configuration diagnostic expects.** It reads the 32-bit word at configuration offset `0x04`: IOC3 `0x02800000`, QLogic ISP1040 `0x02000000` (command bits 0, status bits 0x0280 and 0x0200: device-select timing medium, plus fast back-to-back capable on the IOC3). It also reads offset `0x08` (revision and class, printed only) and offset `0x10` (base address): IOC3 expects 0, ISP1040 expects 1 (I/O space indicator). It then writes a pattern to the base address register and reads it back (IOC3 `0x5a500000`, the upper 12 bits must stick; ISP1040 `0x005a5a5a`, the low 24 bits must match; the IOC3 pattern is cleared afterwards). Nothing else in configuration space is checked. **Established** (PROM diagnostic source; the check runs against the Bridge's per-slot configuration window).
- **Where a kernel address from an emulator run falls.** A debugging session on an emulated Origin 200 reported a stall at kernel address `0x189bf4` and another at `0x18c690`. The addresses can be placed in the held kernels if read as link addresses `0xc000000000189bf4` and `0xc00000000018c690`. In the linked 6.5.30 `IP27/unix` they fall in `mrtryaccess` (`+0x18`) and `sv_bitlock_timedwait_sig` (`+0x40`), so the run did not use that kernel. In the 6.5.30 miniroot kernel `6.5.30/miniroot/unix.IP27` (sha256 `cbdb02ea5d334eca...`) the nearest symbols below them are `ring_dmatrans` (`+0x7e0`) and `ioc3_serial_kill` (`+0x2394`, so a function with no symbol lies between); the kernel the run used is not recorded. The two are `0x2a9c` apart. In the shipped 6.5.30 IP27 serial object that is consistent with the first being inside the port reset routine and the second inside the early console write routine (object offsets `0x7b4` to `0xa58` and `0x32a4` to `0x33f8`, `0x2af0` apart). If `0x189bf4` is the reset routine's `+0x28` wait loop, `0x18c690` is the console write routine's entry. That is an inference from spacing alone. **Inferred.**

**What the IRIX driver does with the serial ports**

- **Console output before the full serial driver is up** is polled: the early console write routine first pauses the ring engine if it is enabled (stores the pause bit, `0x20000000`, into port A's control register and spins until the pause-state bit, `0x40000000`, reads back set, with no timeout), then for each byte waits for line status bit 5 (transmit holding register empty) and writes the byte to the UART transmit register. So the transmit-empty bit must go high after each byte, and the pause-state bit must latch after a pause write while ring DMA is enabled. Other driver paths bound the same spin at one million tries and give up. **Established** (driver source). Once the serial driver is attached, console output goes through the transmit ring instead: the driver posts entries, enables ring DMA and the engine feeds each byte to the UART's transmit register, so a model must move transmit-ring bytes to the UART (and from there to the port) for the console to show anything.
- **Ring DMA enable (control register bit 28, `0x10000000`).** The driver's reset leaves it clear: it first writes bit 31 (reset), then 0, then the receive threshold (384, three quarters of the ring) plus the high-speed polling bit. It sets bit 28 when it posts transmit data, when it needs the receive engine (a data-ready or carrier-change notification is requested), and for a receive drain, and clears it when neither transmit nor those notifications are needed. With transmit disabled it fills the ring but does not start it. So bit 28 is set whenever the console has output or input pending, and clear at idle. **Established.**
- **16550 receive interrupt.** The driver clears the interrupt-enable register (`IER`) at reset and never sets it again: it receives through the ring engine and the serial interrupt bits in `+0x1c`, not through the UART. **Established.**
- **Loopback (MCR bit 4).** IRIX writes 0 to the modem-control register at reset and its DTR/RTS routine changes only those two bits, so loopback is off. Only the firmware's serial DMA diagnostic sets it (together with ring DMA enable) to send a pattern through the transmit ring and back to the receive ring. **Established.**
- **Carrier and CTS** come from the shadow register (port A `+0xd0`, port B `+0xec`), not from the byte-wide modem status register: bit 23 is DCD, bit 20 CTS, bits 19 and 16 their change flags; bits 7:0 mirror the line status (bit 0 data ready ... bit 5 THRE, bit 6 TEMT) and bits 28:24 the modem control (DTR 24, RTS 25, OUT1 26, OUT2 27, loop 28). The driver also writes the shadow to echo the modem-control value. With carrier notification on, a change posts a receive ring entry carrying the DCD and CTS state bits. **Established.**
- **Ring layout.** One 16 KB block in memory holds four 4 KB rings in the order transmit A, receive A, transmit B, receive B; the base is written as the high word to `+0xb0` and the low word, ORed with 1 (4 KB rings), to `+0xb4`. Each ring entry is 8 bytes: four data bytes and four control or status bytes. Transmit control byte: `0x40` data valid, `0x20` interrupt when this byte is sent, `0x80` write the data byte to the modem-control register, `0xc0` delay for that many milliseconds. Receive status byte: `0x80` data valid, `0x40` modem state valid, `0x20` DCD, `0x10` CTS, `0x08` break, `0x04` framing error, `0x02` parity error, `0x01` overrun. The producer and consumer registers hold byte offsets into the ring in steps of 8 (mask `0xff8`), so a ring index is nonzero as soon as the first entry is posted and the engine must read at ring base plus that offset. **Established** (driver and header source).
- **Where the ring address comes from.** The driver asks the I/O layer for a 64-bit direct address of the 16 KB block (no 32-bit mapped window, no page-table entries): the address returned is the physical address with the Hub target in the top nibble, with no attribute bits. The Bridge's virtual (page-table) addressing is only used when a caller asks for the virtual attribute, and neither the ring nor the Ethernet buffers do. So the IOC3's ring reads do not go through the Bridge's page-table translation at run time. **Established** (driver and Bridge code source).
- **Bus-master enable.** The IOC3 attach code ORs bus master (`0x4`), memory space (`0x2`), parity response (`0x40`), system-error enable (`0x100`) and drop-on-parity-error (`0x8000`) into the PCI command word, before it programs the serial block and long before any ring is walked. So master is set when IRIX drives the rings; the firmware also sets it. **Established.** Whether the real serial engine would reach memory with master clear is **unknown**: no source says, and the control register's requester field lists the serial engines as internal PCI requesters, which suggests they are gated like any other master (**inferred**). Settled by clearing command bit 2 on hardware and enabling a ring.

**Ethernet and DMA**

- **Receive ring entries.** Each is one big-endian 64-bit word holding the 64-bit direct bus address of a buffer: the Hub target widget in bits 63:60 and, from the mapping flags, attribute bits in 59:56 (IRIX asks for the data channel, which sets prefetch and clears barrier). IRIX writes the barrier attribute (high word `0x01000000`) into the receive barrier register at `+0x108` on Origin and Octane. Linux builds each entry from the buffer address with the barrier attribute (bit 56) forced on, on Bridge systems. OpenBSD stores the bare bus address from its DMA map, which is `0x80000000` plus the offset in the Bridge's 32-bit direct window, with no attribute bits. So a model must take the entry as an address that may carry the target and attribute bits and mask them. **Established** (all three drivers read).
- **Byte swap.** None of the three guests asks the Bridge to byte-swap the IOC3's DMA: Linux and OpenBSD clear the Bridge device swap bits for the IOC3, and IRIX's mappings carry neither swap flag. The ring and descriptor words are written by the drivers in big-endian layout as is, so the IOC3 must be exempt from a Bridge swap unless a guest sets a swap bit. **Established**; the reset value of the swap bits is unknown.
- **Node number in a DMA address.** IRIX hands the physical address to the Bridge unchanged, and in the memory mode IRIX uses on the Origin 200/2000 the node number is bits 39:32 of that physical address (4 GiB of address space per node), so node 1's memory is at 4 GiB. IRIX source never calls bit 38 a node field. See the [Bridge page](../bridge/README.md). The firmware's serial DMA diagnostic builds the ring base from the physical address bits 39:32 and the Hub's widget number in bits 31:28 of the high word, using a node-local physical address with no node number; whether a node-1 Hub reads that as its own memory is **unknown**.
- **Firmware serial DMA diagnostic on a second node.** The "Timeout on uartA dma" / "uartB dma" lines come from the firmware's serial DMA test: it resets the SuperIO block (`+0x28` bit 0), clears `+0x2c` bit 30, writes `+0x28`, puts both UARTs in internal loopback (MCR bit 4) and fills the transmit rings with 126 entries, writes `127 << 3` to each transmit producer register, programs the ring base and enables DMA, then waits up to 50,000 times 100 microseconds for the last receive entry of each port to show valid in memory. It fails when the receive ring never gets written. It exercises the whole serial block. **Established** (diagnostic source).

**Keyboard and mouse**

- **How the Octane PROM decides there is no PS/2 keyboard.** It reads each port's data register for a valid power-on result (`0xaa` pass, `0xfc` fail), and if none is there sends the ID command (`0xf2`) and polls up to 25 times at 1 ms for acknowledge (`0xfa`), `0xab`, then the keyboard ID (`0x83` or `0x47`). A port that answers nothing is empty; no status bit or self-test result is consulted beyond that data. If no keyboard is found and the console is graphics, the power-on diagnostic fails ("Keyboard diagnostic *FAILED*" and "Diagnostics failed. [Press any key to continue.]", which waits on the console input) unless the environment variable `nogfxkbd` is `1`, which makes the PROM treat the first port as a keyboard so the test passes; `diagmode=dc` continues without waiting; a console set to serial skips the keyboard failure. **Established** (PROM source), and so a real Octane does not fall back to serial on its own with graphics fitted.
- **A fresh clock chip.** On the Origin 200/2000 the time chip is on the byte-bus select 0 (an M48T35 or a DS1386, told apart at run time by IRIX and the PROM, not a DS1687; see [DS1286 and DS1386](../ds1286/README.md)). OpenBSD's "DS1742W" label for what it finds there names a driver, not a part. The Octane's clock is a DS1687 (the DS1685 die in a package with crystal and cell, one register set; [DS1685](../ds1685/README.md)).

**IO7.** IO7 carries an IOC3: the I/O diagnostics guide (108-0264-004, printed page 2-5) says the IO7 test "verifies all of the IO7 hardware that is embedded on the motherboard of an I brick (IOC3, USB, and IEEE 1394 [FireWire] components)" and section 1 "verifies the IOC3 hardware ... SSRAM, parity on SSRAM, PHY, and external loopback"; its option table lists "test the IOC3 hardware (slot 0)". Figure 3-12 of the Technical Configuration Owner's Guide (007-4311-002) names no chip. **Established** for the guide text. See [the IP35 clock page](../../software/firmware/ip35/prom-tod-clock.md).

## What identifies the chip (established)

- `ioc3_init` (`ioc3.o` `0x2a8`, read in full) registers the PCI driver for vendor 4265 (`0x10a9`), device 3, and makes
  three `nic_vmc_add` calls (one-wire identity tables). No driver probes an identification word: they are attached by
  that registration.
- `ioc3_attach` (`0x338`, read in full; it returns 0, or -1 when either mapping fails) maps configuration space (the PIO call's space argument is 7, length 72 bytes) and
  base-address window 0 (space argument 8, offset 0, length `0x20180`). The first covers the PCI header and the words at
  `0x40` and `0x44`; the second covers the registers below and the super-I/O byte registers at `0x20000` and up. Which
  spaces the numbers 7 and 8 name is inferred from what the code stores through each pointer (the standard PCI command
  and latency words through the first).
- Revision: `if_efattach` (`if_ef.o` `0x2fc`) reads the configuration word at `0x8` and keeps its low byte. No routine
  compares it with a constant. `if_efattach` returns 0, -1 or 12 in all three builds; the 12 is loaded just before a return
  on the path that follows its `ef_detach` call.
- The driver keeps a per-slot software mask of enabled subdevices, default `0xff` (`ioc3_subdev_enabled`, `ioc3.o`
  `0x12e4`). Bit 3 is tested by `pckm_attach`, bits 4 and 5 by `ioc3_serial_attach` (ports A and B) and bit 6 by
  `plpattach` (`ecpplp.o`). `ioc3_attach` (returns 0 or -1) sets the mask to `0x91` when the PCI path name contains a string it compares
  against: `Ibrick/xtalk/15/pci/4` (read in the shipped 6.5.30 object; see [boards.md](boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses)). `ioc3_intb_needed` (`0x13e4`) returns 0 when `mask & 0xfa` is zero and 1 otherwise (and 1 when no mask exists). The mask for each board is in
  [boards.md](boards.md).

## Register inventory

Offsets are from base-address window 0 unless a row says `cfg`. Every access in the census is a 32-bit word (`lw`, `sw`)
except the super-I/O byte registers (`lbu`, `sb`). Names are the public Linux names, for comparison only. **E**
established (the routine read in full, or the code constant is itself the fact), **I** inferred, **U** unknown. The grade
is of the role, with the evidence in the row.

### Graded register table

| offset | register | width | access | who touches it, what the code does | grade |
|---|---|---:|---|---|---|
| cfg `0x4` | command | 4 | rw | `ioc3_attach` reads it and writes it back ORed with `0x8146` | established |
| cfg `0x8` | revision | 4 | r | `if_efattach` keeps the low byte | established |
| cfg `0xc` | latency timer word | 4 | w | `ioc3_attach` stores the whole word: `0xff00` on IP27 and IP35, `0x2800` on IP30 | established |
| cfg `0x40`, `0x44` | error address, low and high | 4 | rw, r | `ioc3_error_handler` reads both, tests bit 0 of `0x40` (valid) and selects among 13 cases by bits 4:1 through a jump table, then stores the constant 1 to `0x40`; the cases are not read | inferred |
| `0x1c` | interrupt status | 4 | rw | `ioc3_attach` writes all ones; `ioc3_pending_intrs` reads it; `ioc3_serial_intr` reads it and writes handled bits back | established |
| `0x20` | interrupt enable set | 4 | rw | `ioc3_write_ireg` stores it on every build; the IP30 build's `ioc3_pending_intrs` also loads it (a census load site, routine not read in full), and the Linux interrupt handler reads it, so a read returns the enabled set (established) | established (store); inferred (read) |
| `0x24` | interrupt enable clear | 4 | w | `ioc3_write_ireg` (below) | established |
| `0x28` | control | 4 | rw | `ioc3_attach` writes `0x7ae5e`; `hardware_init` polls bit 22 and bits 21:19 | inferred |
| `0x2c` | external interrupt output | 4 | rw | `eiattach` writes 0; the firmware's serial DMA diagnostic read-modify-writes it, and bit 31 reads the output level (see "Short answers") | inferred |
| `0x30` | one-wire control | 4 | rw | `nic_access_mcr32` (below) | established |
| `0x34` | GPIO control set | 4 | w | `ioc3_attach` writes `0xc0`; `ef_phyunreset` writes `0x20`; `eiattach` writes `0x10000`; `nic_ioc3_vertex_info` and `nic_get_eaddr` store `0x200000` through the pointer they are handed (the window `0x34` address, from the call sites in `ioc3_attach` and `ef_ioc3eaddr`) | inferred |
| `0x38` | GPIO control clear | 4 | w | `eiattach` writes `0x2` | inferred |
| `0x3c` | GPIO data | 4 | rw | no census routine touches it; the IP27 PROM console setup stores 0 to it and the IP30 register diagnostic masks it to nine pins (`0x1ff`) and does not write-test it because reads return pin state. On an Octane2 it reads the same nine bits as the pin registers `0x40` to `0x60` ([Octane2 register reading](#octane2-register-reading)) | established |
| `0x40 + 4n` | GPIO pin n | 4 | w, rw | `ef_phyunreset` drives pin 5; `ioc3_set_proto` writes 0 or 1 to a pin number kept in the port's record | inferred |
| `0x80` to `0x98` | parallel-port DMA: buffer address high and low, count and flags, control (`0x8c`), the same three for context B | 4 | rw | `plp_dma`, `plp_dma_reset`, `plp_stop_dma`, `plpintr` (`ecpplp.o`), read in full; roles in [devices/ioc3/coverage.md](coverage.md) | established for `0x80` to `0x88` and `0x90` to `0x98`; inferred for the `0x8c` bits |
| `0x9c` | keyboard and mouse control | 4 | rw | `pckm_attach` stores `0xc00000`; `pckm_sendok` polls bits 0 and 1; `pckm_restart` sets bit 18 or 19 | established |
| `0xa0`, `0xa4` | keyboard, mouse receive | 4 | r | `pckm_pollcmd` reads one by port and tests bits 31:29 | established |
| `0xa8`, `0xac` | keyboard, mouse transmit | 4 | w | `pckm_pollcmd` writes the command byte to one by port | established |
| `0xb0`, `0xb4` | serial ring base, high, low | 4 | w | `hardware_init` | established |
| `0xb8` to `0xcc` | port A control, TX producer, TX consumer, RX producer, RX consumer, RX timer | 4 | rw | `sio_ioc3.o` (below); port B repeats 0x1c higher. The census unit names `0xb8` `port_a_sscr`; its sites mix address-taken and word accesses, and it is a register in [registers.toml](registers.toml) | established |
| `0xd0` | port A shadow | 4 | rw | `set_DTRRTS`, `ioc3_query_DCD`, `ioc3_query_CTS` | inferred |
| `0xf0` to `0x150` | Ethernet (25 registers) | 4 | rw | `if_ef.o`: graded one by one in "Ethernet" | 19 established, 5 inferred, 1 unknown |
| `0x20151`, `0x20152` | parallel-port status and control | 1 | r, rw | `ecpplp.o` | inferred |
| `0x2015a` | parallel-port extended control (PC ECP layout) | 1 | rw | `plpattach` reads it, tests bits 0 and 1, then stores `0x34`; `plp_dma` sets bit 3 and clears bit 2 | inferred |
| `0x20178` to `0x2017d` | UART A registers 0 to 5 | 1 | rw | `sio_ioc3.o` (below); UART B at `0x20170` | established |
| `0x2017f` | UART A register 7 | 1 | w | `set_baud_ti` stores a computed value | inferred |

**64 register kinds** (the parallel-port DMA words count as one family, the GPIO pins as one family): **45 established, 15
inferred, 4 unknown** as graded by the code alone; the coverage pass ([devices/ioc3/coverage.md](coverage.md)) moves the parallel-port DMA family and `0x2015a` out of unknown. The one unknown left is the role of `0x124` (`0x3c` has since been settled by the [Octane2 register reading](#octane2-register-reading)). [registers.toml](registers.toml) and [registers.md](registers.md) are generated from the census and grade every block established because a load or store in a shipped routine reaches that offset with that width (their header says so); that is a grade of the access, not of the register's role, which the counts here rate. So `0x28` (`sio_cr`) and `0x2c` (`int_out`) are established in the toml for the access and inferred here for the role, and `0x124` (EBIR) is established in the toml from three census sites (a register dump read, and the diagnostic's save, field test and restore) while its role beyond the diagnostic's field layout (bits 4:0, 12:8, 22:14 and 31:23) is unknown.

### Interrupt registers (`0x1c`, `0x20`, `0x24`): established

- `ioc3_write_ireg` (`0xb4`, read in full) is the only writer of `0x20` and `0x24`. The record keeps a lock, a 32-bit shadow
  of the enabled bits (record +2880) and a flag byte (+2884). `ioc3_write_ireg(record, bits, op)` does the following.
  - `op` 0 (enable): the shadow becomes `shadow | bits`. If flag bit 0 is clear and `shadow & 0x18000000` is now non-zero,
    it sets flag bit 0 and stores `0x7fffff` to `0x24`. With flag bit 0 set, only `bits & 0xff800000` is stored to `0x20`;
    and if `shadow & 0x7fffff` is non-zero it sets flag bit 1 and, when flag bit 2 is clear, sets it and arms `ioc3_poll`
    with `prtimeout_nothrd` (one tick, master processor). With flag bit 0 clear, `bits` is stored to `0x20` unchanged.
  - `op` 1 (disable): the shadow loses `bits`. With flag bit 0 set, flag bit 1 is cleared when `shadow & 0x7fffff` is zero,
    and flag bits 0 and 1 are both cleared when `shadow & 0x18000000` is zero, in which case the whole shadow is stored to
    `0x20`. `bits` is stored to `0x24` last, unconditionally.
  - So while either of the two top interrupt bits (27 and 28, the mask `0x18000000` that `eiattach` connects) is enabled,
    the driver keeps bits 22:0 out of the hardware enable register and services them by polling every tick.
    **What it is** (established, IRIX 6.5.7m public source: the kernel IOC3 driver, `ioc3_write_ireg` and `ioc3_poll`): the
    code is a build-time workaround, named `RTINT_WAR` in the tree. Bits 27 and 28 are the real-time output pulse and the
    real-time input pulse (`SIO_IR_RT` in `sys/PCI/ioc3.h`); bits 22:0 are the serial A, serial B, parallel and
    keyboard/mouse interrupts (`POLL_INTR_MASK`). The source's entering condition is "the real-time interrupt is being
    enabled"; the poll timer runs on the master processor and only while some polled interrupt is enabled. The shipped code's
    `0x7fffff` store to `0x24` (disable) is the source's store of the whole mask. **Why** (unknown): the source names the
    workaround and gives no description of the hardware defect behind it. Route: a published IOC3 erratum.
    The same file explains the shadow and lock as a separate matter: reading the pending and enable registers is
    two reads, so the lock around enable changes is what makes "no enabled interrupt pending" trustworthy.
- `ioc3_pending_intrs` (`0x24c`) returns register `0x1c` ANDed with the shadow. `ioc3_poll` (`0x28`) calls `ioc3_handle_intr`
  and re-arms itself while flag bit 1 is set.
- `ioc3_attach` (returns 0 or -1) writes the control and GPIO registers, clears the enables with `ioc3_write_ireg(record, 0xffffffff, 1)`,
  then writes all ones to `0x1c`. That a written 1 clears a status bit is inferred from the acknowledge pattern in
  `ioc3_serial_intr` (read `0x1c`, store the handled bits back).

### Control register `0x28`, GPIO (`0x34` to `0x54`)

- `ioc3_attach` (returns 0 or -1) writes `0x7ae5e` to `0x28` (`lui 7`, `ori 0xae5e`) in all three builds (established).
- `hardware_init` reads `0x28` in a loop and leaves it when bit 22 (`0x400000`) is set or when bits 21:19 hold a value of 4
  or more; it loops while they hold 0 to 3. Established. Inferred: a requester field and an idle bit, the loop waiting for
  the serial DMA engine to drop off the bus after the port reset described below.
- `ef_phyunreset` (`if_ef.o` `0xeb0`, read in full) writes 0 to pin 5 (`0x54`), writes `0x20` to `0x34`, waits 10
  microseconds, writes 1 to pin 5 and waits 500 microseconds (established). That this is a PHY reset line is inferred from
  the routine's name.
- `eiattach` (`ioc3ei.o` `0x4a8`, returns 0 or -1) writes 2 to `0x38`, `0x10000` to `0x34` and 0 to `0x2c`, then connects an interrupt handler
  with mask `0x18000000` (established). Inferred: an input on pin 1, edge sensitive, with the output held low.

### Serial ports (established: `hardware_init`, `set_baud_ti`, `ioc3_serial_attach`, `ioc3_enable_tx`, `ioc3_read`)

Each port record keeps pointers to the port's register block (record +64), its UART (+72), the chip window (+56) and the
super-I/O window (+80). `ioc3_serial_attach` (`0xa58`, read in full) allocates both port records together (336 bytes, 168
each) and builds port B's pointers from port A's: the register block moves from `0xb8` to `0xd4` (+0x1c) and the UART from
`0x20178` to `0x20170`. The tables are port A.

- **Block**, in order from `0xb8`: control, TX producer index, TX consumer index, RX producer index, RX consumer index, RX
  timer, shadow. The role of each is established by the sequences below.
- **Reset** (`hardware_init` `0x7b4`, read in full): store `0x80000000` to the control register; wait on `0x28` as above; store 0;
  read the TX consumer, mask `0xff8` and store it to the TX producer and to a record copy; read the RX producer, mask
  `0xff8` and store it to the RX consumer and a record copy. Then the UART: 0 to registers 3 and 1, `set_baud_ti`, 3 to
  register 3, 1 then 7 to register 2, 0 to register 4. Then 0 to the shadow and `0xa0` to the RX timer, and the record's
  control word `0x100180` (receive threshold 384 and the high-speed polling bit 20) to the control register. Before the first control write it waits for UART register 5 bit 5 to be set,
  3 microseconds a try (established).
- **Ring base** (`hardware_init`, only for port A's configuration record): `ring_dmatrans` returns the bus address of the 4 KB
  ring buffer. `hardware_init` stores the high word at window offset +0xb0 and the low word ORed with 1 at +0xb4. Inferred: bit 0 selects 4 KB rings (a
  4096 stride and a 16384-byte clear in `ioc3_serial_attach` agree).
- **Pause**: before it touches the indices, each of `ioc3_enable_tx`, `ioc3_read`, `ioc3_config`, `ioc3_break` and `set_DTRRTS`
  stores `0x20000000` (alone or with the record's control word) to the control register and polls bit 30 of it, up to 1,000,000
  tries with `us_delay`. `ioc3_read` also sets bit 27 and polls it clear before it reads the RX producer. Inferred: bit 29
  pauses DMA, bit 30 reports the pause took effect, bit 27 drains the receive packer.
- **TX and RX**: `ioc3_enable_tx` (returns 0 or -1) stores the producer index (mask `0xff8`) at block +0x4; the consumer is read from block +0x8.
  The RX producer is read from block +0xc. `ioc3_read` stores `consumer | 0x80000000` at block +0x10. `ioc3_rx_timeout` (returns 0 or 1) stores the smaller
  of the requested count and 4095 at block +0x14.
- **Shadow**: `ioc3_query_DCD` and `ioc3_query_CTS` read block +0x18 (the shadow); `set_DTRRTS` (returns 0 or -1) ORs bits into it and writes UART register 4. The
  bit positions are inferred from the routine names.
- **Mode select**: `ioc3_set_proto` (returns 0 or 1) writes 0 or 1 to `0x40 + 4 * pin`, the pin number being the byte at +0x20 of the port's configuration record (`ioc3_set_proto` is at `0x2f54` in the IP35 6.5.30
  `sio_ioc3.o`; the record pointer is at port +0x70). The records are the two 0x24-byte elements at the start of the object's `.data`
  and the pin byte is **7** for element 0 and **6** for element 1 (established as data; that element 0 is port A is inferred from order). Inferred: transceiver select.
- **UART registers**: the code uses the 16550 register index as the byte offset from the UART base, so register 3 (line
  control, DLAB in bit 7) is at `0x2017b`, 0 and 1 (divisor low and high when DLAB is set) at `0x20178` and `0x20179`, 2 at
  `0x2017a`, 4 (modem control) at `0x2017c` and 5 (line status) at `0x2017d`. `set_baud_ti` (`0x6cc`, returns 0 or 1) also stores a value it
  searches from 6 to 63 for the closest baud rate to UART register 7 (UART offset +0x7); inferred: a clock prescaler.

### Serial port count and names by board (Origin 2000, Onyx2)

Which boards carry serial ports, and what the guest calls them. The driver half is read from the IP27 `sio_ioc3.o` and
`serialio.o` objects; the board half comes from published SGI documents and published `hinv` captures, which were read afterwards
and agree.

- **Port names come from a controller number** (established: `ioc3_serial_attach` `0xa58` in `sio_ioc3.o`, `sio_make_hwgraph_nodes` `0x2500`
  in `serialio.o`). Each IOC3 gives its two UARTs the hardware-graph edges `tty/1` and `tty/2`. When the IOC3 is the console
  device (`ioc3_is_console` true) the attach calls `device_controller_num_set` with 1 for port A and 2 for port B, and
  `sio_make_hwgraph_nodes` then adds, under the `ttys` directory, one edge per port variant named `tty` + variant suffix + controller number
  (the object carries the suffixes `d`, `m`, `f`, `4d` and `4f`). So the console IOC3's ports are `ttyd1` and `ttyd2`
  (established that the numbers are 1 and 2 and that the edge pattern is `tty%s%d`; that the plain-`d` node is the one `/dev/ttyd1`
  names is inferred from the Origin 200 and Origin 2000 hardware documents using `ttyd1` and `ttyd2` for the first two ports). The attach
  sets no number on an IOC3 that is not the console device. The numbers for those ports come from elsewhere (see Open).
  Controller numbers outside 1 to 1000 get no nodes.
- **Origin 2000 BaseIO (IO6, server)**: two ports, both on the board's single IOC3 (established, published: the installation instructions
  for the Origin 2000 and Onyx2 deskside and rackmount systems, 108-0155-003, sections "Origin2000 BaseIO Board" and "BaseIO Board
  (Server Version)": two 460-kilobaud serial ports with dual independent UARTs, panel labels `tty_1` (marked Console) and `tty_2`; the
  Origin and Onyx2 theory of operations, 007-3439-002, "BaseIO Board": same count; the Hardware Quick-reference Booklet,
  HMQ-380-C, lists one external serial console port on the deskside rear panel and the alternate console port in addition). A published `hinv`
  from a one-module Origin 2000 with a server BaseIO (part 030-1124-002, named PCA IO6 Server in the illustrated parts catalog
  HMM-408-B) lists exactly `tty1` and `tty2` for that board. **`ttyd3` and `ttyd4` do not exist on a stock Origin 2000 server.**
- **Onyx2 BaseIO-G (IO6G) with MIO**: four ports on the panel, labelled `tty_1` to `tty_4` (established, published: 108-0155-003
  "BaseIO Board (Graphics Version)"). The extra two are on the Media I/O (MIO) daughterboard plugged into the IO6G's PCI
  bus (established, published: 007-3439-002, "MediaIO (MIO) Board" and its block diagram: its own IOC3 with a super-I/O part giving two
  serial ports, a parallel port, a keyboard and a mouse; an MIO is standard in every graphics configuration per the Onyx2
  technical report and optional in server ones). Two published Onyx2 deskside `hinv` captures with InfiniteReality graphics list `tty1` to
  `tty4` and nothing higher; one of them shows an MIO board (part 030-0880-003) beside the BaseIO (part 030-0734-002) and two PCI
  adapters with the IOC3 identifier on that board's bridge. **`ttyd3` and `ttyd4` exist on a stock Onyx2 deskside with graphics, served by
  a second IOC3 (the MIO's)**, not a separate UART part. Inferred: the second IOC3 is the one that is not the Ethernet-bearing
  device on the bridge; the captures list two IOC3 identifiers there but do not say which serves tty3 and tty4.
- **Conflict in the published count for the MIO.** The theory of operations and the technical report say the MIO adds two serial ports;
  the installation instructions' list says the MIO adds four. The panel drawing in the same installation instructions shows four ports in
  total on the graphics BaseIO, and the product guides list four asynchronous serial ports for an Onyx2 deskside, which agrees with two
  on the BaseIO plus two on the MIO and with the captures. Read as 2 + 2; the "four" is a total counted as an addition (inferred).
- **Optional ports on an Origin 2000 server.** The four-port Fast Ethernet adapter with asynchronous serial XIO board (MENET/MSER,
  installation instructions 108-0151-001) adds six asynchronous serial ports and four Ethernet ports from IOC3 chips behind a Bridge
  (established, published: its block diagram has three IOC3 chips each with a serial transceiver pair, S1 to S6, and a fourth
  without; the document says the IOC3 also sits on the BaseIO). A published `hinv` from an eight-processor Origin 2000 with a server
  BaseIO and two such boards lists 14 ports `tty1` to `tty14`: 2 from the BaseIO and 6 from each board (established count; which
  board holds which numbers is not shown). The same capture has a PCI adapter board with part number 030-1155-002 (PCA PCI IOC3 in
  HMM-408-B) on a crosstalk-to-PCI bridge, listed as Fast Ethernet and adding no serial port, so a PCI IOC3 card in that
  form is an Ethernet option, not a serial one (established for that card as captured). No published document or capture reviewed names a serial XIO or PCI card
  that is the usual source of `ttyd3` on a server; the MENET/MSER board is the only published option found.
- **Discreet note.** For `TabletDriver dlwacom, ttyd2` the second port of the BaseIO IOC3 exists on every Origin 2000 and Onyx2 deskside
  (inferred for the name; established for the port). `Security /dev/ttyd3`, on a graphics Onyx2, is the first MIO port; on a server it
  exists only with an option board or an MIO.

### Ethernet (established: `ef_ioc3init`, `ef_ioc3reset`, `ef_phyget`, `ef_phyput`, `ssram_discovery`)

The driver holds the register block base `0xf0` (record +816) and the chip window (+920).

- **Reset** (`ef_ioc3reset` `0x1bec`, read in full): store `0x80000000` to `0xf0` and poll bit 21 until set (1,000,000 tries at one
  microsecond in this object, about one second; the 6.5.7 source bounds the same poll by a wall-clock limit of about two seconds, see [ethernet.md](ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them)); then store 0 to `0xf0`, `0x130`, `0x10c`, `0x134` and `0x110`. Established.
- **Setup** (`ef_ioc3init` `0xba8`, read in full): `0x118` takes three table bytes at bit offsets 0, 8 and 16; `0x11c` takes a
  microsecond clock value; `0x108` takes `0x1000000`; `0xfc` takes the buffer count divided by a tunable, masked `0x1ff`; `0x114`
  takes 0; the station address goes to `0x13c` (four low bytes) and then `0x138` (two high bytes); the hash filter to `0x144` and
  then `0x140` (all ones for promiscuous or multicast-all); the RX ring bus address to `0x104` (low) and `0x100` (high); the TX
  ring address to `0x12c` (low, with bit 0 set) and `0x128` (high). The last two stores are `0xf0`, which takes `0xac` ORed with
  bit 0 from the record's full-duplex field and bit 1 from bit 8 of the caller's flags, and then, after `flushbus`, `0xf8`, which
  takes `0x7fe003f`. All established.
- **MII** (`ef_phyget` `0x16fc`, `ef_phyput` `0x1794`, read in full): wait while bit 11 of `0x148` is set. A read stores
  `(phy << 5) | register | 0x400` to `0x148`, waits for bit 11 clear and returns the low 16 bits of `0x14c`. A write stores the
  data to `0x150`, then `(phy << 5) | register` to `0x148`, and waits for bit 11 clear.
- **PHY identification and register 8 (Fuel base I/O, DP83843)**: `ef_phyprobe` (`if_ef.o` `0x1098`, IP35 6.5.30, read in full) scans PHY
  addresses 0 to 31 reading only registers 2 and 3; it forms `(reg2 << 12) | (reg3 >> 4)`, accepts `0x15f41`, `0x15f42`, `0x15f43`, `0x181441`,
  `0x20005c0` and `0x20005c1`, and keeps the low nibble of register 3 (established). The DP83843 revision B datasheet (printed page 45)
  lists registers `08h` to `0Fh` and `1Ah` to `1Fh` as reserved; this part has no clause-28 link-partner next-page register at 8 (the partner's
  next-page contents appear in register 5) (established from the datasheet). It states no read value for the reserved addresses
  (**unknown**; zero is inferred). A guest read-out of all 32 registers occurs early in a Fuel boot; its caller is unidentified. `ef_dumpphy`
  (`if_ef.o` `0x3980`, a 32-register dump) is a candidate, reached from `ef_dump` (`0x363c`), but no named call to `ef_dump` was found
  (inferred only). An instruction trace with program counters at each MII access would settle the caller; a read of those addresses on a real
  DP83843 would settle the value.
- **Run time** (offsets are from the register block, `0xf0`): `ef_intr` (`0x1e14`) reads block +0x4 and stores the same value back; `ef_fill` (`0x1964`) stores `index << 3` to block +0x20;
  `ef_transmit` (`0x2868`, returns 0, 7, 127 or 132) stores `index << 7` to block +0x44; `ef_reclaim` (`0x904`) reads block +0x40 and shifts it right 7; `ef_getcdc`
  (`0x1de8`) splits block +0x30 into its low and high 16 bits.
- **Buffer RAM** (`ssram_discovery` `0x790`, `if_ef.o`, read in full): `if_efattach` maps it separately from the register window, with `pciio_piotrans_addr` on space 8 at offset `0x40000`, length `0x20000` (call at `0x420`; the attach mapping of `0x20180` bytes in `ioc3_attach` covers registers only, so it does not reach this RAM), and passes that pointer in. The routine ORs `0x1200` into `0xf0`, writes `0x5555` at the start of the RAM and `0xaaaa` `0x20000` bytes further on (offset `0x60000`, past the mapped length), and reads both back. If both read back it records `0x1200` in the driver's record (`+976`); if either fails it records `0x200` and clears bit 12 (`0x1000`) of `0xf0` again. Established for the accesses and the two outcomes. Bit 9 is the buffer-RAM parity enable and bit 12 selects the larger RAM size ([ethernet.md](ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them); names from the IOC3 header, so inferred as hardware meanings).
- Grades: established `0xf0`, `0xf8`, `0xfc`, `0x100`, `0x104`, `0x110`, `0x118`, `0x120`, `0x128`, `0x12c`, `0x130`, `0x134`, `0x138`, `0x13c`,
  `0x140`, `0x144`, `0x148`, `0x14c`, `0x150`. inferred `0xf4` (acknowledge by write: from the read-back pattern), `0x108`, `0x10c`
  (stored 0 at reset only), `0x114`, `0x11c`. unknown `0x124` for its role (the access is established: read by the register dump routine and saved, tested and restored by the diagnostic; see the note under the register count). These grades rate the shipped objects alone; [ethernet.md](ethernet.md) reads the roles of `0xf4`, `0x108`, `0x10c`, `0x114` and `0x11c` from the IRIX source.

### One-wire port (`0x30`, established: `nic_access_mcr32`)

`nic_access_mcr32` (`nic.o` `0x1018`, read in full) stores `(a1 << 10) | (a2 << 2)` to `0x30`, polls it until bit 1 is set, waits
`a3` microseconds and returns bit 0. `nic_presence` (`0x9c`), `nic_write` (`0xc8`) and `nic_read` (`0x10c`) call through the
accessor pointer in their first argument, which is how `nic_access_mcr32` is reached (inferred). Arguments: presence
`(520, 65, 500)`; write a 1 `(6, 110, 0)`; write a 0 `(80, 30, 0)`; read `(6, 13, 100)`. Inferred: `a1` pulse length and `a2`
sample point in microseconds, bit 1 done, bit 0 the sampled line.

### One-wire bit and byte routines (IP30 `nic.o` build, established unless marked)

The IP30 `nic.o` lays these routines out differently from the IP27 and IP35 copies cited above; the addresses here are the IP30
build's.

- `nic_presence` (`IP30/usr/cpu/sysgen/IP30boot/nic.o` at `0x68`, read in full, established): loads the accessor pointer from the
  doubleword at `a0` and the cookie from the doubleword at `a0 + 8`, calls the accessor through a register with `a1` 520, `a2` 65 and
  `a3` 500, and returns the accessor's result. Its only control transfers are that call and the return.
- `nic_write` (`IP30/usr/cpu/sysgen/IP30boot/nic.o` at `0x94`, read in full, established): takes one bit in `a1`. A nonzero bit sets the
  accessor's `a1` to 6 and `a2` to 110; a zero bit sets them to 80 and 30. The `movn` in the call's delay slot takes the `v0` value 110
  into `a2` when the bit is set. It sets `a3` to 0, calls the accessor loaded from the doubleword at `a0`, with the cookie from `a0 + 8`,
  and returns the accessor's result.
- `nic_read` (`IP30/usr/cpu/sysgen/IP30boot/nic.o` at `0xd8`, read in full, established): calls the accessor loaded from the doubleword at
  `a0`, with the cookie from `a0 + 8`, `a1` 6, `a2` 13 and `a3` 100 (the delay slot sets `a3`), and returns the accessor's result.
- `nic_write_byte` (`IP30/usr/cpu/sysgen/IP30boot/nic.o` at `0x104`, read in full, established): writes the eight bits of `a1`, least
  significant first. Each pass calls `nic_write` (the call at `0x138` is relocated to `nic_write`) with `a0` unchanged and `a1` set to the
  byte ANDed with `1 << i`, which is nonzero exactly when bit `i` is set. A negative return from `nic_write` stops the loop and is returned
  as it is. After the eighth pass it returns 0.
- `nic_read_byte` (`IP30/usr/cpu/sysgen/IP30boot/nic.o` at `0x178`, read in full, established): reads eight bits, least significant first.
  Each pass calls `nic_read` (the call at `0x198` is relocated to `nic_read`) with `a0` unchanged, shifts the result left by the pass index
  and ORs it into the byte. A negative result from `nic_read` stops the loop and is returned as it is; otherwise it returns the byte after
  eight passes.
- `crc16` (`IP30/usr/cpu/sysgen/IP30boot/nic.o` at `0x0`, read in full, inferred): updates the halfword at `a1` in place from the byte
  in `a0`. It loads the halfword `h`, forms `x = (a0 ^ (h & 0xff)) & 0xff`, reads two words from one table at `.data` offset 256, indexed
  by the low nibble and the high nibble of `x`, and stores `h >> 8` at `a1`. When the two words differ it stores `(h >> 8) ^ 0xc001` at
  `a1` as well. The last store is `a3 ^ (x << 6) ^ (x << 7)`, issued in the delay slot of the return. The table contents are not read,
  so reading the step as a 16-bit CRC is inferred from the shifts and the polynomial constant.

### Keyboard and mouse (established: `pckm_attach`, `pckm_sendok`, `pckm_restart`, `pckm_pollcmd`)

`pckm_attach` (`ioc3_pckm.o` `0x5c`) stores `0xc00000` to `0x9c`. `pckm_sendok` (`0x1ba8`) reads `0x9c` up to 250 times at 50
microseconds and returns when bit 0 (port 0) or bit 1 (port 1) is clear. `pckm_restart` (`0x2320`) ORs bit 18 (port 0) or 19
(port 1) into `0x9c`, stores it back, reads it and stores it back again (inferred: the second pair clears sticky bits).
`pckm_pollcmd` (`0x1810`) writes the command byte to `0xa8` (port 0) or `0xac` (port 1), then reads `0xa0` or `0xa4` up to 250
times at 50 microseconds until any of bits 31:29 is set. Port 0 is the keyboard and port 1 the mouse: the register header names `0xa0` and `0xa8` the keyboard read and write data words and `0xa4` and `0xac` the mouse's, and control bits 0 and 4 to 7 the keyboard's against bits 1 and 8 to 11 the mouse's (IRIX 6.5.7 source, established; Linux and OpenBSD use the same order).

On the Onyx 3000 and Origin 3000 I-brick the IOC3 serves serial, Ethernet and the real-time interrupt jacks, and the
keyboard and mouse are USB devices on a separate OHCI controller; the panel has no PS/2 connector
([platforms/bricks/graphics-topology.md](../../platforms/bricks/graphics-topology.md) question 3).

## Routines in the IP27 `ioc3.o` build

One entry per routine, read in full from the IRIX 6.5.30 IP27 `ioc3.o` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o`). Addresses are
offsets in the object's `.text`. The per-slot record is the 2888-byte block `ioc3_attach` allocates. Its fields, as the routines
below use them: +0, +4 and +8 hold the three vertex handles (the `ioc3` child, the host and the guest), +16 the
configuration-space pointer, +24 the window-0 pointer, +32 the interrupt handle, +40 and +42 two halfword processor numbers,
+48 the first of 32 connection entries of 88 bytes each (48 + 32 x 88 is +2864), +2864 the number of entries handed out, +2868 the bits claimed by
connections, +2872 a bitmap of released entries, +2876 a spinlock, +2880 the shadow of the enabled interrupt bits and +2884
and +2885 two flag bytes. Within a connection entry, +0 is the interrupt-bit mask, +8 the handler, +16 its argument, +24 the
owner vertex, +32 the record, +40 a flags word, +48 a semaphore and +80 an optional pre-handler. The string and function-pointer
slots of `.srdata` are `spl7`, `ioc3_poll`, the `.rodata` base, `pci_ioc3_enet_vmc`, `pci_ioc3_sio_vmc`, `ioc3_error_handler`,
`ioc3_intr`, `ioc3_intrd_setup` and `ioc3_intrd`, in that order.

- `ioc3_intr_cpu_get` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x0, 8 bytes)
  returns the halfword at +40 of the record in `a0`, the processor number `ioc3_attach` stored there after it connected the
  interrupt. It touches no register. Established.
- `ioc3_mlreset` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x8, 32 bytes)
  stores `a0` to the global `console_cfg` and `a1` to the global `console_mem` (the second store sits in the delay slot of
  the call), then calls `ioc3_sio_mlreset` with both arguments unchanged. It touches no register itself. Established.
  Inferred: the two arguments are the configuration and window pointers of the console chip, because `ioc3_attach` later
  compares its own pointers with these two globals.
- `ioc3_poll` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x28, 140 bytes)
  takes the record in `a0`. It calls `ioc3_handle_intr` with the record and a1 0, takes the spinlock at +2876 with
  `mutex_spinlock_spl` and the `spl7` function, and tests bit 1 of the flag byte at +2884. With the bit set it releases the
  lock and re-arms itself with `prtimeout_nothrd` (the processor in the global `master_procid`, the routine `ioc3_poll`, the
  record, one tick). With the bit clear it releases the lock and clears bit 2 of the flag byte in the delay slot of the
  unlock. Established. This is the polling path of the interrupt bits that `ioc3_write_ireg` keeps out of the hardware
  enable register.
- `ioc3_write_ireg` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xb4, 408 bytes)
  takes the record, a bit mask and an operation in `a0` to `a2`. Under the lock at +2876 it updates the shadow at +2880
  (operation 0 ORs the mask in, operation 1 removes it), then writes the enable-set register `0x20` and enable-clear
  register `0x24` through the window pointer at +24 as described in "Interrupt registers". Any other operation value leaves
  the shadow alone and only releases the lock. The shadow and flag rules are the ones listed under that heading; this entry
  adds that in operation 0 only bits 31:23 of the mask reach `0x20` while bit 0 of the flag byte is set, and that the store
  of `0x7fffff` to `0x24` happens each time bit 0 of the flag byte goes from clear to set. Established.
- `ioc3_pending_intrs` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x24c, 92 bytes)
  takes the lock at +2876, loads the word at +28 of the window pointer (register `0x1c`, interrupt status) and the shadow at
  +2880, releases the lock and returns the two ANDed. Established.
- `ioc3_init` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x2a8, 88 bytes)
  registers the PCI driver with `pciio_driver_register` for vendor 4265 and device 3, with the name string `ioc3_` at
  `.rodata` +0x30, and makes three `nic_vmc_add` calls: the string `030-1155-` with `pci_ioc3_enet_vmc`, then `030-1657-`
  and `030-1664-` each with `pci_ioc3_sio_vmc`. It touches no register. Established.
- `pci_ioc3_enet_vmc` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x300, 28 bytes)
  calls `ioc3_subdev_enables` with the vertex in `a0` and the mask 9 (bits 0 and 3) and returns. Established. Bit 3 is the
  keyboard bit that `pckm_attach` tests; no routine of the build tests bit 0, which `ioc3_intb_needed` leaves out of its
  `0xfa` mask. Inferred: bit 0 is the Ethernet function, from this routine's name alone.
- `pci_ioc3_sio_vmc` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x31c, 28 bytes)
  is the same body with the mask `0x30` (bits 4 and 5, the two serial ports that `ioc3_serial_attach` tests). Established.
- `ioc3_attach` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x338, 1208 bytes)
  is read in full; it returns 0, or -1 after the two mapping failures below. It maps configuration space with
  `pciio_pio_addr` (space 7, length 72) and window 0 (space 8, length `0x20180`); a failed first map prints a message naming
  the configuration space with `cmn_err` level 1, and a failed second map frees the first piomap and prints the message for
  the memory space. It looks up the `.host` edge of its vertex (the vertex itself when there is none), then the `.guest`
  edge of that (the host when there is none), adds an `ioc3` child with `hwgraph_path_add` and an edge named `ioc3` to it
  from host and guest, allocates the 2888-byte record with `kmem_zalloc`, initialises the spinlock at +2876 with the name
  `is_ir_lock`, fills +0 to +24, attaches the record to the `ioc3` child with `hwgraph_fastinfo_set`, and registers
  `ioc3_error_handler` with `pciio_error_register` on host and guest. When `hub_check_pci_equiv` reports the configuration
  pointer equivalent to `console_cfg` and the window pointer equivalent to `console_mem`, the record becomes the console
  record (the global it stores to is the one `ioc3_is_console` and `ioc3_console_vhdl_get` read). The stores to the chip
  are, in order: configuration word `0x4` ORed with `0x8146`, window `0x28` set to `0x7ae5e`, configuration word `0xc` set
  to `0xff00`, window `0x34` set to `0xc0`, `ioc3_write_ireg` with all ones and operation 1, and window `0x1c` set to all
  ones. The path name from `vertex_to_name` then selects the subdevice mask: a path containing `Ibrick/xtalk/15/pci/4` sets
  the mask `0x91` with `ioc3_subdev_enables` and byte +2885 to 1; `baseio` and `menet` keep the default; any other path
  calls `nic_ioc3_vertex_info` with the window addresses `0x30` and `0x34`. If `ioc3_intb_needed` is false it clears +32,
  stores the processor number from the process page into +40 and returns 0. Otherwise it duplicates the guest's device
  descriptor (flag 4 added, software level 0, name `IOC3 UART`) and makes it the guest's default. The interrupt line is 2
  when host and guest are the same vertex and function bit 0 is enabled; otherwise it is 2 when the identity string from
  `nic_vertex_info_get` contains `030-1657-` or `030-1664-`, and 1 when the string is absent or holds neither. It then calls
  `pciio_intr_alloc`; a null result prints the `unable to allocate interrupt` message at level 0 and the routine goes on
  with the null handle. It connects `ioc3_intr` with the record as argument using `pciio_intr_connect`, stores the connected
  processor at +40 and the processor the descriptor requested (or the connected one, when none or an invalid one is
  requested) at +42, and prints the level 4 message with both numbers when they differ. It ends with `ioc3_serial_attach`
  and `pckm_attach` on the guest and sets `console_device_attached` to 1 when this record is the console record (otherwise
  it stores the old value back). Established. Inferred: lines 1 and 2 are the two interrupt pins of the slot, because the
  `030-1657-` and `030-1664-` boards are the ones given line 2.
- `ioc3_intr_connect` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x7f0, 632 bytes)
  takes the lookup vertex, the bit mask, the handler, its argument, the owner vertex, the device vertex and a pre-handler in
  `a0` to `a6`. It finds the record through the `ioc3` child (a missing child prints the `ioc3_attach not yet called`
  message at level 1 and returns). It takes the lowest set bit of the released-entry bitmap at +2872 and clears it with a
  load-linked and store-conditional pair; with an empty bitmap it takes the next number from the counter at +2864 with the
  same pair. It fills the entry with the mask, handler, argument, owner, record and pre-handler, then ORs the mask into the
  claimed bits at +2868 and, if any bit was already claimed, prints `trying to share ioc3 intr bits` at level 6 and calls
  `panic` with `ioc3_intr_connect: no IOC3 interrupt source sharing allowed`. The software priority comes from the device's
  descriptor (`device_desc_intr_swlevel_get`), else from the global `default_intr_pri`. The thread name is `ioc3[%d]%s` with
  the entry number and the driver's name from `device_driver_getbydev`, or `ioc3[%d]` with the entry number alone when no
  driver is found. The routine ORs `0x300` into the thread block at entry +40 and calls `xthread_setup` with the name, the
  priority, that block, `ioc3_intrd_setup` and the entry. It does not set `v0`. Established.
- `ioc3_intr_disconnect` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xa68, 356 bytes)
  takes the lookup vertex, a bit mask, the handler, its argument and the owner vertex in `a0` to `a4`. It finds the record
  as `ioc3_intr_connect` does (a missing child prints a level 1 message and returns), then walks the entries up to the count
  at +2864. For each whose handler, argument and owner equal the three given and whose mask overlaps, it clears the overlap
  from that entry's mask and from the claimed bits at +2868 with load-linked pairs. An entry whose mask is now zero gets
  owner -1, handler 0 and argument 0 and its bit is set in the released-entry bitmap at +2872. The walk does not stop at the
  first match. Established.
- `ioc3_intr` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xbcc, 28 bytes)
  calls `ioc3_handle_intr` with its own first argument and `a1` 1. It is the handler `ioc3_attach` connects with
  `pciio_intr_connect`. Established.
- `ioc3_handle_intr` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xbe8, 468 bytes)
  takes a record (or, for 0, the console record) in `a0` and a flag in `a1`. It reads the pending bits with
  `ioc3_pending_intrs`, returns when none are set, and with the flag 0 removes bits 28:27 (`0xe7ffffff`); with the flag 1
  and bit 0 of the flag byte at +2884 set it keeps only bits 31:23. For each entry up to the count at +2864 whose mask meets
  the pending bits it calls the handler with the argument and the shared bits, except for an entry with bit `0x1000` set in
  its flags word: that one first runs the pre-handler if there is one, and when there is none (or it returns nonzero) the
  routine disables the entry's mask with `ioc3_write_ireg` (operation 1) and wakes the entry's thread with `vsema` on its
  semaphore. Handled bits leave the pending set. When the loop ends the routine adds the number of entries run, less one, to
  the word at offset 208 of the block that the pointer at absolute address `0xffffffffffffc508` holds. Bits nobody handled
  print `unknown IOC3 interrupt 0x%x` at level 1, and the pending bits are read again until none remain. No routine of this
  object sets bit `0x1000`. Established.
- `ioc3_is_console` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xdbc, 88 bytes)
  returns 0 when no console record exists. Otherwise it looks up the `ioc3` child of the vertex in `a0`, returns 0 when that
  fails, and returns whether its record is the console record. Established.
- `ioc3_is_io7` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xe14, 64 bytes)
  looks up the `ioc3` child of the vertex in `a0` and returns byte +2885 of its record, or 0 when there is no child. Byte
  +2885 is set only by the path match in `ioc3_attach`. Established. Inferred: the `Ibrick` path means an I/O brick board,
  from the path text alone.
- `ioc3_error_handler` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0xe54, 756 bytes)
  takes the record in `a0`; the configuration pointer is at +16. It reads the word at configuration `0x4` and selects text
  by bit: bits 31 and 24 give `parity error`, bit 30 or bit 16 gives `SERR`, bit 27 `signalled target abort`, bit 28
  `received target abort` and bit 29 `issued master abort`. Each match overwrites the text, so the last one in that order is
  printed with `cmn_err` level 5 as `IOC3 %s`; the print is unconditional, so with none of those bits set it shows whatever
  the local buffer held. It then reads configuration word `0x40`; if bit 0 is clear it returns 0. Otherwise bits 4:1 index a
  13-entry table: 0 `serial port A transmiter`, 1 `serial port A receiver`, 2 `serial port B transmitter`, 3 `serial port B
  receiver`, 4 `parallel port`, 5 to 7 `unknown address unit`, 8 `enet tx descriptor read`, 9 `enet tx buf1 read`, 10 `enet
  tx buf2 read`, 11 `enet rx descriptor read` and 12 `enet rx buffer write`; larger values use the default. It prints `IOC3
  Error ID %s Error Addr 0x%x` at level 5 with the address made of the bits of word `0x40` above bit 5 and the word at
  `0x44` as the high half, writes 1 to word `0x40` and returns 0. Established. Inferred: the write of 1 clears the error
  latch, from the read-then-write pattern alone.
- `ioc3_intrd` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1148, 72 bytes)
  is the body of an entry's interrupt thread. Its argument is the entry. It loads the window pointer through the entry's
  record, reads register `0x1c`, ANDs it with the entry's mask, calls the entry's handler with the entry's argument and that
  value, then waits on the entry's semaphore with `ipsema`. Established.
- `ioc3_intrd_setup` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1190, 128 bytes)
  runs in a new thread with the entry in `a0`. It calls `setmustrun` with the halfword at +42 of the record (the requested
  processor), points the thread's function at `ioc3_intrd` with `xthread_set_func` (first argument the pointer at absolute
  address `0xffffffffffffc020`), copies the name that `fetch_kname` returns for the entry's handler to offset 832 of the
  block that pointer holds with `strncpy` (16 bytes), ORs `0x400` into the entry's flags word and calls `ipsema` on the
  entry's semaphore. Established.
- `ioc3_console_vhdl_get` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1210, 24 bytes)
  returns the word at +0 of the console record (its `ioc3` child vertex), or -1 when there is no console record.
  Established.
- `ioc3_subdev_ptr` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1228, 188 bytes)
  takes a vertex and a create flag. It replaces the vertex with its `.host` edge if there is one, then looks up the label
  `_subdevs` on it and returns the stored pointer. With the label missing and the flag set it allocates 8 bytes with
  `kmem_zalloc`, stores 255, adds the label with `hwgraph_info_add_LBL`, reads it back and frees its own block with
  `kmem_free` if the label now holds a different one. With the flag clear it returns 0 for a missing label. Established.
- `ioc3_subdev_enabled` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x12e4, 72 bytes)
  returns the mask word from `ioc3_subdev_ptr` (create 0), or 255 when there is none, ANDed with 1 shifted left by the bit
  number in `a1`. Established.
- `ioc3_subdev_enables` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x132c, 44 bytes)
  stores the doubleword in `a1` into the mask `ioc3_subdev_ptr` returns with create 1. It does nothing when no pointer comes
  back. Established.
- `ioc3_subdev_enable` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1358, 68 bytes)
  sets bit `a1` of that mask with a load-linked and store-conditional doubleword pair; the bit is formed with a 32-bit
  `sllv`, so numbers from 32 up wrap. Established.
- `ioc3_subdev_disable` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x139c, 72 bytes)
  clears bit `a1` of the same mask with the same pair and the same 32-bit shift. Established.
- `ioc3_intb_needed` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x13e4, 60 bytes)
  returns 1 when `ioc3_subdev_ptr` (create 0) finds no mask, and otherwise 1 when the mask ANDed with `0xfa` is nonzero and
  0 when it is zero. The test is `(64-bit mask & 0xfa) != 0` (a 16-bit unsigned immediate, `andi` at 0x1400), so bits 1 and 3 to 7 count and bit 0, bit 2 and every bit from 8 up do not; the enable routine sets bit `1 << a1` of the doubleword, so a caller passing a function number of 8 or more would never need the second pin by this test (the shipped callers use 0 to 7, inferred from the board table). `ioc3_attach` skips the interrupt allocation
  when this returns 0. Established. Inferred: the `intb` in its symbol means the second interrupt pin, so a board whose
  enabled functions are only 0 and 2 would not need it.
- `ioc3_mem_ptr` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1420, 8 bytes)
  returns the doubleword at +24 of the record in `a0`, the window-0 pointer. Established.
- `ioc3_get_mem` (`IP27/usr/cpu/sysgen/IP27boot/ioc3.o` at 0x1428, 32 bytes)
  calls `hwgraph_fastinfo_get` on the vertex in `a0` and returns the doubleword at +24 of the record it returns.
  Established.

## Hardware-side facts from the published sources

These come from the public driver headers and published SGI manuals, which name the hardware contract the drivers
expect. Each row's grade is in [devices/ioc3/registers-extra.toml](registers-extra.toml) (constants `SIO_IR_SRC_*`,
`INT_OUT_*`, `SIO_CR_*`, `PORT_CTL_*`, `GPPR_*`, `GPCR_S_*`). A verification pass re-read the Linux header `arch/mips/include/asm/sn/ioc3.h`, the multifunction driver `drivers/mfd/ioc3.c`, the LED driver and OpenBSD `sys/arch/sgi/pci/ioc.c` at the pinned commits. The interrupt source bits, the interrupt-output register fields and tick, the control register fields, the serial port control bits, the GPIO pins and the subsystem-ID table below match those files. Each stays **inferred**, because a driver is not a measurement of the chip. The items below that name no public file, and the manual-sourced items, were not confirmed.

- **Address map inside the window.** Three alias pages give one port or one register a view without the rest of the
  chip: `0x04000` for the interrupt-output register alone, `0x08000` for port A's DMA registers and `0x0c000` for port
  B's. Each is 16 KB. Inside a page the seven serial registers keep the main block's order and four-byte stride. Through
  the alias, the transmit consume index, the receive produce index and the 16550 shadow are read-only. **Established**:
  the IRIX header defines the page offsets and marks those three registers read-only; neither the Linux nor the OpenBSD header names the pages.
  No shipped IRIX object in the census touches an offset between `0x4000` and `0xffff` (the census offsets run `0x1c` to `0x150`, then `0x20152` upward, plus five rows at `0x200004` to `0x200044`; the scan follows direct window
  pointers, and an access through a register-held index is recorded at its family base), so no shipped IRIX code depends on the alias pages and an emulator can leave the pages unmapped.
  What a write to a read-only alias register does is unknown, settled by a write on hardware.
- **Byte-bus selects.** Four byte-wide device windows sit at `0x80000`, `0xa0000`, `0xc0000` and `0xe0000`. The
  strobe length is set in the control register. A clock window must be accessed at byte width. On the Origin 200,
  select 0 holds a 32 KB non-volatile RAM with a clock in its top bytes, which the published block diagram labels
  beside the chip. **Inferred.** The Octane's clock uses selects 1 and 2 as address and data ports; see
  [devices/ds1685/README.md](../ds1685/README.md).
- **Interrupt sources.** Each port has nine sources, port A at bits 0 to 8 and port B at bits 9 to 17. Bits 18 to 21
  are the parallel port: its pass-through at 18, two DMA contexts at 19 and 20, and a PCI error at 21. Bit 22 is the
  shared keyboard and mouse. Bit 27 is the real-time output pulse and bit 28 the real-time input pulse. The bit
  names are in `SIO_IR_SRC_*`. **Inferred.**
- **Arming one UART alone (16550 mode).** The Linux multifunction driver does the following for each port, and the Linux 8250 driver then treats the port as a plain 16550A: clear the DMA-enable bit
  (`0x10000000`, bit 28) in the port's serial control register (`0xb8` for A, `0xd4` for B), wait about 1 ms for the mode switch, drive the RS-232/RS-422 select pins 6 and 7 low (after setting them as outputs through the GPIO control-set register `0x34`; pin 6 selects port B and pin 7 port A, the order in the GPIO bullet below: it follows IRIX's `ioc3_set_proto` and the Linux v6.1 header constants `GPPR_UARTB_MODESEL_PIN` (6) and `GPPR_UARTA_MODESEL_PIN` (7); OpenBSD's header dissents.), and enable the port's pass-through source with a write of its bit to the interrupt-enable-set register `0x20` (bit 6 for
  port A, bit 15 for port B). The two bits are level sources that follow the 16550's interrupt output, so there is no acknowledge write; masking is a write of the bit to `0x24`. The interrupt handler reads the
  pending word `0x1c` and the enable word `0x20` and takes their AND, which implies `0x20` reads back the enabled set. The UART registers are the byte-wide block at `0x20178` (A) and `0x20170` (B) with the
  `^ 3` lane rule, and the clock is 22 MHz / 3. **Inferred**: Linux `drivers/mfd/ioc3.c`, `drivers/tty/serial/8250/8250_ioc3.c` and `arch/mips/include/asm/sn/ioc3.h` (db2ddb87), a driver's expectation and not a measurement.
  The pair per UART is therefore (`0x1c` bit 6 or 15, `0x20`/`0x24` bit 6 or 15) plus the 16550's own interrupt-enable register; whether the 16550 output is also gated by a modem-control bit inside the
  IOC3 block: the TL16PIR552 datasheet (SLLS222A, modem control register, printed page 30) says bit 3 enables the external serial channel interrupt, which is **inferred** to be the gate on boards that carry that part (the Fuel, Origin 200 and Octane per the Origin datasheet); the shadow register `0xd0` names bit `0x08000000` as OUT2 and for other boards, or for the pass-through bit's exact wiring, it is **unknown**, settled by reading the pending word with the 16550 enable set and bit 3 clear.
- **How IRIX arms the ports (IP27 `sio_ioc3.o`).** IRIX's base I/O serial driver programs the ring registers (`0xb0` to `0xd0`) rather than the 16550 pass-through, and calls the IOC3 interrupt-connect routine twice with one handler pointer (loaded from the object's small-data area; read as the serial interrupt routine, inferred), with the
  mask `0x1ff` (all nine port A sources, call at `0xc2c`) and `0x3fe00` (all nine port B sources, call at `0xce8`), each only when subdevice-enable bit 4 (port A) or bit 5 (port B) is set
  (`ioc3_subdev_enabled` calls with 4 and 5). The per-port enable shadow sits in the port record at +144, and `enable_intrs` (`0x8c`) and `disable_intrs` (`0xdc`) pass changes to `ioc3_write_ireg`. **Established**
  (read). A guest that wants IRIX's way must therefore use the ring registers, not the pass-through bit.
- **Acknowledge rules.** Latched sources clear when software writes a one to their status bit. The level-following
  bits do not: a port's 16550 pass-through (bits 6 and 15) and the parallel pass-through (bit 18) follow their
  sub-block, so a write to them does nothing. The transmit-ring-empty bits (0 and 9) and the receive high-water bits (2 and 11) are levels too; whether the receive-ring-full bits (1 and 10) are levels or latches is unknown ([interrupts.md](interrupts.md) has the per-bit table). **Inferred.**
  The level mask comes from the public Linux header; the parallel driver's acknowledge order is the other evidence.
- **Interrupt-output register `0x2c`.** Bits 15:0 hold a count, bits 18:16 the mode and bit 30 a diagnostic mode.
  Bit 31 reads back the output state. Bit 20 of the pin-control register routes this output to GPIO pin 0. The modes
  are: `000` drive low, `100` drive high, `101` one pulse, `110` repeated pulses, `111` toggle. Modes `001` to `011` are
  not defined. The tick is 7.8 microseconds and a pulse is three ticks, 23.4 microseconds. The count converts as
  count plus one. The tick, the pulse length and the count conversion are in the Linux header (`INT_OUT_NS_PER_TICK`, `INT_OUT_TICKS_PER_PULSE`, `INT_OUT_COUNT_TO_US`), as are the bit positions and mode encodings. All are **inferred** here. The mode behaviour as the Device Driver Programmer's Guide (007-0911-180, chapter 6) describes it was not re-read.
- **Control register `0x28` fields.** Bit 0 resets the SuperIO block. Bits 7:1 and 14:8 hold port A's and port B's
  UART byte offsets divided by 8, so the UART bases `0x178` and `0x170` appear as `0x2f` and `0x2e`. Bits 18:15 hold the
  byte-bus strobe length. Bits 21:19 name the internal master that wants the PCI bus, and bit 22 is the arbiter idle.
  The last two are diagnostic and read-only. **Inferred.** The port fields are the ones the public header names
  (`SIO_CR_SER_A_BASE`, `SIO_CR_SER_B_BASE`).
- **Serial port control.** Bits 8:0 are the receive high-water mark. Bit 17 enables hardware flow control. Bits 18 and
  19 ask for a receive record when carrier detect or clear-to-send changes. Bit 20 selects quadruple speed. Bit 28
  enables ring DMA. **Inferred.** The ring-size bit and the base-address field are already above, under the ring base.
- **GPIO pins.** Pins 0 to 8 are the meaningful ones on Origin base I/O (pin data `0x3c`, mask `0x1ff`). Pin 5 resets
  the PHY, pin 6 selects RS-232 or RS-422 for port B and pin 7 does the same for port A. That port order agrees with
  the existing `ioc3_set_proto` reading. Pin-control bit 21 routes the MicroLAN engine to pin 8. Nothing on the
  one-wire bus works until bit 21 is set. **Inferred.** One public OpenBSD header gives a different pin for the
  serial mode select, and that is the only dissent recorded.
- **Board identities by PCI subsystem.** Mainline Linux's multifunction driver picks a population from the subsystem
  device ID. `0xc300` is the IP27 BaseIO6G (ethernet with its one-wire master, both serial ports, a clock, PS/2). `0xc301`
  is the IP27 MIO (both serial ports and PS/2, no ethernet, no clock). `0xc302` is the IP27 BaseIO (ethernet, both
  serial ports, a clock, no PS/2). `0xc303` is the Origin 200 system board (ethernet, both serial ports, a clock and
  PS/2). `0xc304` is the Octane system board (ethernet, both serial ports, PS/2, a DS1685 or DS1687 at selects 1 and 2,
  and front-panel LEDs). `0xc305` is the four-port MENET, whose fourth IOC3 has no SuperIO block. `0xc306` is MENET4
  (ethernet only). The IO7, IO8, IO9 and IP34 identities `0xc307` to `0xc30a` have no entry of their own and fall through
  to the CAD DUO row (ethernet, PS/2, no serial ports, no clock). Linux never registers a parallel-port child on any
  board, so this column does not show the parallel port. **Inferred** (read from the driver, not from the
  hardware). IRIX does not use these identities.
- **Octane lightbar, system-board IOC3 only (`0xc304`).** Pin 0 drives the white lamps and pin 1 the red fault lamp,
  active high. The red polarity is **inferred**: an owner reported it on one Octane2 (written 1 and lit, written 0 and dark; 2026-10-28), but no capture is archived in this repository, so by the repository's evidence rule it is a claim, not an observation, until a console transcript of the PROM-monitor pin writes is stored with the evidence. The registers-extra constant carries the same grade. The white polarity is unmeasured (a lit or dark observation while writing pin 0 on a classic Octane or Octane2 with working white lamps would settle it); the owner's white lamps are
  presumed burned out. On that machine the PROM menu left pin register 1 at 0, pin register 0 at 1 and pins 0 and 1 read as outputs; the red lamp was briefly
  lit at power-on (seen, no register read). The front-plane LED assignments are community-sourced only. Pins 0 and 1 are outputs. The interrupt-output
  route to pin 0 was off in that capture, so how the two interact is unknown.

**Register `0xd0` (port A's shadow) and `0xec` (port B's): resolved.** It mirrors the 16550's line status (bits 7:0) and modem lines (carrier, CTS and their change flags at bits 23:16), and the driver and the firmware's diagnostic also write it to echo the modem-control value into bits 31:24 (DTR 24, RTS 25, OUT1 26, OUT2 27, loop 28); the IRIX driver reads carrier and CTS from it, not from the byte-wide modem status register (see the short answers above). The IRIX driver ORs bits into it and then writes the 16550 modem-control register, and the firmware diagnostic writes `0x13000000` (a duplicate of its modem-control write); OpenBSD writes 0. Whether the register accepts a write that changes UART state, or those writes are redundant with the modem-control write, is **unknown**: the traces show no behavioural effect of a write (established either way). Would be settled by a read-back after a write on hardware, or the IOC3 specification.

Not imported: the reset values (read since from an IRIX diagnostic's default table, see [Reset expectations](#reset-expectations)), the
ring-entry layout and the receive timer tick (no citation given; both are now read from IRIX in [ethernet.md](ethernet.md) and [ports.md](ports.md)), and the Ethernet block (already covered above in more
detail).

## Against the public drivers (reported after the reading above)

Sources: Linux `arch/mips/include/asm/sn/ioc3.h`, `drivers/mfd/ioc3.c`, `drivers/net/ethernet/sgi/ioc3-eth.c` and
`drivers/tty/serial/8250/8250_ioc3.c` (current pin), and OpenBSD `sys/arch/sgi/pci/ioc.c`, `iocreg.h`, `sys/arch/sgi/dev/if_iec.c`
and `ioc(4)` (pins in [references/documents/INDEX.md](../../references/documents/INDEX.md)). The linux-2.4.37 and linux-2.5.40 trees carry
older `ioc3-eth.c` copies that were not compared line by line.

| point | IRIX reading | public drivers | result |
|---|---|---|---|
| offsets `0x1c` to `0x150` | as in the table | Linux header and OpenBSD `iocreg.h` agree on every offset the census reached, including port A at `0xb8` to `0xd0` and port B at `0xd4` to `0xec` | agree |
| command write | ORs `0x8146` | Linux names `0x8000` (drop on parity error), `0x100` (SERR), `0x40` (parity response) plus standard bits | agree |
| control `0x28` | writes `0x7ae5e` at attach | neither driver writes it | IRIX-only; under the Linux field layout (bit 0 reset, 7:1 and 14:8 DMA poll bases, 18:15 strobe length) the value reads as poll bases `0x2f` and `0x2e` and strobe length `0xf`. Grade: established that `ioc3_attach` stores `0x7ae5e` to `0x28` (re-read in the IP35 `ioc3.o`, sha256 `5e69438504a0ae29b9076f965733428688412611a0ec55cfc086d4036d689035`, store at 0x544; the same value is read in the other two builds); inferred for every field reading of the value, which rests on the Linux header's field layout (matched in "Hardware-side facts") |
| UART byte lane | register 3 at UART+3, registers 0 and 1 at +0 and +1 | Linux uses `offset ^ 3`, so line control at +0; OpenBSD gives the UART bases `0x20178` and `0x20170` and applies the same `^ 3` | **agree after the exclusive-or**: the IRIX order is the natural register order seen through a swapped path (see [devices/ioc3/coverage.md](coverage.md)); which routine sets the swap is unknown |
| PHY reset | pin 5 low 10 microseconds, high, 500 microseconds | both name pin 5 PHY reset (mask `0x20`) | agree |
| MII | busy `0x800`, read trigger `0x400`, phy at bit 5 | same in both | agree |
| Ethernet setup | `0xfc` threshold, `0x108` = `0x1000000`, `0x114` = 0, bit 0 of `0x12c` set | Linux: threshold 15, barrier `0x100 << 16` (equal to `0x1000000`), `ertr` 0, ring size bit 0 | agree on `0x108`, `0x114`; the threshold is a tunable here |
| `emcr` start | `0xac` (field 8:3 = `0x15`, padding enable) plus duplex and promiscuous | Linux: `(RX_OFFSET / 2) << 3` plus DMA and MAC enables and padding | the receive-offset field differs by design; `ef_ioc3init` sets neither DMA nor MAC enable (a later routine does; not read) |
| inter-frame gaps `0x118` | from a table whose values are 21/21/21 full duplex and 21/11/17 half (shipped tunable file) | Linux 21/21/21 full duplex, 17/11/21 half, written second gap first: IPGR2 17, IPGR1 11, IPGT 21 | agree field for field once the order is matched (IRIX lists IPGT, IPGR1, IPGR2 from bit 0 up: 21/11/17, word `0x00110b15`) |
| one-wire `0x30` | `(pulse << 10) | (sample << 2)`, done bit 1, data bit 0; 6/110, 80/30, 520/65 | OpenBSD `iocow_pulse` identical, 6/110 for a 1 and 80/30 for a 0 | agree |
| parallel port | reads `0x20151`, read-modify-writes `0x20152` | Linux header names `0x20151` control and `0x20152` status | **agree after the exclusive-or with 3**: IRIX status `0x20151` is Linux `0x20152`, IRIX control `0x20152` is Linux `0x20151` |
| enable polling | low bits polled while bit 27 or 28 is enabled | no equivalent | IRIX-only; reason unknown |
| external interrupt | input pin 1, edge, output low | Linux has `GPCR_EDGE` and `INT_OUT_MODE`; `eiattach` sets edge bit 16, clears direction bit 1 | agree |

## Reset expectations

No driver reads a register's reset value before writing it, so nothing in IRIX depends on one. The one declared source is the
IP30 standalone register diagnostic in the public IRIX 6.5.7 tree: a table of register, access, writable mask and default,
walked by a generic test. Everything below is **established** from that table, not a measurement of the chip.

- Every default in the table is 0 except two read-only entries: the PCI identity `0x000310a9` and the revision and class word
  `0xff000000` under mask `0xfffffff0` (class `0xff`, a revision 0 part; the revision byte is outside the mask). The test
  compares a default only for those two. The read-write entries are write-pattern tested through their masks and never
  compared with their default, so the other zeros are declared and not checked. The test first resets the Ethernet block
  (`0xf0` bit 31, then waits for the arbiter-idle bit 21) and writes 0 to it.
- The table has no entry for the PCI status and command word, base address or latency timer; the PROM configuration diagnostic
  is the other source: `0x02800000` for the status and command word and 0 for the base address (see "Short answers"). Status
  `0x0280` decodes under the PCI 2.2 specification as medium DEVSEL (bit 9) and fast back-to-back capable (bit 7); those and
  the 66 MHz and capabilities bits are read-only, and bits 8 and 11 to 15 are write-one-to-clear latches that reset to 0
  (inferred: the chip is assumed to follow the specification's Status layout).
- Writable masks the table uses (established): serial and Ethernet ring pointers `0x3f8` (the diagnostic's comment cites IOC3
  specification 4.5.1, page 96, for the two ignored top bits), serial receive timer `0xfff`, Ethernet receive ring base low
  `0xfffff000`, receive barrier `0xffff0000`, receive timer `0x7ff`, transmit ring base low `0xffffc001`, transmit pointers
  `0x3f80`, buffer index `0xffffdf1f`, station address low `0xfffffffe` and high `0xffff`, GPIO data `0x1ff` (listed, not tested). The mask for serial port B's control
  register in the table equals the pointer mask; it reads like a slip and the entry is not tested.
- Explicit resets software issues, each returning the block to the all-zero state the table describes (inferred): `0x28` bit 0
  for the SuperIO block, bit 31 of a serial port's control register for its DMA channels, `0xf0` bit 31 for the MAC (IRIX then
  writes 0 to `0xf0` and clears the four Ethernet pointer registers) and bit 30 of `0x8c` for the parallel DMA state machine.
- The 16550 shadow registers (`0xd0`, `0xec`) are a live mirror of the UART lines, not a stored register; the table lists 0 for
  them. IRIX reads carrier from them, so a reset read of the idle lines is inferred, not 0.
- Unknown: the reset value of every register the table omits (the byte-wide UART, parallel and keyboard configuration
  files belong to the external Super I/O part) and whether the zero defaults were measured;
  would be settled by IOC3 specification 4.5.1 (not held; text and artifact searches of the Library found no IOC3 specification) or
  by reading each register after a PCI reset on hardware before any write.

## Octane2 register reading

The PROM command monitor on one Octane2 (chip revision 1) read configuration space and part of the register block after firmware initialisation (`docs/system/mips/sgi/hardware/ioc3.rst` in QEMU `sgi-origami` 632d1149b12c, "Measurements"). **Established** as readings of that unit; none is a reset value.

- Configuration: `0x04` `0x02800146`, `0x08` `0xff000001`, `0x0c` `0x00002800`, `0x10` the base address, `0x14` and `0x18` 0, `0x1c` the same value as the base address (meaning unknown), and `0x20` to `0x3f` repeat `0x00` to `0x1f`. So `0x2c` returns the latency word and `0x3d` reads 0: the chip has no subsystem identity registers (**inferred** from the repeat).
- Window `0x00` to `0x10` read the configuration header; `0x14` read `0x00500010`, although configuration `0x14` read 0.
- `0x1c` `0x60000804` (receive high water on both ports, and bits 29 and 30) with `0x20` 0.
- `0x28` `0x00678000`: strobe length `0xf`, requester field 4, arbiter idle set, both UART port fields 0.
- `0x30` `0x3`; `0x34` and `0x38` both `0x002000f3`, so the clear address reads the control word.
- `0x3c` `0x12d`, matching the nine pin registers `0x40` to `0x60` bit for bit.
- `0xf0` `0x00201200` (arbiter idle 21, buffer RAM size 12, parity 9); `0x130` `0x80000000` (idle, index 0); `0x148` `0x21` (PHY address 1); `0x14c` `0x7809`.

## Register map

One 32-bit PCI memory base address (config `0x10`, 1 MB) covers every window; offsets below are from it (IRIX header names, **established**; the byte-level table is "Register inventory" and [registers.md](registers.md)).

| range | contents |
|---|---|
| `0x00000` to `0x001ff` | main block, 32-bit registers: interrupts `0x1c` to `0x24`, control `0x28`, interrupt output `0x2c`, one-wire `0x30`, GPIO `0x34` to `0x7c`, parallel DMA `0x80` to `0x98`, keyboard and mouse `0x9c` to `0xac`, serial `0xb0` to `0xec`, Ethernet `0xf0` to `0x150` |
| `0x04000`, `0x08000`, `0x0c000` | 16 KB alias pages for user mapping: the interrupt-output register alone, serial port A's seven registers, serial port B's; same order and 4-byte stride as the main block, so port A runs `0x8000` to `0x8018`; transmit consume, receive produce and the shadow are read-only through the alias (the IRIX header marks them so) |
| `0x20000` to `0x201ff` | SuperIO window, byte-wide: UART configuration `0x20141`, keyboard configuration `0x20142`, parallel registers `0x20150` upward, a real-time-clock address and data byte pair at `0x20168` and `0x20169` (the names the IRIX header gives; Linux's header puts them at `0x2016b` and `0x2016a`) that no shipped IRIX routine reaches and no census site touches, so their role is a header name only (inferred), UART B at `0x20170`, UART A at `0x20178` (IRIX numbering; Linux's byte offsets are these exclusive-or 3) |
| `0x40000` to `0x7ffff` | Ethernet buffer RAM for diagnostics: 256 KB of address space, 128 KB of 16-bit RAM (see "Error behaviour") |
| `0x80000`, `0xa0000`, `0xc0000`, `0xe0000` | byte-bus device selects 0 to 3, byte-wide; select 0 is the Origin 200 clock, 1 and 2 the Octane clock's address and data ports |

Configuration space: identity `0x00`, status and command `0x04`, revision and class `0x08`, latency `0x0c`, base address `0x10`, a repeat of `0x00` to `0x1f` at `0x20` to `0x3f` (there is no subsystem identity register, see [Octane2 register reading](#octane2-register-reading)), error address `0x40` and `0x44` ([boards.md](boards.md#configuration-space-and-the-chip-window)). Accesses are 32-bit words except the SuperIO window and byte-bus selects, which are byte-wide; a wider access to those is unsettled ("Error behaviour"). The IRIX header also carries a second, lower set of SuperIO offsets for Indy-class machines (ports at `0x18` and `0x20`); every Origin and Octane build selects the layout above. The SuperIO block is an external part behind the byte bus that the chip fronts, which is why its reset and strobe timing live in `0x28` (inferred from the board block diagram in 007-3439-002).

## Bring-up sequence

Four orders are read. Each is **established**: what a driver does, not a statement of what the chip requires.

1. **IP27 PROM console** (public PROM source, which agrees with the datasheet's account of the shipped PROM). Set master and memory-space enable in the command word and write `0xff00` to the latency word; write `0x28` with port A's UART offset divided by 8 in bits 7:1 (`0x2f`), port B's in bits 14:8 (`0x2e`) and a byte-bus strobe length of 4 in bits 18:15, which is `0x00022e5e`; store 0 to the GPIO data register `0x3c`; set pin-control bits 20 (interrupt output to pin 0), 21 (one-wire to pin 8), 7 and 6 (the two transceiver-select pins as outputs) through `0x34`. Then the UART through the byte window alone: wait for transmitter empty, set the divisor latch, write the divisor high then low, write twice the pre-divider (6) to the scratch register while the latch is still selected, write line control for 8 data bits and 1 stop bit, clear the interrupt enables, enable the FIFOs and then reset both, and set DTR and RTS in modem control. After this the PROM polls line status; it uses no interrupt and no DMA. The IRIX kernel stores `0x7ae5e` to `0x28` instead (strobe length `0xf`).
2. **IRIX kernel attach**: command word OR `0x8146`, `0x28` ← `0x7ae5e`, latency word, `0x34` ← `0xc0`, all enables cleared, `0x1c` ← all ones, then the per-function attach (the order is in the `ioc3_attach` entry above). Serial reset, then the ring base, are under "Serial ports"; Ethernet is in [ethernet.md](ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them); the keyboard and mouse and parallel orders are under "Keyboard and mouse" and in [coverage.md](coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources).
3. **Base I/O diagnostic, serial DMA** (a register trace of the shipped diagnostic running on an emulated machine; not a hardware capture). The same ten steps run on both ports: control ← `0x80000000` (channel reset), ← 1, all four indices ← 0, control ← `0x001201ff` (high-water mark 511, hardware flow control, quadruple speed), modem control `0x13` (DTR, RTS, loopback) and the shadow ← `0x13000000`, transmit producer ← `0x3f8`, ring base ← 1 KB rings (size bit clear), receive timer ← `0xfff`, control ← `0x101201ff` (ring DMA on); on a failure control ← 0. Three points a model must keep: the producer index is written before the ring base and before DMA is enabled, so the engine has to start on the enable and not only on the producer write; the diagnostic never reads a register of the serial block, only the receive ring in memory and the status register; and in loopback each sent character returns to the same port's 16-byte receive FIFO while the ring keeps filling.
4. **Linux 16550 mode** (an alternative to the ring engine): see "Arming one UART alone" under "Hardware-side facts". OpenBSD does the same and also writes 0 to both shadow registers to enter pass-through.

Minimum for a console: the command word, `0x28`, the pin registers and one byte-wide UART. The firmware's base I/O diagnostic fails its slot without the serial DMA rings, so a machine that reaches the firmware monitor needs them (inferred from the diagnostic's expectations on an emulated machine).

## Interrupts

- **Two outputs.** The Ethernet block has its own status and enable pair (`0xf4`, `0xf8`) and its own PCI line, A. The rest of the chip shares one status register `0x1c` and enable pair `0x20`/`0x24` and uses a second line; the status register has no Ethernet bit. IRIX picks the Bridge input for that second line, one of the two inputs B and A the board can wire it to, by the rule in [boards.md](boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses); OpenBSD maps Ethernet to pin A and the SuperIO line to D for an on-board chip. **Established.**
- **Level.** A line is asserted while status AND enable is non-zero. The IP27 and IP35 builds of IRIX (with the polling workaround built in) compute that AND from `0x1c` and their own shadow of the enabled bits and do not read `0x20`. The IP30 build's pending routine has a load of `0x20` (census site; the routine was not read in full), the source's other branch reads `0x1c` and `0x20`, and its register header names both enable words as readable by kernel code, so `0x20` reads back the enabled set (established); what `0x24` returns on a read is unknown, settled by a read on hardware.
- **Sources of `0x1c`**, per port (A at bits 0 to 8, B at 9 to 17): transmit ring empty, receive ring full, receive high-water, receive timer expired, carrier-detect change, clear-to-send change, 16550 pass-through (bits 6, 15), explicit transmit completion, DMA PCI error. Then parallel pass-through 18, parallel contexts A and B 19 and 20, parallel PCI error 21, keyboard and mouse 22, real-time output pulse 27 and input pulse 28. An Octane2 also read bits 29 and 30 set ([Octane2 register reading](#octane2-register-reading)). Unknown: what raises them; an IOC3 specification or a read on hardware while provoking sources would settle it. The board test of the Origin 300 expects the receive-timer source at bit 3 (port A) or 12 (port B) once the timer has run out (established).
- **Acknowledge.** See "Acknowledge rules" under "Hardware-side facts", and [interrupts.md](interrupts.md) for the evidence, the per-bit table with ratings and OpenBSD's service sequence. Receive high-water (bits 2, 11) is also level-following in effect: IRIX 6.5.30's ring console enables it, never writes it back, and a model that latched it stormed, so the bit falls when software consumes entries below the mark (**inferred** from that run on an emulated machine).
- **Ethernet sources** (`0xf4`, bit meanings in [ethernet.md](ethernet.md#mac-control-and-interrupt-bits)): bits 0 to 5 receive timer, receive threshold, receive overflow, receive buffer overflow, receive memory error, receive parity error; bit 16 transmit empty; bits 17 to 26 retry limit, excessive deferral, late collision, giant frame, transmit buffer underflow, explicit completion, collision-counter wrap, deferral-counter wrap, transmit memory error, transmit parity error. IRIX enables all but bit 16 (`0x7fe003f`), takes `0xf4` as write-one-to-clear and writes back the whole word it read. Linux enables the receive timer and no other receive source, so a receive delivery must raise the timer source.
- **Parallel.** The pass-through completes a transfer: IRIX quiets the service bit in the port's extended control register first, then writes bit 18 and masks it; the two context bits are written to `0x1c` directly. The service and fault enables are the PC ECP register's: bit 2 set disables DMA and all service interrupts, bit 4 clear enables the falling-FAULT interrupt in ECP mode (Texas Instruments TL16PIR552 datasheet SLLS222A, Table 20, printed page 45; **established** for that part, which the datasheet identifies on the Fuel, Origin 200 and Octane boards, and inferred for other boards). IRIX holds both set while idle and clears bit 2 when it arms DMA, which agrees (inferred).
- **Keyboard and mouse.** One shared source, bit 22, latched; the handler reads both receive registers and sorts bytes by their valid flags (Linux `ioc3kbd.c`, the datasheet's reading; established).
- **Polling workaround.** While bit 27 or 28 is enabled, IRIX keeps bits 22:0 out of the hardware enable and polls them each tick; see "Interrupt registers".

## DMA and descriptor formats

All masters sit behind the Bridge and use its address translation; IRIX hands them 64-bit direct addresses (Hub target in bits 63:60, attribute bits 59:56). Formats, each rated where it is defined:

| structure | where |
|---|---|
| serial rings: one base pair `0xb0`/`0xb4`, four rings (A transmit, A receive, B transmit, B receive), 8-byte entries of four data and four status or control bytes, byte-offset indices in steps of 8 | "Short answers", "Serial ports" and [registers-extra.md](registers-extra.md) |
| Ethernet transmit descriptor, 128 bytes | [ethernet.md](ethernet.md#transmit-descriptor-established) |
| Ethernet receive ring (512 buffer addresses) and receive buffer header | [ethernet.md](ethernet.md#receive-ring-and-receive-buffer-established) |
| parallel-port contexts A and B (address, count and flags, shared control) | [coverage.md](coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources) |

Facts the format pages do not carry (software expectations from the IRIX and Linux drivers):

- **Ring size and alignment.** Serial rings are 1 KB when `0xb4` bit 0 is clear and 4 KB when set; the base is 4 KB aligned (bits 31:12) and the block is four times the ring size. The Ethernet receive ring base is 4 KB aligned (`0x104` bits 31:12). The transmit base accepts 16 KB alignment (`0x12c` bits 31:14), and the IRIX driver states that a ring is aligned to its own size: 16 KB for 128 descriptors, 64 KB for 512 (IRIX uses 512, Linux 128).
- **Who advances which index.** On the serial rings hardware advances the transmit consume and receive produce indices, and software can also write them (the Origin 300 board test does; it is not a driver path). Transmit consume bits 27:24 count bytes held in the unpacker and receive produce bits 26:24 bytes held in the packer; writes do not set them. On the Ethernet receive ring this is inverted: the ring holds buffer addresses that software supplies, so software advances the produce index (`0x110`, byte offset, arm in bit 31) and hardware advances the consume index (`0x10c`). On the transmit ring software advances produce (`0x134`) and hardware consume (`0x130`, bit 31 idle); both are byte offsets, entries shifted left by 7. **Established**; the IRIX header names the roles and both drivers' handlers agree.
- **Receive completion.** Hardware writes the buffer's two header words, then advances the consume index and raises the receive-timer source. The buffer's valid bit is the real completion test (OpenBSD and the PROM netboot driver both rely on it); software zeroes the header words when it recycles a buffer. Whether silicon refuses to overwrite a buffer whose valid bit is still set is **unknown**, settled by posting a buffer with the bit set on hardware.
- **Receive barrier `0x108`.** No driver advances it: IRIX and Linux each write one constant (a crosstalk barrier attribute shifted into the address field) and OpenBSD writes 0. A register that stores the value and acts on nothing satisfies all three. The IRIX header documents bits 31:16 as the barrier (`ERBAR_RXBARR_MASK`) and bit 8 as its enable (`ERBAR_BARRIER_BIT`, `0x0100`); the written constant `0x01000000` lands in the barrier field with bit 8 clear, so the mechanism is also switched off by the encoding (established; IRIX 6.5.7 `sys/PCI/ioc3.h` lines 730-732). IRIX gets the constant by shifting a crosstalk barrier attribute down by 32, and Linux reaches the same value by another route.
- **Descriptor and ring byte order** is under "Byte order".

## Byte order

- **Register and DMA words are big-endian in the structures drivers build.** All three drivers write the descriptors, ring entries and receive headers as plain host values and use frame bytes and serial characters in host order, with no correction. The IOC3 has no byte-order control of its own that any of them writes. **Established.**
- **Bridge DMA swap bits.** Linux and OpenBSD clear them for the IOC3; IRIX's mappings request neither the byte-stream nor the word-values flag, so the slot keeps whatever firmware left (IRIX 6.5.30 `unix.IP27` and `unix.IP35`, read in disassembly). Device-register bit 13 (programmed-I/O swap) is written only by the generic mapping routine, which clears it for the IOC3 window ([coverage.md](coverage.md#the-byte-lane-question-settled-at-the-pci-level-one-residue)).
- **Byte lanes of the byte-wide window.** IRIX offsets and Linux offsets differ by an exclusive-or with 3 for every byte register, and by 2 for halfwords; the full account, with the unresolved cause, is in [coverage.md](coverage.md#the-byte-lane-question-settled-at-the-pci-level-one-residue). A byte-wide register N sits at byte offset N from its block base in IRIX numbering.
- **What the chip does on the DMA path is unknown, and the rule a model should adopt is inferred.** IRIX's driver guide (007-0911-180, as the datasheet reads it) places a byte the device puts at PCI offset o at host offset o XOR 3 on a swap-clear slot, which makes IRIX's big-endian structures right only if the chip places each structure's offset-0 byte at PCI offset 3 of its 32-bit word. Adopted rule (**inferred**, because IRIX, Linux and OpenBSD all work on real chips with the structures they build): treat every descriptor, ring entry and header as 32-bit big-endian words; a 32-bit access goes at the word's address unchanged, and a sub-word access of n bytes at host address a goes at `a XOR (4 - n)` (bytes at `a ^ 3`, halfwords at `a ^ 2`). The rule fixes where each structure byte lands; it does not say how the chip orders bytes inside a PCI data phase. No IOC3 specification is held; that would be settled by IOC3 specification 4.5.1 or a DMA capture on a PCI analyser.
- **What the guests program, in detail.** OpenBSD clears both Bridge DMA swap bits for the IOC3 (and for the IOC4 and RAD1) when it configures the device; Linux clears the direct-window bit for it by a PCI-ID fixup. IRIX 6.5.30 never writes them: the `ef` driver's mapping requests carry neither the byte-stream nor the word-values flag, so the slot keeps what firmware left. The IRIX 6.5.5 and 6.5.7 source agrees for the Ethernet and serial paths. **Established.**
- **Swap-set.** Setting the slot's active DMA swap control moves every IOC3 byte from its swap-clear position to that position XOR 3 within its 32-bit word, descriptors and payloads included. Bridge Table 36 applies Appendix A to DMA (set selects the byte-stream Tables 65 to 68, clear the `k ^ 3` Tables 73 to 76) and the driver guide's byte-stream and word-values orders say the same; **established** for 32-bit data phases given the chip's 32-bit PCI interface. The absolute swap-set result is **unknown** because the chip's own swap-clear placement is undocumented.
- **Bus width.** The OCTANE Technical Report (page 2-25) says a 32-bit PCI interface; the Origin and Onyx2 theory of operations (007-3439-002, Figure 2-25, printed page 69) draws a 32-bit parent bus for the Origin 2000 BaseIO. Not stated separately for the Origin 200 base board.

## Error behaviour

- **PCI errors.** The attach code enables parity response, SERR and drop-on-parity-error in the command word. `ioc3_error_handler` prints the status-word cause (parity, SERR, target and master abort bits) and then decodes the error address record: config `0x40` bit 0 valid, bits 4:1 the master (0 to 4 serial A and B transmit and receive and parallel, 8 to 12 Ethernet), bit 5 more than one error, bits 31:6 address, `0x44` the upper address; a write of 1 to `0x40` clears it. Layouts and master numbers: [coverage.md](coverage.md#error-address-registers-config-0x40-0x44-established-decode) and [boards.md](boards.md#configuration-space-and-the-chip-window). Masters 5 to 7 and 13 to 15 are unnamed (unknown, silicon only).
- **Per-block error sources.** Each serial port has a DMA PCI-error source (bits 8 and 17), the parallel port bit 21 (IRIX then disables DMA, reads the busy flags to find the active context, recovers the residual from that context's count and resets), and the Ethernet block has memory-error and parity-error sources for both directions ([ethernet.md](ethernet.md#mac-control-and-interrupt-bits)). IRIX re-initialises the Ethernet interface on receive overflow, buffer overflow, memory error and parity error, and on transmit buffer underflow, memory error and parity error; it only counts retry-limit, excessive deferral, late collision and giant frames.
- **Serial receive status byte** carries overrun (bit 0), parity (1), framing (2), break (3) per character, plus the carrier and clear-to-send levels and two validity flags (see "Short answers", ring layout). A looped-back character the ring cannot take waits in the packer and the 16550 FIFO and then overruns the 16550 (inferred, from the 16550's behaviour on a line).
- **Buffer-RAM parity.** The RAM is 16 bits wide in 32-bit slots of the `0x40000` window: bits 15:0 data, bit 16 stored parity, bit 17 the checker's answer on a read. The checker answers only while `0xf0` bit 9 (parity enable) is set, and reads zero above bit 17. The firmware's `enet_ssram` test, run on an emulated machine, requires: `0x0000aa55` and `0x000157aa` read back as written; `0x0000bad1` reads `0x0002bad1` and `0x0001bad0` reads `0x0003bad0` (even parity across 17 bits is the simplest rule that separates them; four words, so **inferred**). Whether bit 17 on a write generates parity or is ignored is **unknown**: the Fuel base I/O diagnostic expects generation (`0x20001` written, `0x10001` read), established, not a measurement. Settled by a revision-matched write and readback on hardware. OpenBSD's size probe compares its second read as a whole word against `0xaa55`, so on the Origin 200 that read returns exactly `0xaa55` (established through the printed 128 KB; inferred for the word).
- **Buffer-RAM parity, more detail.** The firmware's `enet_ssram` test never writes bit 17 in the four words above, so the bit it requires back is one the chip produced; it writes MAC control `0x200` (parity enable alone) before the first access and leaves it set through the size probe. Its address-walk phase writes bit 17 set and reads it back clear without complaint. The four patterns do not separate an ignored bit 17 from parity generation, and nothing here separates "bit 17 is a checker's output" from "a generator's output that software reads back"; SGI's diagnostics manual names the logic under test as parity generation and checking (established). A capture where software wrote bad parity and read the parity bit itself back changed would settle it. The Fuel base I/O diagnostic (`io8bt`, held binary sha256 `3d057d1fcc28a06aef48a2ff439aaface9493e904a67e9ca9f72d82a0a00673a`) runs with MAC control `0x200` and writes `0x20000`, `0x2ffff` and `0x20001` to the first slot with 32-bit accesses; disassembly shows its first walking-one iteration ORs `1` into `0x20000` and stores `0x20001` at `0x1000a100`, and the screen text requires `0x10001` back for that write. That is established for write-time parity generation, not a measurement. The IRIX header's parity mask `0x00010000` (identical in Linux's `asm/sn/ioc3.h`) is the stored parity bit and both drivers mask reads with it; the header does not describe bit 17 because no driver reads it. No public driver or reviewed source defines bit 17 on a write, so the rule is **unknown**; an IOC3 specification or a revision-matched write and readback with odd data parity on hardware would settle it.
- **Hardware-flow-control loopback.** The Origin 300 board test expects clear-to-send to read asserted in loopback with hardware flow control on and RTS clear; whether the engine drives RTS itself or the loopback routes differently is **unknown**, settled by a capture of the shadow in loopback with flow control off.
- **Bad accesses.** The width of a wider-than-byte access to the byte-wide windows is not settled by any source (no correct driver issues one); unknown, settled by a guest-side wide load on hardware.

## Timing and ordering

- **Serial reset** waits on `0x28` (requester field 4 or more, or idle bit 22) after the channel reset write; pause and drain waits are bounded at one million tries ("Serial ports"). The early console path has no timeout.
- **Index and ring order.** Software writes its produce index after filling the entry, and the engine starts on the enable as well as on the producer write (diagnostic order above).
- **Receive timer.** The 16 kHz timer (reload in `0xcc` bits 11:0, count in 27:16) starts at the first character received after bit 31 of the consume index arms it; an expiry posts what the packer holds and spends the arm. IRIX loads 160 (10 ms). Whether later characters restart it and whether an expiry over an empty ring raises the source are **unknown**; an `SRTR` read after a burst, and the status register after an expiry over a drained ring, would settle them. **Inferred** from the Linux driver comments and the IRIX console's behaviour.
- **Pause and drain.** Receive drain (bit 27) reads back set until done and, per Linux, needs ring DMA enabled and room in the ring. A pause freezing the receive timer and a transmit delay is a model choice; unknown on hardware.
- **Ethernet.** Bring-up order is in [ethernet.md](ethernet.md#bring-up-order-established-irix-657-source-the-6530-objects-stores-agree-wherever-the-chip-page-lists-them). A write to the receive produce index is what restarts placement of a held completion (both drivers' handlers). IRIX reads the status register and writes the same value back, then re-arms the receive timer, before it examines the ring; no path may write back a status value read before work that can raise a source. A frame cannot complete sooner than the wire allows (two 60-byte frames at 100 Mbit/s are 9.6 microseconds of serialisation alone); a model that completes at once lost 16 of 50 pings in a traced IRIX boot and none with a 1 ms delay (observed on the model, not on hardware).
- **Interrupt output.** The Origin 300 board test requires that a fixed-level command (`0x80040001`) is visible to the very next read, that a periodic mode toggles between reads, and that any rising edge posts status bit 27 even when masked (established from the diagnostic; the posting edge is **unknown**).
- **PS/2.** A byte write is complete when the write-pending bit clears (IRIX polls up to 250 times at 50 microseconds); each character takes one PS/2 character time (0.66 to 1.1 ms). Release of a clamped clock follows the read that empties the holding; whether the chip resumes inside the read is **inferred** against IRIX's acknowledge order.
- **One-wire.** One slot per write of `0x30`, done bit 1, line bit 0, slot times in microseconds (presence 520 or 500 low with a 65 recovery; read 6 and 13; write 0 80 and 30; write 1 6 and 110).

## Algorithms

- **Multicast hash:** CRC-32 over the six address bytes, low six bits reversed; test vectors in [ethernet.md](ethernet.md#multicast-hash-filter-established).
- **Receive checksum.** Bits 15:0 of the first receive word are the 16-bit one's-complement sum of the frame from the MAC header through the trailing FCS; the driver finishes the transport checksum from it. The sum is exact: a wrong non-zero value that folded to all ones would make the driver trust a corrupt packet (the zero value is the only safe alternative). **Inferred** from the IRIX and Linux receive routines.
- **Transmit checksum.** With the command word's checksum bit set the chip sums the whole frame in one's complement and stores the folded result at the byte offset in the command word, counted from the destination address; the driver pre-loads that field with the pseudo-header sum. Only the one TCP or UDP checksum is inserted; the IP header checksum is software's. Revision 0 omits the final complement ([boards.md](boards.md#pci-revision-and-the-phy)).
- **Pad.** With `0xf0` bit 2 set the chip pads a frame under 60 bytes with zeros to 60 before the FCS (inferred from the register's name and Linux's description; two drivers pad in software, one relies on the bit).
- **One-wire address checks:** CRC-8 and CRC-16 ([ports.md](ports.md#one-wire-station-address)); the IP30 `crc16` routine step is read under "One-wire bit and byte routines".
- **UART clock.** The 16550's input clock is the 22 MHz crystal (the IRIX header says 22,000,000; the real crystal is likely 22.1184 MHz, inferred from the 460,800 baud rating) divided by the pre-divider written to scratch register 7 with the divisor latch set (IRIX and the PROM write 6, a divide of 3; the stored value is twice the divider), then by 16 and the 16550 divisor. **Inferred**; a model that stores scratch as plain storage still boots but computes a wrong host baud rate.
- **Interrupt output timing.** Tick 7.8 microseconds, pulse three ticks (23.4), count converts as count plus one, supported raw counts `0x0002` to `0xfffe` (Linux header; the datasheet's reading of IRIX Device Driver Programmer's Guide 007-0911-180, chapter 6, pages 135 to 139, agrees on pulse and square-wave behaviour; the guide was not re-read here). A square wave changes state every interval, so a cycle is twice the interval. **Inferred** (public headers and a guide); raw counts 0, 1 and `0xffff` are undefined.
- **Serial receive high-water mark** counts ring entries, not characters (three quarters of a ring: 384 for 512 entries; Linux derives characters divided by 4). **Inferred** from driver code and the traced IRIX values.

Not applicable (pixel formats and arithmetic): the chip handles no pixel, texel or image data; its datapaths carry serial characters, Ethernet frames and parallel-port bytes.

## Errata and driver workarounds

- **PCI revision 0 transmit checksum.** The IRIX Ethernet driver disables transmit checksum offload on a part whose revision byte is 0, because the sum is not complemented before it is written (driver comment; established about the chip).
- **Pointer clearing after MAC reset.** The IRIX driver writes 0 to the four Ethernet consume and produce registers after resetting, commenting that IOC3 specification 4.4 lists this as an erratum.
- **Real-time interrupt polling.** The build-time workaround `RTINT_WAR` ("Interrupt registers"); the hardware defect behind it is unknown, settled by a published IOC3 erratum.
- **No atomic pending test.** Reading pending and enable is two reads, so IRIX holds a lock around every enable change so that "no enabled interrupt pending" is trustworthy.
- **One-wire identity lookup skipped on BaseIO and MENET boards** in `ioc3_attach`; IRIX's own comment calls the path-name test the wrong way and refers to a bug number. Any other board runs `nic_ioc3_vertex_info`.
- **Octane (HEART) host-side cache handling.** On IP30 builds the Ethernet driver writes back and invalidates the receive buffer headers and the ring entries it posts; this is the host's coherency problem, not an IOC3 erratum.
- **PHY workarounds.** The IRIX driver applies a per-PHY register patch table after reset, and for an ICS1890 with a partner without auto-negotiation that stops it completing, disables and re-enables auto-negotiation (a driver comment cites an ICS1890 release note, revision J version 3).
- **Linux quirks, not chip behaviour.** Linux sizes the buffer RAM by probing offset `0x10000`, inside the smaller RAM, so it always reports 128 KB; IRIX and OpenBSD probe `0x20000`. Linux's 16550 offsets are the IRIX offsets exclusive-or 3. OpenBSD's header assigns the serial mode-select pins the opposite way round from IRIX and Linux (pin 7 port A, pin 6 port B).
- **OpenBSD's shadow writes.** It writes 0 to both shadow registers to enter pass-through; nothing else software does needs a shadow write, and the register stays a mirror.
- Unknown: the chip's own errata list beyond the two the IRIX driver names; would be settled by IOC3 specification 4.5.1 or 4.51 (the Linux driver cites 4.51, the IRIX header 4.4 and the diagnostic 4.5.1; no difference is visible between them in the headers).

## Revision differences

- **PCI revision byte** (config `0x08` low byte): IRIX keeps it, reports it in the hardware inventory and acts on it once: revision 0 turns transmit checksum offload off ("Errata and driver workarounds"). Any other revision difference is unknown, settled by IOC3 specification 4.5.1 or by register reads from parts of known revision.
- **Revisions seen.** Revision 1 with 128 KB buffer RAM on all 31 published OpenBSD Origin 200 boots (established on those machines); the same revision carried for the MENET boards and the Origin 300 IO-8 (inferred from a carried summary); a PROM diagnostic records config word `0x08` as `0xff000000` for a revision 0 part (established); silicon revision C (a photographed part marked `L2A0366 / IOC3 Rev. C / SGI 1996 / 099-0126-003`) reports PCI revision 1, so the two numbers are different scales. An Octane2's chip reads revision 1 ([Octane2 register reading](#octane2-register-reading)). Classic Octane and Origin 2000 BaseIO revisions: unknown, settled by a published `hinv -v` or boot capture of those machines.
- **Specification revisions.** The IRIX header tracks IOC3 specification 4.4, the IRIX Ethernet driver cites 4.5 (23 February 1996), the IP30 register diagnostic cites 4.5.1 and the Linux driver 4.51; no difference between them shows in the headers (established). The specification itself is not held.
- **Board differences** (functions enabled, PHY, interrupt input, buffer RAM size, clock part and select, one-wire part) are per board, not per chip revision: [boards.md](boards.md).
- Unknown: whether any register behaviour differs between PCI revisions 0 and 1 beyond the checksum complement; would be settled by IOC3 specification 4.5.1 or by running the register diagnostic on a revision 0 part.

## Software expectations

- **IRIX 6.5.x** (public source 6.5.7, objects 6.5.30): drives serial through the ring engine (never the 16550 interrupt), Ethernet through `ef`, keyboard and mouse through the PS/2 engine, the parallel port through a DMA driver and the real-time interrupt pins through an external-interrupt driver; reads carrier and clear-to-send from the shadow register; picks functions by the board record, not by the PCI subsystem identity ([boards.md](boards.md)).
- **PROM** (IP27 console source, PROM configuration diagnostic, base I/O diagnostic, netboot driver): console by polled byte-wide UART, configuration check of command and base address, serial DMA loopback, polled Ethernet; see "Bring-up sequence" and "PROM netboot driver".
- **Linux** (`mfd/ioc3.c`, `ioc3-eth.c`, 8250 and PS/2 drivers at the commit in the table below): picks functions by PCI subsystem identity, drives the UARTs in 16550 mode (DMA enable clear, mode-select pins low, pass-through source enabled), takes no parallel child on any board, clears the Bridge DMA swap bits.
- **OpenBSD** (`ioc.c`, `if_iec.c`): pass-through only for serial, shadow registers written 0, no ring engine, a parallel child on some boards, one-wire read by `owmac`.
- Point-by-point agreement and conflicts: [Against the public drivers](#against-the-public-drivers-reported-after-the-reading-above). The page's other sections state each expectation where it applies.

## Board wiring

Which functions each board enables and where the SuperIO interrupt lands: [boards.md](boards.md#which-functions-a-board-enables-and-which-bridge-input-its-superio-interrupt-uses). GPIO pin assignments, all **inferred** (driver expectations, not schematics) unless marked:

| pin | use | boards |
|---|---|---|
| 0 | interrupt-output route (pin control bit 20); white lamps on Octane (active high, Linux) | Origin base I/O; Octane system board |
| 1 | external interrupt input, edge (`eiattach`); red fault lamp on Octane (active high; **inferred**: owner-reported on one Octane2, not archived, see the lightbar bullet) | Origin base I/O; Octane |
| 2, 3 | Octane board inputs: both read high in the owner's Octane2 capture (pin data `0x12d`, **established**); OpenBSD defines pin 2 as 1 on an Octane and 0 on an Octane2, which the capture contradicts for the Octane2 | Octane system board |
| 5 | Ethernet PHY reset (low 10 microseconds, high, 500 microseconds) | Origin base I/O |
| 6, 7 | serial transceiver mode select, RS-232 or RS-422: pin 7 port A, pin 6 port B in the IRIX and Linux headers (OpenBSD dissents) | Origin base I/O |
| 8 | one-wire bus (pin control bit 21 routes it; nothing on the bus works before) | boards with a station-address part |

Pins 0 to 8 are the meaningful nine (pin data mask `0x1ff`); `0x40 + 4n` gives one register per pin (Linux reserves sixteen). PHY addresses: 31 (DP83840A, Origin 200), 1 (DP83843, Origin 300 and Fuel; ICS1890, Octane), unknown on the Origin 2000 BaseIO ([boards.md](boards.md#pci-revision-and-the-phy)). The Octane lightbar is driven only on subsystem `0xc304`; the white lamps' polarity is unmeasured, and how the interrupt-output route to pin 0 interacts with them is unknown. Octane IP30 parallel population: IEEE 1284-C connector (Octane Owner's Guide 007-3435-004, page 301), OpenBSD attaches LPT on frontplane `030-0891-`, and an Octane2 with frontplane `030-0891-003` reports `plp1`; the Fuel parallel port is in [../ecplp/ecp-fuel-public.md](../ecplp/ecp-fuel-public.md). The Bridge input a board's SuperIO interrupt reaches is established (input 4 on the Octane), and the physical wiring is unknown ([boards.md](boards.md)).

## PROM netboot driver

The base I/O PROM of the Origin 200 and 300 carries its own IOC3 Ethernet driver for BOOTP and TFTP (one driver, byte-identical in structure on both; read from the shipped PROMs, **established**). It polls and never takes an interrupt: receive timer `0x114` and threshold `0xfc` stay 0, the produce index is written with bit 31 clear, and the consume index `0x10c` is written to 0 once and never read; the driver keeps its own count. The valid bit of the first header word in the buffer at its next ring position is the whole completion test; it drains forward until a clear bit or its own produce index. It posts at most 65 buffers in the 512-entry ring, zeroes both header words of each, writes the ring entries and then writes the produce index once. It programs the receive offset field as 17 (34 bytes), with promiscuous, pad and buffer-RAM parity; the IRIX 6.5.30 object stores 21 ([ethernet.md](ethernet.md#receive-ring-and-receive-buffer-established)); the datasheet reads 33 halfwords from the 6.5.7 source, a difference not reconciled here, and the offset is each driver's buffer-layout choice. Frames under 89 payload bytes are copied inline into the descriptor, both command words stored before `0x134`. It acknowledges `0xf4` by writing back what it read and decodes only the error sources, and contains no `sync` or cache instruction. **Inferred:** a completion it cannot see stalls it for good. Further read from the same PROM code (established): the receive poll reads exactly one 32-bit word, the first header word of the buffer whose address sits in the ring entry at the driver's own next position, and enters its receive loop only when bit 31 of it is set; its own ring position advances by one per completion and wraps at 512; it zeroes both header words of each buffer before publishing it and publishes a refill batch with one produce-index write, so every entry below the index is prepared first. On transmit, frames under 89 payload bytes (every TFTP acknowledgement) are copied inline into the descriptor with destination, source, ethertype and payload together; longer frames use the descriptor's pointer form; the driver does not wait for transmit completion and reclaims descriptors later. Its acknowledge of `0xf4` decodes only the error sources, so the receive-timer and threshold bits are not in its mask. The receive-offset field of 17 is its own buffer-layout choice, not a chip constant. Whether silicon refuses to overwrite a buffer whose valid bit is set is **unknown** (the driver clears that word first, so it behaves as if hardware stalls); presenting a buffer with the bit still set would settle it. Add-in adapters: on an emulated Origin 200 the PROM's netboot sends nothing through a Tigon, BCM570x or Xframe card and lists only "Integral Fast Ethernet" (observed on the model, not on hardware).

## What the IO-8 board test and the IRIX drivers require (established)

The Origin 300 IO-8 board test in the stock diagnostics (the sMDK `io8bt` package) checks the following of the IOC3 and its SuperIO block. These are
what the diagnostic demands, read from its disassembly and source line references; they are not measurements of the part.

- **UART registers.** A line-status write of `0x7f` reads back `0x7f` (bit 7 is not required, and bit 0 is accepted in FIFO mode). A modem-status write of
  `0x0f` reads back the low four bits as `0x0f`, the change indicators. A modem-control write of `0x3f` reads back all six low bits; bit 5 is the auto-flow-control
  enable of a TI-style 16550, which the PC16550D hardwires to zero, so the SuperIO is probably a TI-style part (inferred; the part's identity is not stated).
- **Serial DMA control.** Control bit 16 reads set while a transmit delay entry runs, and bit 21 is a simulation aid that bypasses the clock divider (header names). The test
  programs 9600 baud as divisor 12 with pre-divider `0x18`, 8N1, modem control `0x11`, and sets control bit 20. It reuses port A's UART window for both ports in its
  per-port loop, which is a quirk of the test.
- **Ring write test.** It selects 4 KB rings through `0xb4` = 1, writes produce `0xff8` then 0, writes consume `0xff8` and reads the consume value back.
- **Ring entries.** An empty slot (control byte type 00) ends its entry: later slots of that entry are not sent (ring control bytes `0x40`, `0x00`, `0x40`, `0x40` in the test). A
  type-none slot raises no interrupt even with its interrupt bit set, and the engine holds a fetched entry until its last slot is consumed (inferred). Loopback with flow
  control reads status masked with `0xdf` and requires `0xd0` after writing control `0x10120020`.
- **Serial timer (SRTR).** Writing the reload also loads the count; an unarmed timer holds its count. The test writes `0xfff` and expects `0x0fff0fff` under mask `0x0fff0fff`, and
  after a 10 ms wait (10,000 us) requires the count above `0xf40`.
- **`0x28` port fields.** Writing `0x00038000` (both port fields zero) detaches the DMA engine, and a character sent through port B's 16550 must then reach the UART rather than the
  engine. The engine touches a port only while its field holds that port's offset (`0x2f` or `0x2e`); the behaviour at any other offset is **unknown**.
- **Interrupt output `0x2c`.** Writing `0x4007ffff` (diagnostic, square wave, count `0xffff`) must read back under the mask: bits 18:0 and 30 hold what software writes and bit 31 is
  the output state. A periodic write of `0x60005` read 500 times must show both levels, because the level is combinational on the chip clock; a fixed level (write `0x80040001`)
  is visible to the very next read. Any rising edge posts interrupt-status bit 27 even when that source is masked (inferred from the test writing `0x40005` then `0x5`). A new valid command
  terminates a running mode, internal loopback through output-pulse source bit 27 is independent of diagnostic bit 30, and a strobe programs one-pulse mode.
- **Ethernet MAC diagnostic.** On `ETCDC` and `EBIR` (`0x120`, `0x124`) the 6.5.30 diagnostic resets the MAC control, polls arbiter idle, writes control zero, uses aligned 32-bit writes with
  one comparison read and restores the saved values. The `EBIR` fields are at bits 4:0, 12:8, 22:14 and 31:23 (union mask `0xffffdf1f`). The firmware's buffer-RAM test writes MAC
  control `0x200` first and, in its address-walk phase, writes bit 17 set and reads it back clear.
- **Real-time interrupt names.** The IRIX real-time-interrupt driver exposes the hardware-graph names `/hw/module/<module>/slot/io1/baseio/pci/2/ei` and `/hw/external_int/1`
  (6.5.30 object strings), which place the IOC3 at PCI slot 2 of a BaseIO (inferred). On a standard BaseIO the SuperIO interrupt reaches Bridge input 4: IRIX's board callback for the BaseIO declares device 2's chip a host of slot 4 (the Octane system board's startup code does the same, with a comment that the IOC3 also uses slot 4's request, grant and INTA lines), and Linux overrides to input 4 for the BaseIO and Octane (established, IRIX 6.5.7 source and the shipped IP30 kernel's call at `0xa800000020013954`). The physical trace is not held, so the wiring itself stays **inferred** from those software choices; a BaseIO schematic or an interrupt trace on hardware would settle it.
- **Serial engine details.** The high-water mark counts ring entries; the IRIX 6.5.30 ring console programs 384 on 512-entry rings and then 4 for port A and 9 for port B, which is
  `ticks * baud / 10 / HZ / 4` in integer arithmetic, each division truncating in that order, with a minimum of 1 (IRIX 6.5.7 source, established). IRIX's `HZ` is 100; 4 at 9600 baud and 9 at 19200 are what the formula gives for a two-tick (20 ms) request; the request value itself was not traced (inferred). The receive timer is loaded with `ticks * 16000 / HZ` (320 for two ticks), capped at 4095. Software can test the four validity flags with one 32-bit read of the status half (IRIX overlays the layout). The ring
  entry layout comes from the ring-serial driver, not the register header. The quad-speed bit 20 of the serial control register is named "high-speed polling of the UART by the engine"
  in a Linux driver comment and "4X speed" (`SSCR_HIGH_SPD`) in the Linux SN header; which is right, and the effect, is **unknown**.
- **Byte order under swap-set.** With the slot's DMA swap control set, each IOC3 byte moves to position XOR 3 within its 32-bit word for 32-bit data phases (established for the relative
  reversal from Bridge tables 36, 65-68, 73-76 and Appendix A, and the IRIX driver guide 007-0911-180); the absolute byte position is **unknown**.
- **Parallel port completion.** The IRIX parallel driver completes by pulsing DMA reset (`0x8c` bit 30) high then low, polling the arbiter diagnostic fields until the master is idle between.
- **Unknown, not covered above.** What the receive and transmit timer counts read after expiry or disarm, and whether an expired receive timer over an empty ring raises its interrupt source;
  settled by the IOC3 specification or a hardware read.

## Further board facts

- **BaseIO block diagram** (SGI 007-3439-002 chapter 2, Figure 2-25, printed p. 69; MIO pp. 71-72): a 64Kx18 SRAM for the Ethernet buffer, MII to an external PHY with an oscillator and a media
  expansion connector, two SCSI controllers with SRAM, real-time interrupt I/O through an opto-isolator, and a 1 MB flash on the Bridge rather than on the IOC3 byte bus. There are two
  one-wire parts: one on the IOC3 and one on the Bridge's own board-identity line. The timekeeper's address and data nets run into the SuperIO block and the IOC3 as one shared address bus and
  one shared data bus (established on the vendor diagram; the SuperIO sitting on the byte bus is inferred).
- **Dual-serial PCI card** (assembly 030-1657-003, IOC3 rev C): two nine-pin serial connectors and no Ethernet connector, magnetics or PHY (photograph); OpenBSD's board table entry for `030-1657-` enables ports A and B only.
- **Origin 300 IO-8**: IOC3 at 00:04.0, identity `10a9:0003`, PCI revision 1, on the 33 MHz head-F bus; the chip has no subsystem registers of its own (inferred from the [Octane2 register reading](#octane2-register-reading));
  software takes the identity from the board. OpenBSD's population mask for it is `0x17` (Ethernet, serial A, serial B, parallel; keyboard/mouse bit `0x08` and one-wire-identity bit `0x20` clear). The Origin 300
  guide 007-4365-002 (printed pp. 9, 12, 14) shows no rear-panel parallel connector although OpenBSD selects the parallel driver, and OpenBSD `ioc.c` lines 530-546 take the MAC from the
  brick EEPROM through L1, with no IOC3-attached identity part (established; observed in the public posting at MARC 139223952727384).
- **Octane IOC3 parts**: a TL16PIR552PH marking is seen on a photograph of a revision D board of the 030-1467- family and on a 030-0887-003 rev F photograph, so the 16-byte FIFO (TI SLLS222A p. 40) applies to those specimens
  (established, photographs; established, part datasheet). Rev B of 030-1467-001 is unestablished.
- **Octane front-panel records**: a published IP30 capture shows frontplane and power-supply identity records beside the Ethernet part, which prints as "1kb EPROM" with no raw family byte, so family `0x91` on an IP30 is unobserved.

## Open

Items settled by the coverage pass are in [devices/ioc3/coverage.md](coverage.md): the byte lane, the inter-frame
gap values, the parallel-port DMA registers `0x80` to `0x98` and the error address decode.

Where an item below says it would be settled by the IOC3 specification: no revision of that specification is held (Library text and artifact searches found none), so that route is unavailable here until a copy is acquired. The other route named beside it (a read or timing test on a real part, or a traced guest run) is the one that exists; an item that names only the specification is unsettleable from the material held.

- **Sub-word access to the register file and the byte windows.** Every census access to the word registers is a 32-bit load or store, and every access to the byte-wide windows (UART, parallel, keyboard, clock and the four byte-bus selects) is a byte load or store, in the three IRIX driver builds read here (the public Linux and OpenBSD drivers were not checked line by line for this). No held software gives a byte or halfword access to a word register, or a word access to a byte window, so what the chip does for either (lane selection, merge, error) is unknown. A read-only test on a part, with a byte load of a status word and a word load of a UART register, would settle it.

Bit fields and layouts added later are on three pages: [ethernet.md](ethernet.md) (transmit descriptor, receive buffer header and
status, MAC control and interrupt bits, multicast hash, bring-up order), [boards.md](boards.md) (subdevice masks,
SuperIO interrupt input, PCI revision and PHY by board, configuration space) and [ports.md](ports.md) (serial receive timer, PS/2
bits, one-wire station-address layout, parallel status values). The census table in `registers.md` stays field-free because it
is generated from the binaries alone; the field tables are the words in [registers-extra.md](registers-extra.md).

- **Why interrupts are polled while the top interrupt bits are enabled** (`ioc3_write_ireg`): the mechanism is read in full; the
  reason is in no string or comment the binary carries. Route: a hardware note.
- Unknown: what the chip does with `0x8c` bit 29 set (the IRIX header names it the transfer direction, [coverage.md](coverage.md#parallel-dma-register-bits-as-the-irix-header-defines-them)); would be settled by setting it on hardware.
- Unknown: why IRIX's byte offsets mirror Linux's although IRIX leaves the Bridge device swap bit clear ([coverage.md](coverage.md#the-byte-lane-question-settled-at-the-pci-level-one-residue)); would be settled by reading the Bridge registers on hardware.
- Unknown: the unit of the Ethernet receive timer `ERTR` (an 11-bit count) and what the receive-threshold interrupt counts; would be settled by the IOC3 specification, or by timing receive interrupts on hardware with `ERTR` non-zero ([ethernet.md](ethernet.md)).
- Unknown: the condition that raises the `tx_empty` interrupt beyond its name; would be settled by the IOC3 specification, or by enabling it on hardware and sending one frame ([ethernet.md](ethernet.md)).
- Unknown: what configuration offset `0x1c` means, what a write to `0x20` to `0x3f` does and what the chip decodes above `0x3f` besides the error address (the reads up to `0x3f` are in the [Octane2 register reading](#octane2-register-reading)); would be settled by the IOC3 specification or reads and writes on hardware.
- Unknown: the PHY address on the Origin 2000 BaseIO and the PCI revision of classic Octane and Origin 2000 BaseIO chips; would be settled by a published boot capture or `hinv -v` of those machines ([boards.md](boards.md)).
- The Bridge input the SuperIO line reaches on each board is established that IRIX and Linux share (input 4 on the BaseIO and Octane system board, 3 on the Origin 200 board, 6 on the MediaIO; IRIX's source is the board callbacks, see [boards.md](boards.md)); OpenBSD takes the first empty slot, which need not match on a BaseIO (inferred). Unknown: the physical wiring; would be settled by a board wiring drawing or an interrupt trace on hardware.
- Unknown: the hardware restart rule of the serial receive timer, the PS/2 reset values, and the pull direction of the parallel status inputs on real boards; would be settled by the IOC3 specification or reads and bus traces on hardware ([ports.md](ports.md)).
- **Keyboard and mouse:** the bit meanings, clamps included, are now in [ports.md](ports.md); the reset values stay
  unknown there.
- **Subdevice masks:** `0x91` is `Ibrick/xtalk/15/pci/4`. Which string selects each other board is on [boards.md](boards.md);
  the unknowns left there are the real Bridge interrupt wiring and the Origin 2000 BaseIO PHY address.
- **How a non-console IOC3's serial ports get their numbers (established, IRIX 6.5.7 source for the user-space device configuration tool, `ioconfig`).** `ioc3_serial_attach` sets numbers only on the console IOC3.
  At boot `ioconfig` walks the hardware graph and treats each serial port vertex as one controller. It looks the vertex's `/hw` path up in `/etc/ioconfig.conf`; a path already listed keeps its number. A new path takes one more than the highest number already listed against a path with a `tty` component, never below 3, and is appended to the file. So the numbers follow hardware-graph walk order on the first boot after a board appears, then stay with the path. Which board a given number lands on therefore depends on that walk order and on what the file already held, which no source here fixes (**unknown**): `/etc/ioconfig.conf` and `ls -l /dev/ttyd*` from a system with an MIO or MENET/MSER board would settle it. Also unsettled: which of the two IOC3s on
  an IO6G bridge serves `tty3` and `tty4`; a `hinv -v` with hardware-graph paths from an Onyx2 with an MIO would settle it, and the same file's rows would too. In the held public inventories of boards with an MIO (about ten) the serial ports print as bare `tty` lines with no graph path, so none of them settles it. A public Fuel write-up that edits `/etc/ioconfig.conf` to renumber ports agrees with the persistence described above.

## Further facts from the IOC3 datasheet (established unless marked)

The datasheet these sections draw on is the project's own earlier working note, not a published specification, so the mode above stays no-spec. Each statement names its basis (a shipped object and address, a public driver, or a published document by number); a statement that names none is inferred.

- **The Ethernet MAC is not a catalogue part.** No IOC3 driver in IRIX, Linux or OpenBSD mentions SEEQ, and the register set and descriptor formats match no
  catalogue part; the SEEQ 8003 belongs to Indy and Indigo2 behind the HPC bus with a different driver. OpenBSD's `if_iec.c` says it is heavily based on `if_mec.c`,
  the O2 MACE Ethernet driver (OpenBSD `2df91d80c1`; verified in that file's header). The register list on this page and in [ethernet.md](ethernet.md) is the
  only specification held.
- **Receive offset is chosen by software, in halfwords.** MAC control bits 8:3 count 16-bit halfwords. The IRIX 6.5.7 driver computes it as the offset of the Ethernet header in its receive buffer
  divided by two (the kernel's EF Ethernet driver, `EMCR_RXOFF_SHIFT`; the datasheet reports 33 halfwords, 66 bytes, for that build) and the base I/O PROM's netboot driver programs 17. The
  6.5.30 object and the Linux value are on [ethernet.md](ethernet.md#receive-ring-and-receive-buffer-established).
- **Receive threshold sense.** The datasheet reads `0xfc` bits 8:0 as a low watermark on buffers still available, counted downward: Linux sets 15 against 64 supplied buffers and says it wants
  to hear when supply runs low; OpenBSD sets one below the buffers it supplies, which fires at the first delivered frame. Both are driver evidence (inferred); the at-or-below comparison is
  derived from OpenBSD's wording and stays **unknown** for the silicon; supplying 64 buffers with the threshold set to each of 0, 1 and 15 on hardware, and noting at which delivered frame the source rises, would settle it. A model that raises the source once per frame regardless of the value satisfies OpenBSD only by accident.
- **Interrupt-output timing (Device Driver Programmer's Guide 007-0911-180, chapter 6, pp. 135 to 139; established for the guide's user interface).** The guide gives a fixed level,
  one pulse, a pulse train or a square wave, responding asynchronously to a PIO command, a 23.4 microsecond pulse, and termination of a running mode by a new command. Pulse-train
  periods truncate to a multiple of 7.8 microseconds and square-wave toggle intervals to a multiple of 23.4 microseconds; the programmed square-wave interval separates state changes, so a
  full cycle takes twice the interval. Linux's supported tick range is 3 to 65535 ticks, which with the count-plus-one conversion is raw counts `0x0002` to `0xfffe`; behaviour for `0`, `1`
  and `0xffff` is unknown, as is modes `001` to `011`; writing each value with mode `111` on hardware and measuring the pin and reading bit 31 would settle both. The Origin 300 IO-8 board test shows a fixed level is visible to the very next read (500 reads after writing `0x80040001`) and that a periodic output (`0x60005`)
  reads both levels, so the level is combinational on the chip clock; every rising edge posts status bit 27 even with the source masked (inferred from its `0x40005` then `0x5` sequence).
- **Real-time loopback and double interrupts.** With both real-time sources enabled and a cable looping the output to the input, one strobe can raise two interrupts: bit 27 on the outgoing rising
  edge and bit 28 on the returning falling edge a pulse width later. Both ride the SuperIO interrupt output (PCI pin D on a standard BaseIO) and are acknowledged by writing the status bits back.
  The IRIX interface is the `ei` child of the IOC3 PCI vertex, `/hw/module/<module>/slot/io1/baseio/pci/2/ei`, with alias `/hw/external_int/1`. The Bridge input pin D reaches is input 4 by the software expectation above; the trace is unknown.
- **Octane board inputs 2 and 3.** An owner's Octane2 read pin data `0x12d` and pin registers 2 and 3 both 1, with pins 2 and 3 not configured as outputs (measured, one machine, 2026-10-28). OpenBSD's
  header defines pin 2 as a read-only input that is 1 on an Octane and 0 on an Octane2 (`sys/arch/sgi/sgi/ip30.h` lines 40 to 48, a driver definition); the Octane2 measurement contradicts that
  for the Octane2, and the owner states no GPIO input identifies the product. Pin 8 also read high (the MicroLAN pin). The classic Octane's inputs are unmeasured; a pin data read on a classic Octane would settle them.
- **Clear-to-send in loopback under hardware flow control.** The IO-8 board test writes modem control `0x11` (DTR and loopback, no RTS) and later serial control `0x10120020`, sends `abcd`, masks each
  received status byte with `0xdf` and requires `0xd0`: data valid, modem valid and clear-to-send. On a PC16550D in loopback CTS follows RTS and would read clear. Either hardware flow
  control drives RTS while the receive side has room, or this part routes loopback differently; the test cannot tell them apart (mechanism unknown; the level is established).
- **Byte-wide access and byte-bus clocks.** The SuperIO window and the four byte-bus selects are byte-wide; no guest issues a wider access and no source says what the chip does with one. The Origin 200's
  Timekeeper at select 0 is a flat 32 KB window (the published block diagram labels it TOD / 32KB NVRAM); OpenBSD labels what it finds there a DS1742W, and the Origin 300 shows the same
  label with the exact IP45 package and capacity unknown. The Octane's DS1687 (the same register set as the DS1685 die) uses select 1 as the address port and select 2 as the data port. The diagram routes that board's 1 MB flash to the Bridge,
  not the IOC3's byte bus.
- **PCI configuration reads under Linux.** For a Bridge-attached IOC3, Linux's Bridge host driver answers configuration reads itself: a synthetic subsystem identity at `0x2c` chosen per slot from a table
  selected by the board part number read off the Bridge's own one-wire line, a manufactured interrupt pin at `0x3c`, the chip's real registers for `0x00` to `0x10` and `0x40` to `0x44`, and zero
  elsewhere (`arch/mips/pci/pci-xtalk-bridge.c`). Linux therefore acts on that table, not the chip's `0x2c`; OpenBSD never reads `0x2c`. Both must yield `0xc303` on the Origin 200.
- **UART clock.** The IRIX header gives a 22,000,000 Hz input clock with pre-divisor 3 (the PROM writes twice that, 6, to the scratch register). The ports are specified as 460 kilobaud, and a 16550 reaches 460,800 only from
  7.3728 MHz, which times three is the standard 22.1184 MHz crystal, so the real crystal is probably 22.1184 MHz (inferred; the header rounds it and its figure gives 458,333 baud).
- **Parallel port register bits** are on [the peripherals page](ports.md#parallel-port-register-file-and-transfer-sequence).
- **Other products use the chip too.** The IRIX header carries conditional definitions for Octane and for Indy-class parts; the differences are confined to the Super I/O offsets, the byte-bus select the clock answers on and a handful of Octane-only pin assignments for memory control and the front-panel LEDs. Established (header reading).
- **Specification revision wording.** The IRIX header says its Ethernet section tracks revision 4.4 of SGI's IOC3 specification and the Linux driver cites 4.51. No difference between the two headers' register sets is visible. Established.
- **Serial DMA index writes by firmware.** SGI's base I/O diagnostic writes zero to both ports' transmit consume and receive produce indices on every stock boot, straight after resetting the DMA channels (observed in a register trace of that diagnostic on an emulated machine, not on hardware). The channel reset has already zeroed them, so storing the write and discarding it leave the same state and no trace tells them apart; only a driver that wrote a non-zero index would settle it. The three operating-system drivers never write them.
- **OpenBSD's shadow-register writes.** `ioc.c` writes 0 to both ports' shadow registers, next to both serial control registers, on every boot with a serial child, to put the ports in pass-through mode before its 16550 driver attaches. Linux reaches the same state by clearing only the DMA-enable bit in the control register and never touches the shadow, which corroborates that the shadow holds nothing software needs to set. Established. What a write to the shadow does on silicon is **unknown** (see the shadow paragraph above).
- **One-wire and the board serial part.** The OpenBSD kernel for this machine has no firmware path for the Ethernet station address, so it reads it from the one-wire bus; mainline Linux's one-wire bus-master driver reads the MicroLAN register the same way OpenBSD's bit-banging routine does, so the register layout is dual-sourced. Established.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset expectations](#reset-expectations) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) and [the acknowledge contract per bit](interrupts.md) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the chip handles no pixel, texel or image data; its datapaths carry serial characters, Ethernet frames and parallel-port bytes |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 22 gaps fixed, 14 hardware-only, 14 model approximations listed below.

- Configuration `0x1c` and window `0x14` read 0; the Octane2 reads the base address and `0x00500010`; the PCI error record at `0x40` is not implemented.
- Chip control bits 21:19 read 0 (the Octane2 read 4) and status bits 29 and 30 are never raised.
- A read of the enable clear address `0x24` returns 0.
- PS/2 write-pending never reads set, and byte pacing (1 ms) and the re-latch of status bit 22 are model choices.
- Transmit checksum is computed whole by the model instead of summed into the driver's preloaded field.
- Received frames get four zero bytes in place of the FCS, in both the count and the checksum.
- The receive threshold compares free buffers at or below `ERCSR`; a non-zero `ERTR` raises no receive-timer source.
- Writes to the collision counters and buffer index are stored while the MAC is stopped; buffer-RAM bit 17 write generates parity.
- Receive-ring-full is a level; the receive timer is not restarted by later characters and fires on an empty ring; pause freezes it.
- Serial DMA is gated by bus-master enable, stops when a `0x28` port field is elsewhere, and discards shadow writes.
- Loopback with flow control reports clear-to-send with RTS clear.
- Interrupt output posts bit 27 on every rising edge and runs nothing for diagnostic mode or unsupported counts.
- Parallel DMA completes at once, does not set ECR bit 2 at terminal count, and treats any host backend as a ready printer.
- DMA and sub-word register access use a modelled byte-lane view; reset values are model choices (mostly zeros) and the UART clock pre-divider survives reset.

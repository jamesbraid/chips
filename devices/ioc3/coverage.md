# IOC3 coverage

What the shipped software and the public drivers settle about the IOC3, and what stays open. The register inventory and
per-routine readings are on [the chip page](README.md); this page grades the coverage questions that were
open. Labels follow [AGENTS.md](../../AGENTS.md): **established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**.

Sources: IRIX 6.5.30 IP35 objects `ioc3.o`, `if_ef.o`, `ecpplp.o` (all routines cited were read in full unless a line says
otherwise); the shipped Ethernet driver's tunable file (`var/sysgen/master.d/if_ef`), from which only the numeric values
are used; one shipped development header (`usr/include/sys/PCI/ioc3.h`), cited for register names and master identifiers
only. Public: Linux `arch/mips/include/asm/sn/ioc3.h`, `drivers/net/ethernet/sgi/ioc3-eth.c`,
`drivers/tty/serial/8250/8250_ioc3.c` and `arch/mips/pci/pci-xtalk-bridge.c` (mainline master of 2026-08); OpenBSD
`sys/arch/sgi/xbow/xbridge.c` and `sys/arch/sgi/pci/ioc.c`. A driver is a driver author's naming, not a measurement.

## The byte lane question (settled at the PCI level; one residue)

The chip page recorded two disagreements: the 16550 line-control register sits at UART+3 in the IRIX driver and at UART+0
in Linux, and the parallel-port control and status registers come in the opposite order. Both are one effect.

- **Rule (established by agreement of eleven byte registers).** For every byte-wide super-I/O register the IRIX offset and the
  Linux offset differ by exactly an exclusive-or with 3. UART A line control: IRIX `0x2017b`, Linux first byte of the
  `uarta` structure at `0x20178`. Parallel-port status/control: IRIX data, status, control at `0x20150`, `0x20151`,
  `0x20152` (the shipped header's order), Linux control, status, data at `0x20151`, `0x20152`, `0x20153`. The ECP
  extended control register: IRIX `0x2015a`, Linux `0x20159`. The FIFO, configuration B and extended control trio:
  IRIX `0x20158`, `0x20159`, `0x2015a` against Linux `0x2015b`, `0x2015a`, `0x20159`. The two header layouts agree the same way for the
  UART configuration and keyboard configuration pair (IRIX `0x20141`, `0x20142`; Linux `0x20142`, `0x20141`) and the
  real-time-clock address and data pair (IRIX `0x20168`, `0x20169`; Linux `0x2016b`, `0x2016a`). In every case the two
  offsets are the same byte read through opposite orders inside a 32-bit word. The IRIX order is the natural 16550 and PC
  parallel-port register order, so the natural (PCI-side) byte address of register *n* is base + *n*: **established**
  (the register contents and call sequences make sense only in that order: `plp_reset` writes `0x08` then `0x0e` to
  `0x20152`, the PC control register's select-input then initialize-high pattern; `plpattach` reads `0x2015a` and then
  stores `0x34`, a PC ECP control register value).
- **Linux and OpenBSD both apply `offset ^ 3` to byte accesses and `^ 2` to halfword accesses** through the large device
  window (OpenBSD `xbridge_read_1`, `xbridge_read_2`; Linux `ioc3_serial_in`). The Bridge device register's DMA byte-swap
  bits are cleared for the IOC3 by both (OpenBSD and Linux `bridge_disable_swapping`), and both clear the widget-control
  swap bits for PIO through the large window. With no swap in the path a big-endian CPU sees the little-endian PCI byte
  *n* of a 32-bit word at word offset 3 minus *n*: **established** as the reason for the `^ 3`, since both drivers say so.
- **So IRIX is looking at the same bytes through a swapped path: inferred.** IRIX uses the natural order, which a
  big-endian CPU gets only if the path swaps bytes within each 32-bit word. The Bridge-family device register has such a
  bit (the public Linux header calls it the device swap bit, `0x2000`, distinct from the two DMA swap bits at
  `0x180000`).
- **Which routine sets that bit, and what the IOC3 asks of it: established (read in full, IP27 and IP35 `pcibr.o`).**
  Bit 13 of a slot's device register is written by one routine only: the generic address-mapping routine that
  `pcibr_piotrans_addr` and the map allocator reach (`IP27boot/pcibr.o` 0x1004, `IP35boot/pcibr.o` 0x1250; neither
  carries a symbol, both sit between `pcibr_write_gather_flush` and `pcibr_piomap_alloc`). When a request lands in one of
  the device windows (spaces 8 to 13) it rebuilds the register as: keep the old value above bit 12, clear bit 12 and
  bit 13 together, set bit 12 (I/O versus memory select, in the Linux header's wording) unless the space is the large
  window (space 2), put the window offset in bits 11:0, and finally set bit 13 if bit 12 of the caller's flag word is
  set and clear it otherwise. The IOC3 attach (`IP35boot/ioc3.o` 0x3bc and 0x3f8) maps spaces 7 and 8 (the device window is space 8) with flag word 0, so
  the routine clears bit 13 for the IOC3 window; no other routine in either kernel, including the bit-by-bit device
  register routines `pcibr_device_flags_set`, `pcibr_priority_bits_set` and `pcibr_endian_set` (see
  devices/bridge/README.md), writes it. A request with flag bit 12 clear also refuses to share a device window whose shadow
  has bit 13 set, so the two kinds of mapping never mix in one slot.
- **Consequence for the swapped-path inference above: the IRIX kernel itself does not turn the device swap bit on for the
  IOC3.** What is still unknown is why IRIX's byte offsets are the exclusive-or-3 mirror of Linux's if the swap bit is
  clear in both. Candidates (inferred, not read): the PROM leaves another swap path on (the widget control swap bits 23
  and 22 that the Linux probe clears), or the IP27/IP35 hardware presents big-endian CPU accesses to the little-endian
  PCI side with the byte lanes already mirrored, so the `^ 3` is Linux compensating for something its own probe changed.
  Test: on a running IRIX system read the IOC3 slot's device register (bit 13) and the bridge control register
  (bits 23:22); on a stock PROM read both before IRIX loads.
- **The PROM does not leave the control swap bits on: established for the stores, inferred for the register.** IP35 PROM 6.210's
  widget attach routine (0x1fc4d20c) writes the 32-bit control word at widget offset 0x24 as `(value & ~0xf) | widget` and has three
  callers, passing `0x0f003200` (0x1fc4bdb4, every crossbar-port widget), `0x7f0033ff` (0x1fc4c808) and `0x04003200` (0x1fc4dc1c). All three
  have bits 23 and 22 clear, and the store replaces the whole word. If those bits are the swap bits the Linux probe clears (they
  are placed there by the Bridge and XBridge specifications' Control register, inferred), the PROM leaves them
  clear, and IRIX never sets them (no `pcibr_endian_set` call, above). OpenBSD does not touch the widget control register either, and
  it too sees the mirrored order. So the natural order IRIX reads is not produced by bit 13 or bits 23:22 on this evidence, and the
  remaining candidate is fixed lane mirroring in the Bridge-family hardware, which no software source states. Grade: unknown. Settling
  it still needs the hardware read named in the test above (control word at widget +0x20 and device register 4's bit 13, read from a
  running IRIX through its kernel debugger or from the PROM monitor before the kernel loads); no further software route was found.

**What the PROM leaves in the IOC3's Device register (established for the stores, inferred for the reset bits).** The CPU PROM programs the IOC3's base address in two routines,
both keyed on the identification dword `0x000310a9` (`0x1fc45f7c`, from `0x1fc45fe0` to `0x1fc45fe8`, and `0x1fc4662c`, whose ladder ends with the same id at `0x1fc467a4`). Each
reads the head's Device(n) low word at `+0x204 + 8n` (n is the device number, less one on a PIC), clears its low bits with an `and` and ORs in the window offset: in
`0x1fc4662c` the mask is `0xffffe000` and the OR is `0x1000 | (BAR0 >> 20)`, stored at `0x1fc46724`; in `0x1fc45f7c` the mask is `0xfffff000` and the OR is
`(BAR0 >> 20) | (widget << 4)`: the masked store is at `0x1fc460d8`, and the OR is stored at `0x1fc46144` as a plain `or` with no mask of its own, into the word read back
after the masked store (so bits 11:0 are already zero). Bits 31:13 (and bit 12 in the second routine, before its OR) therefore keep whatever the
head held, provided the OR operand has nothing above bit 11. It has none for a device number of 0 to 7: the window code is at most `0x10` on any branch and the widget byte, shifted by 4, at most `0xff0`.
The device number is the routine's third argument; it indexes the eight-register Device array and the 4 KiB configuration windows, which is the basis for that range (inferred; the six callers' values were not traced). The kept bits include bit 13 (device swap) and bits 19 and 20 (the two DMA swap bits); the PROM writes none of them. The PROM's own diagnostic (`0x1fc4ca98`, `0x1fc4d0e4` to
`0x1fc4d180`) compares Device(0) to Device(3) low words with `0x18001000` ORed with the device's offset code, which sets bits 28, 27 and 12 only: so the swap bits are expected
clear at reset (inferred: the routine only reads, and a read after firmware set-up is not a reset value). No other store to a Device register exists in the CPU PROM
(scan of every non-stack store with displacement `0x40` to `0x7c` and `0x200` to `0x23c`, each base traced; see [the PROM interrupt-register page](../../software/firmware/ip35/prom-bridge-interrupt-stores.md)).
IRIX does not ask for a swap for the IOC3's DMA either: `if_ef.o` allocates its descriptor-ring map with flags `0x61` (data, 64-bit, no byte-stream flag) and its
ring addresses with `pciio_dmatrans_addr` flags `0x50` (command, 64-bit); neither carries the byte-stream flag `0x1000` or the word-values flag `0x2000` (`if_efattach`
`0x528` to `0x534`, `ef_ioc3init` `0xee8` and `0xf14`). So at the IOC3's DMA the PROM leaves the swap bits at the head's reset state and IRIX requests none: the byte order of ring
and buffer words is whatever an unswapped path gives, and the driver's natural big-endian structure layout is its own business. **Unknown:** the reset value of bits 13, 19 and 20, which
no read-only source gives (the XBridge specification's Device register table was not consulted for this entry).

**Consequence for a model.** The hardware presents the 16550 and PC parallel-port registers at natural PCI byte
addresses base + *n*. A model that wants both guests to work must either swap bytes within each word for the large
window when the device swap bit is set, or present natural addresses to IRIX and mirrored ones to the drivers that clear
it. This is a statement about the observed software, not a claim about the silicon beyond the PCI-side order.

## Parallel-port DMA registers `0x80` to `0x98` (roles established by two agreeing sources)

The chip page listed `0x84` to `0x98` as unread. `plp_dma` (`ecpplp.o` `0x2c40`), `plp_dma_reset` (`0x30d0`),
`plp_stop_dma` (`0x3198`) and `plpintr` (`0x2380`) were read. The shipped header and Linux name the same seven words.

| offset | role (shipped header and Linux agree) | what IRIX does | grade |
|---|---|---|---|
| `0x80` | context A buffer address, upper 32 bits | `plp_dma` stores the high half of the first descriptor's 64-bit address | established |
| `0x84` | context A buffer address, lower 32 bits | stores the low half | established |
| `0x88` | context A count and flags | stores the descriptor's 32-bit count ORed with `0x40000000` when another descriptor follows, with `0xc0000000` when it is the last | role established; the flag names (valid, last) are **inferred** from that pattern |
| `0x8c` | DMA control | `plp_dma` sets bit 31 and clears bit 29; `plp_stop_dma` clears bits 31 and 29 with one mask; `plp_dma_reset` sets bit 30 and writes it back later | bit 31 is enable and bit 30 a reset pulse: **inferred**; bit 29: **unknown**. `plpintr` was re-read in the IP27 object: it clears bit 31 (AND with `0x7fffffff`) and neither tests nor sets bit 29 or 30, so that half of the test is done and found nothing. `plp_dma` clears bit 29 and no routine read sets it. Remaining test: any per-bit definition of this control word in the public Linux IOC3 header that names the seven words above; failing that, bit 29 stays unknown and nothing in IRIX depends on it beyond clearing it |
| `0x90`, `0x94`, `0x98` | the same three for context B | `plp_dma` loads the next descriptor into B, using the next-descriptor pointer at descriptor +16; `0xc0000000` again marks the last | established |

The descriptor `plp_dma` walks, as the code reads it: 64-bit buffer address at +0, 32-bit count at +8, physical pointer
to the next descriptor at +16 (zero ends the chain). That is IRIX's software structure, not a hardware format.
Interrupt side: shared-interrupt-status bits 18 to 21 are pass-through, context A done, context B done and PCI error,
in both the header and Linux; `plp_dma` clears all four with one store of `0x3c0000` to the status register at `0x1c`, and `plpintr` stores `0x40000` and
`0x80000` there (**established** from the stores; the bit names are from the header).

The super-I/O parallel registers in IRIX numbering (natural order): data `0x20150`, status `0x20151`, control `0x20152`,
FIFO access `0x20158`, configuration B `0x20159`, extended control `0x2015a`. `plp_dma` clears bit 5 of control (the PC
direction bit) before arming and, further on, sets bit 3 and clears bit 2 of the extended control register (DMA enable and
service-interrupt unmask in the PC ECP layout); `plpintr` also reads and rewrites that register. Roles: **inferred** from conformity with the PC
parallel-port register set, which the shipped header names the same way.

## The Ethernet inter-frame gap (`0x118`): established

The three table words `ef_ioc3init` loads sit in the IRIX driver's tunable file, not in the object's data. Values, in
order gap, first receive gap, second receive gap (the register fields at bits 6:0, 14:8 and 22:16 per the public Linux
header):

| mode | values | register image |
|---|---|---|
| full duplex | 21, 21, 21 | `0x00151515` |
| half duplex | 21, 11, 17 | `0x00110b15` |

These equal Linux's full and half duplex constants field for field (full: 21 in each; half: 21 gap, 11 first receive gap,
17 second receive gap). They are initialised tunables the administrator can change, so they are IRIX defaults that
happen to equal Linux's; the part's reset value is still **unknown** (settling test: read the register from an early-boot monitor before `ef_ioc3init` runs, or a published IOC3 specification page; no held code reads it first). Check: `ef_ioc3init` stores them at bit offsets
0, 8 and 16 (chip page), so full duplex writes `0x00151515` and half duplex `0x00110b15`.

## Error address registers (config `0x40`, `0x44`): established decode

`ioc3_error_handler` (`ioc3.o` `0xf2c`, read in full) prints the PCI status bits it finds set in the command/status word,
then reads config `0x40`: bit 0 is valid, bits 4:1 select one of 13 messages through a jump table (values above 12 take a
generic message), bits 31:6 are address bits 31:6 and the word at `0x44` supplies the upper 32 bits, and the handler
clears the latch by storing 1 to `0x40`. The shipped header and Linux agree on the same fields. Requester numbers
(shipped header): 0 serial port A transmit, 1 A receive, 2 port B transmit, 3 B receive, 4 parallel port, 8 Ethernet
transmit descriptor read, 9 and 10 transmit buffer reads, 11 receive descriptor read, 12 receive buffer write. Numbers 5
to 7 and 13 to 15 are named nowhere: **unknown**. Settling test: a published IOC3 specification page listing the DMA requester numbers; no shipped code writes or tests those numbers (the census over the IOC3 objects reaches none), so the end state is unknown with no software dependency. The same two registers also appear as a mirror at `0x14` and `0x18`
of the memory window (Linux and the shipped header): **established** by two sources, not accessed by the IRIX objects
read.

## Why interrupts are polled while the top interrupt bits are enabled

Unchanged: **unknown**. The mechanism is read in full. The Linux driver has no equivalent and the OpenBSD driver enables
bits directly. The shipped header's comments say the enable registers are read-only to general kernel code and must be
changed through the IRIX IOC3 driver's own functions, which is the lock the mechanism implements, but state no reason
for the polling. Route: a published hardware note. Valid end state otherwise.

## Still open

| item | route | discriminating test |
|---|---|---|
| Why the device swap bit is clear for the IOC3 window yet IRIX and Linux offsets mirror each other | the routine is identified (above); the PROM's control stores leave bits 23:22 clear (above), so the remaining path is the large-window state or fixed lane mirroring | read the device register bit 13 and the control register bits 23:22 on running IRIX and before it loads |
| `0x8c` bit 29 and the exact meaning of bit 30 | silicon, or a published IOC3 data sheet | set bit 29 alone and observe the transfer |
| Reset values | no routine reads one; an IRIX diagnostic's default table is the only declared source ([README](README.md#reset-expectations)) | read everything after a PCI reset |
| Requester numbers 5 to 7 and 13 to 15 | silicon only | provoke each master's error and read config `0x40` |
| Per-slot subdevice masks | settled: `0x91` is `Ibrick/xtalk/15/pci/4`, the rest in [boards.md](boards.md) | none |

## Parallel DMA register bits as the IRIX header defines them

The 6.5.5 parallel-port header (the kernel's parallel-port register header) and the PCI IOC3 header define the words at `0x88`, `0x98` and `0x8c`
(software expectation; the header is a software definition, not a hardware measurement, and Linux's public headers carry no
per-bit definition). Context count registers (`0x88`, `0x98`): bits 16:0 are the byte count (up to 131071) and read back the outstanding
count; bit 30 marks the context ready; bit 31 marks it last, so terminal count is asserted after it. DMA control `0x8c`: bits 0 to 2 are
context A (enabled, last, busy; read-only copies of its ready and last bits and a busy indication), bits 3 to 5 the same for context B, bit 29
the direction (clear writes to the peripheral, set reads from it), bit 30 resets the DMA state machine in the IOC3 while held, and bit 31 enables the engine.
That settles the meaning the table above leaves open for bit 29 and bit 30 at the level of software expectation: `plp_dma` clears bit 29, so
the IRIX transfer is always toward the peripheral, and no routine read sets it. What the silicon does with bit 29 set is still **unknown**
and would be settled by setting it alone and observing the transfer. Completion in the IRIX parallel driver pulses bit 30 high then low and
then polls the arbiter diagnostic fields until the parallel master is idle (software expectation).

